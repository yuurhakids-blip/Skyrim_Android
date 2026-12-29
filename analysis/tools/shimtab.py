#!/usr/bin/env python3
"""Parse libmain.so shim registration tables. Record = {dll_name_ptr, api_name_ptr, handler_ptr} (0x18 bytes), terminated by null handler."""
import struct, sys, subprocess, re

LIB = sys.argv[1] if len(sys.argv) > 1 else '/data/data/com.termux/files/home/Skyrim_Android/analysis/raw/lib/arm64-v8a/libmain.so'
data = open(LIB, 'rb').read()

PHOFF = struct.unpack_from('<Q', data, 0x20)[0]
PHENTSIZE = struct.unpack_from('<H', data, 0x36)[0]
PHNUM = struct.unpack_from('<H', data, 0x38)[0]
segs = []
for i in range(PHNUM):
    off = PHOFF + i * PHENTSIZE
    p_type, p_flags, p_offset, p_vaddr, p_paddr, p_filesz, p_memsz, p_align = struct.unpack_from('<IIQQQQQQ', data, off)
    if p_type == 1:
        segs.append((p_vaddr, p_vaddr + p_filesz, p_offset))

def v2o(addr):
    for a, b, o in segs:
        if a <= addr < b:
            return o + (addr - a)
    return None

def cstr(addr, maxlen=200):
    o = v2o(addr)
    if o is None:
        return None
    e = data.find(b'\0', o, o + maxlen)
    if e < 0:
        return None
    try:
        s = data[o:e].decode('ascii')
        return s if s else None
    except Exception:
        return None

sym_out = subprocess.run(['readelf', '--dyn-syms', '-W', LIB], capture_output=True, text=True).stdout
sym_by_addr = {}
sym_ranges = []
for line in sym_out.splitlines():
    m = re.match(r'\s*\d+:\s+([0-9a-f]+)\s+(\d+)\s+\S+\s+\S+\s+\S+\s+\S+\s+(\S+)', line)
    if m:
        addr = int(m.group(1), 16)
        size = int(m.group(2))
        sym_by_addr.setdefault(addr, m.group(3))
        if size:
            sym_ranges.append((addr, addr + size, m.group(3)))

def symname(addr):
    if addr in sym_by_addr:
        return sym_by_addr[addr]
    for a, b, n in sym_ranges:
        if a <= addr < b:
            return n + f'+{addr-a:#x}'
    return ''

def dump_table(base, limit=500):
    recs = []
    for i in range(limit):
        a = base + i * 0x18
        o = v2o(a)
        if o is None:
            break
        dllp, namep, func = struct.unpack_from('<QQQ', data, o)
        if func == 0 and namep == 0:
            break
        recs.append((a, cstr(dllp) or hex(dllp), cstr(namep) or hex(namep), func))
    return recs

def find_handlers(dll_sub=None, name_sub=None):
    dll_sub = (dll_sub or '').lower()
    name_sub = (name_sub or '').lower()
    for base in range(0x79bd000, 0x79e1000, 8):
        pass
    return

if __name__ == '__main__':
    for arg in sys.argv[2:]:
        if ':' in arg:
            nm, base = arg.split(':')
            base = int(base, 0)
        else:
            nm, base = hex(int(arg, 0)), int(arg, 0)
        recs = dump_table(base)
        print(f'=== {nm} table {base:#x}: {len(recs)} entries')
        for a, dll, name, func in recs:
            print(f'{dll:16s} {name:44s} {func:#x} {symname(func)}')
