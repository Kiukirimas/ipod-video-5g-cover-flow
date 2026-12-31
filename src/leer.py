"""Lector propio de recursos del firmware del iPod Video. Solo lee."""
import struct, collections
import os, zipfile

from version import X, IPSW
_fw = zipfile.ZipFile(IPSW).read(X.arch)
o = _fw[0x4600:0x4600 + X.LEN]
KN = {b' rtS', b'paMB', b'uneM', b'epyT', b'weiV', b'dmCT', b'enoN', b'mTDL', b'stiB'}


def bloques():
    out, i = [], 0
    while True:
        i = o.find(b'\x03\0\0\0', i)
        if i < 0:
            return out
        if i % 4 == 0 and i + 12 < len(o):
            _, tl, ns = struct.unpack_from('<3I', o, i)
            if 0 < tl < 65535 and 0 < ns < 50:
                S = [struct.unpack_from('<4s3I', o, i + 12 + k * 16) for k in range(ns)]
                if all(s[0] in KN for s in S) and 12 + ns * 16 + 12 * sum(s[1] for s in S) == tl:
                    res = []
                    for t, n, _, ts in S:
                        for x in range(n):
                            rid, _, off, sz = struct.unpack_from('<hHII', o, i + ts + 12 * x)
                            res.append((t[::-1].decode(), rid, i + tl + off, sz))
                    out.append((i, [(s[0][::-1].decode(), s[1]) for s in S], res))
        i += 4
