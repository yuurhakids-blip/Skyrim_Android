#!/usr/bin/env python3
"""Annotate r2ghidra output for libmain.so with PLT/symbol names and rodata strings.

Also resolves direct GOT-based import stubs that are not in plt_map.json by
parsing ELF64 dynamic relocations.

Usage:
  annotate_re.py <libmain.so> <decompiled.c>            # annotate to stdout
  annotate_re.py --stub <libmain.so> <addr>             # resolve one stub addr
"""
import struct, sys, re, json, bisect

def load_elf(path):
    f = open(path, 'rb')
    data = f.read()
    assert data[:4] == b'\x7fELF' and data[4] == 2
    e_phoff = struct.unpack_from('<Q', data, 0x20)[0]
    e_phentsize = struct.unpack_from('<H', data, 0x36)[0]
    e_phnum = struct.unpack_from('<H', data, 0x38)[0]
    loads = []
    for i in range(e_phnum):
        off = e_phoff + i * e_phentsize
        p_type, p_flags = struct.unpack_from('<II', data, off)
        p_offset, p_vaddr, p_paddr, p_filesz, p_memsz, p_align = struct.unpack_from('<QQQQQQ', data, off + 8)
        if p_type == 1:
            loads.append((p_vaddr, p_vaddr + p_filesz, p_offset))
    def v2o(v):
        for lo, hi, off in loads:
            if lo <= v < hi:
                return off + (v - lo)
        return None
    def cstr(v, maxlen=200):
        o = v2o(v)
        if o is None:
            return None
        end = data.find(b'\0', o, o + maxlen)
        if end < 0:
            end = o + maxlen
        return data[o:end].decode('utf-8', 'replace')
    return f, data, v2o, cstr

def load_dynsyms(f, data):
    # parse section headers for .rela.* and .dynsym/.dynstr/.symtab
    e_shoff = struct.unpack_from('<Q', data, 0x28)[0]
    e_shentsize = struct.unpack_from('<H', data, 0x3a)[0]
    e_shnum = struct.unpack_from('<H', data, 0x3c)[0]
    e_shstrndx = struct.unpack_from('<H', data, 0x3e)[0]
    secs = []
    for i in range(e_shnum):
        o = e_shoff + i * e_shentsize
        name, typ, flags, addr, off, size, link, info, align, entsize = struct.unpack_from('<IIQQQQIIQQ', data, o)
        secs.append(dict(name=name, typ=typ, addr=addr, off=off, size=size, link=link, entsize=entsize))
    shstr = secs[e_shstrndx]
    def sname(idx):
        o = shstr['off'] + idx
        end = data.find(b'\0', o)
        return data[o:end].decode('utf-8', 'replace')
    for s in secs:
        s['sname'] = sname(s['name'])
    dynsym = None; dynstr = None
    for s in secs:
        if s['sname'] == '.dynsym': dynsym = s
        if s['sname'] == '.dynstr': dynstr = s
    syms = []
    if dynsym:
        n = dynsym['size'] // 24
        for i in range(n):
            o = dynsym['off'] + i * 24
            st_name = struct.unpack_from('<I', data, o)[0]
            st_value, st_size = struct.unpack_from('<QQ', data, o + 8)
            end = data.find(b'\0', dynstr['off'] + st_name)
            nm = data[dynstr['off'] + st_name:end].decode('utf-8', 'replace')
            syms.append((nm, st_value, st_size))
    relocs = {}
    for s in secs:
        if s['sname'].startswith('.rela'):
            n = s['size'] // 24
            for i in range(n):
                o = s['off'] + i * 24
                r_offset, r_info, r_addend = struct.unpack_from('<QQq', data, o)
                symidx = r_info >> 32
                if symidx < len(syms):
                    relocs[r_offset] = syms[symidx][0]
    return syms, relocs

def resolve_stub(addr, data, relocs):
    """Decode adrp+ldr/B stubs and resolve through relocs."""
    def read_u32(a):
        return struct.unpack_from('<I', data, a)[0]
    def adrp_target(pc, insn):
        # adrp: pages
        immlo = (insn >> 29) & 3
        immhi = (insn >> 5) & 0x7ffff
        imm = (immhi << 2) | immlo
        if imm & (1 << 20):
            imm -= 1 << 21
        return (pc & ~0xfff) + (imm << 12)
    try:
        i0 = read_u32(addr)
        if (i0 & 0x9f000000) == 0x90000000:  # adrp
            page = adrp_target(addr, i0)
            i1 = read_u32(addr + 4)
            if (i1 & 0xffc00000) == 0xf9400000:  # ldr x17,[x16,#imm]
                imm12 = (i1 >> 10) & 0xfff
                got = page + imm12 * 8
                return relocs.get(got), got
            if (i1 & 0xffc00000) == 0xb9400000:  # ldr w17,...
                imm12 = (i1 >> 10) & 0xfff
                got = page + imm12 * 4
                return relocs.get(got), got
        if (i0 & 0xfc000000) == 0x94000000:  # bl
            imm = i0 & 0x03ffffff
            if imm & 0x02000000: imm -= 0x04000000
            tgt = addr + imm * 4
            return resolve_stub(tgt, data, relocs)
        if (i0 & 0xfc000000) == 0x14000000:  # b
            imm = i0 & 0x03ffffff
            if imm & 0x02000000: imm -= 0x04000000
            tgt = addr + imm * 4
            return resolve_stub(tgt, data, relocs)
    except Exception:
        pass
    return None, None

def main():
    if len(sys.argv) >= 4 and sys.argv[1] == '--stub':
        elf, addr = sys.argv[2], int(sys.argv[3], 16)
        f, data, v2o, cstr = load_elf(elf)
        syms, relocs = load_dynsyms(f, data)
        name, got = resolve_stub(addr, data, relocs)
        print(f"{addr:#x} -> got={got and hex(got)} -> {name}")
        return
    elf, src = sys.argv[1], sys.argv[2]
    f, data, v2o, cstr = load_elf(elf)
    syms, relocs = load_dynsyms(f, data)
    if len(sys.argv) >= 4 and sys.argv[3] == '--json':
        pmap = json.load(open(sys.argv[4]))
    else:
        pmap = None
    text = open(src).read()
    # resolve func_0x0784xxxx / fcn.0784xxxx references
    def repl_func(m):
        a = int(m.group(1), 16)
        nm = pmap.get(hex(a)) if pmap else None
        if not nm:
            nm, _ = resolve_stub(a, data, relocs)
        return f"{nm or m.group(0)}"
    text = re.sub(r'(?:func_|fcn\.)0x0?([0-9a-f]{7,8})', repl_func, text)
    # annotate string literals: standalone hex args >= 0x20000 that point to readable ascii
    def repl_str(m):
        a = int(m.group(1), 16)
        s = cstr(a)
        if s is not None and len(s) >= 2 and all(32 <= ord(ch) < 127 or ch in '\n\t' for ch in s):
            esc = s.replace('\\', '\\\\').replace('"', '\\"').replace('\n', '\\n').replace('\t', '\\t')
            return f'0x{a:x} /*"{esc}"*/'
        return m.group(0)
    text = re.sub(r'\b0x([0-9a-fA-F]{4,7})\b', repl_str, text)
    print(text)

if __name__ == '__main__':
    main()
