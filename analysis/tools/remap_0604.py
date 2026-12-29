#!/usr/bin/env python3
"""Remap patch targets 0.60.3 -> 0.60.4 via exact/fuzzy window matching + BL scans.

Usage: python3 analysis/tools/remap_0604.py
Reads:  analysis/raw/0603/lib/arm64-v8a/libmain.so
        analysis/raw/0604/lib/arm64-v8a/libmain.so
Prints candidate new addresses for every patch site / defsym that is not a
plain dynamic symbol. Branch/ADRP/ADR words are excluded from fuzzy scoring
(their immediates legitimately shift between versions).
"""
import mmap
import struct
import os

BASE = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OLD = os.path.join(BASE, 'raw/0603/lib/arm64-v8a/libmain.so')
NEW = os.path.join(BASE, 'raw/0604/lib/arm64-v8a/libmain.so')

mo_f = open(OLD, 'rb')
mn_f = open(NEW, 'rb')
mo = mmap.mmap(mo_f.fileno(), 0, access=mmap.ACCESS_READ)
mn = mmap.mmap(mn_f.fileno(), 0, access=mmap.ACCESS_READ)


def find_all(hay, pat):
    res = []
    i = hay.find(pat)
    while i != -1:
        res.append(i)
        i = hay.find(pat, i + 1)
    return res


def is_branch(v):
    """Words whose immediates legitimately change between builds."""
    if (v >> 26) in (0x05, 0x25):          # B, BL
        return True
    if (v & 0x9F000000) == 0x90000000:     # ADRP
        return True
    if (v & 0xFF000000) == 0x10000000:     # ADR
        return True
    return False


def fuzzy_find(center_old, wlen, span=0x30000, max_mismatch=8):
    """Find best-aligned window in NEW near center_old (delta within +-span)."""
    lo = center_old - span
    hi = center_old + span
    lo = max(0, lo & ~3)
    hi = min(len(mn), hi)
    win = mo[center_old:center_old + wlen]
    nwords = wlen // 4
    oldw = [struct.unpack_from('<I', win, i * 4)[0] for i in range(nwords)]
    fixed = [i for i, v in enumerate(oldw) if not is_branch(v)]
    best = []
    for cand in range(lo, hi, 4):
        mism = 0
        for i in fixed:
            v = struct.unpack_from('<I', mn, cand + i * 4)[0]
            if v != oldw[i]:
                mism += 1
                if mism > max_mismatch:
                    break
        if mism <= max_mismatch:
            best.append((mism, cand))
    best.sort()
    return best[:8]


def bl_targets(hay, lo, hi, targets):
    """Scan [lo,hi) for BL words targeting any of targets; return {tgt:[addrs]}."""
    hits = {t: [] for t in targets}
    tset = {t: i for i, t in enumerate(sorted(targets))}
    ts = sorted(targets)
    for off in range(lo & ~3, hi, 4):
        v = struct.unpack_from('<I', hay, off)[0]
        if (v >> 26) != 0x25:              # BL only
            continue
        imm = v & 0x3FFFFFF
        if imm & 0x2000000:
            imm -= 0x4000000
        tgt = off + imm * 4
        for t in ts:
            if tgt == t:
                hits[t].append(off)
                break
    return hits


print('=== 1. exact byte patterns ===')
pat_sig = bytes.fromhex('fd7bbda9fc0b00f9')
print('sigchk  old:', [hex(a) for a in find_all(mo, pat_sig)])
print('sigchk  new:', [hex(a) for a in find_all(mn, pat_sig)])

pat_ldr = bytes.fromhex('48734bb9')
print('ldr w8  old:', [hex(a) for a in find_all(mo, pat_ldr)])
print('ldr w8  new:', [hex(a) for a in find_all(mn, pat_ldr)])

print('=== 2. nInit verify-load sites (nInit old=0x766d43c new=0x7670a3c) ===')
for d in (0x20, 0x2c):
    off_old, off_new = 0x766d43c + d, 0x7670a3c + d
    wo = struct.unpack_from('<I', mo, off_old)[0]
    wn = struct.unpack_from('<I', mn, off_new)[0]
    print(f'  nInit+{d:#04x}: old {off_old:#x}={wo:#010x}  new {off_new:#x}={wn:#010x}'
          f'  {"MATCH" if wo == wn else "DIFF"}')

print('=== 3. fake loader rt_fake_load (old 0x76562c0) ===')
cands = fuzzy_find(0x76562c0, 48)
for mism, c in cands:
    print(f'  cand {c:#x} mismatches={mism}')

print('=== 4. startup: mmap/page0 (old 0x766250c..0x766252c) + hook (old 0x7662a8c) ===')
cands = fuzzy_find(0x76624f0, 96)
for mism, c in cands:
    print(f'  mmap-window cand {c:#x} mismatches={mism}')
cands = fuzzy_find(0x7662a60, 96)
for mism, c in cands:
    print(f'  hook-window cand {c:#x} mismatches={mism}')

print('=== 5. BL scans (region 0x75f0000..0x7720000) ===')
LO, HI = 0x75F0000, 0x7720000
old_hits = bl_targets(mo, LO, HI, [0x76562c0, 0x766ddcc])
print('  OLD bl->rt_fake_load(0x76562c0):', [hex(a) for a in old_hits[0x76562c0]])
print('  OLD bl->plus_guards_init       :', [hex(a) for a in old_hits[0x766ddcc]])