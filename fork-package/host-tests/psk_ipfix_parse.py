import struct, sys
ENT = 30351
NAMES = {1:'senderCallsign',2:'receiverCallsign',3:'senderLocator',4:'receiverLocator',5:'frequency',6:'sNR',8:'decodingSoftware',10:'mode',11:'informationSource'}
def parse(b, templates):
    ver, length, t, seq, oid = struct.unpack('>HHIII', b[:16])
    assert ver == 10, ver
    assert length == len(b), (length, len(b))
    off = 16; out = {'time': t, 'seq': seq, 'id': oid, 'rx': None, 'spots': []}
    while off < len(b):
        sid, slen = struct.unpack('>HH', b[off:off+4])
        assert slen % 4 == 0 and off + slen <= len(b), ('bad set len', sid, slen)
        body = b[off+4: off+slen]
        if sid in (2, 3):                       # (options) template set
            p = 0
            while p + 4 <= len(body):
                tid, cnt = struct.unpack('>HH', body[p:p+4]); p += 4
                if sid == 3: scope, = struct.unpack('>H', body[p:p+2]); p += 2
                if tid == 0: break              # padding
                fields = []
                for _ in range(cnt):
                    eid, flen = struct.unpack('>HH', body[p:p+4]); p += 4
                    ent = None
                    if eid & 0x8000:
                        ent, = struct.unpack('>I', body[p:p+4]); p += 4
                        eid &= 0x7FFF
                    fields.append((ent, eid, flen))
                templates[tid] = fields
            assert all(x == 0 for x in body[p:]), 'template padding must be zero'
        elif sid >= 256:
            fields = templates[sid]
            p = 0
            def rec(p):
                r = {}
                for ent, eid, flen in fields:
                    if flen == 0xFFFF:
                        n = body[p]; p += 1
                        v = body[p:p+n].decode('utf-8'); p += n
                    else:
                        v = int.from_bytes(body[p:p+flen], 'big', signed=(ent == ENT and eid == 6)); p += flen
                    r[(NAMES.get(eid, eid) if ent == ENT else ('flowStartSeconds' if eid == 150 else eid))] = v
                return r, p
            if sid == 0x9992:
                r, p = rec(p); out['rx'] = r
            else:
                while True:
                    # remaining bytes < 4 and all zero => padding
                    if len(body) - p < 4 and all(x == 0 for x in body[p:]): break
                    if len(body) - p <= 3: break
                    r, p = rec(p); out['spots'].append(r)
                assert all(x == 0 for x in body[p:]), 'record padding must be zero'
            if sid == 0x9992:
                assert all(x == 0 for x in body[p:]), 'rx padding must be zero'
        off += slen
    return out
if __name__ == '__main__':
    templates = {}
    for fn in sys.argv[1:]:
        o = parse(open(fn, 'rb').read(), templates)
        print(fn, 'templates known:', sorted(hex(k) for k in templates))
        print('  time', o['time'], 'seq', o['seq'], 'id', hex(o['id']))
        print('  rx   ', o['rx'])
        for s in o['spots']: print('  spot ', s)
