#!/usr/bin/env python3
"""Dump ES module imports/exports of every record in a panda .abc (es2abc output).
Usage: abc_modules.py modules.abc [--json]"""
import json, struct, sys

def uleb(d, p):
    r = s = 0
    while True:
        b = d[p]; p += 1
        r |= (b & 0x7f) << s; s += 7
        if not b & 0x80: return r, p

def u32(d, p): return struct.unpack_from('<I', d, p)[0], p + 4
def u16(d, p): return struct.unpack_from('<H', d, p)[0], p + 2

def string(d, off):
    _, p = uleb(d, off)
    return d[p:d.index(0, p)].decode('utf-8', 'replace')

def module_record(d, off):
    p = off
    n, p = u32(d, p)                       # literal-array size word
    n, p = u32(d, p)
    reqs = []
    for _ in range(n):
        o, p = u32(d, p); reqs.append(string(d, o))
    out = {'requests': reqs, 'imports': [], 'exports': []}
    n, p = u32(d, p)                       # regular imports
    for _ in range(n):
        local, p = u32(d, p); name, p = u32(d, p); i, p = u16(d, p)
        out['imports'].append([string(d, name), string(d, local), reqs[i]])
    n, p = u32(d, p)                       # namespace imports
    for _ in range(n):
        local, p = u32(d, p); i, p = u16(d, p)
        out['imports'].append(['*', string(d, local), reqs[i]])
    n, p = u32(d, p)                       # local exports
    for _ in range(n):
        local, p = u32(d, p); name, p = u32(d, p)
        out['exports'].append([string(d, name), string(d, local)])
    n, p = u32(d, p)                       # indirect exports
    for _ in range(n):
        name, p = u32(d, p); imp, p = u32(d, p); i, p = u16(d, p)
        out['exports'].append([string(d, name), string(d, imp) + ' from ' + reqs[i]])
    return out

def records(d):
    if d[:8] != b'PANDA\0\0\0': raise SystemExit('not a panda file')
    ncls, _ = u32(d, 28); idx, _ = u32(d, 32)
    for i in range(ncls):
        off, _ = u32(d, idx + 4 * i)
        name = string(d, off)
        _, p = uleb(d, off); p = d.index(0, p) + 1
        p += 4                              # super class
        _, p = uleb(d, p)                   # access flags
        nf, p = uleb(d, p); _, p = uleb(d, p)
        while d[p] != 0:                    # class tags
            tag = d[p]; p += 1
            if tag == 2: p += 1             # SOURCE_LANG
            elif tag == 7: p += 4           # SOURCE_FILE
            elif tag == 1:                  # INTERFACES
                k, p = uleb(d, p); p += 2 * k
            else: raise ValueError('unexpected class tag %#x in %s' % (tag, name))
        p += 1
        for _ in range(nf):
            p += 4                          # class_idx, type_idx
            no, p = u32(d, p); _, p = uleb(d, p)
            fname, value = string(d, no), None
            while d[p] != 0:
                tag = d[p]; p += 1
                if tag == 1: value, p = uleb(d, p)
                elif tag == 2: value, p = u32(d, p)
                else: raise ValueError('unknown field tag %#x' % tag)
            p += 1
            if fname == 'moduleRecordIdx': yield name, module_record(d, value)

if __name__ == '__main__':
    res = dict(records(open(sys.argv[1], 'rb').read()))
    if '--json' in sys.argv: print(json.dumps(res, indent=1)); sys.exit()
    native = {}
    for name, m in res.items():
        print(name.rsplit('/entry/', 1)[-1].rstrip(';'), ' exports:', [e[0] for e in m['exports']])
        for imp, _, src in m['imports']:
            if src.startswith(('@ohos', '@system', '@native')): native.setdefault(src, set()).add(imp)
        for src in m['requests']:
            if src.startswith(('@ohos', '@system', '@native')): native.setdefault(src, set())
    print('\nnative module requests:')
    for k in sorted(native): print(' ', k, sorted(native[k]))
