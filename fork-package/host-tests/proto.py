import re
ref = {
 "K1ABC FN42 33": ("F7 0C 23 8B 0D 18 40 00 00 00 00",
  "3 3 0 2 2 2 0 0 1 0 2 0 1 1 1 0 2 2 1 2 0 1 2 1 1 1 3 0 2 2 2 2 0 0 3 2 0 1 2 3 2 0 0 0 2 0 3 0 1 1 0 2 3 1 2 3 0 2 2 3 3 2 1 2 2 2 0 3 3 0 3 2 3 2 1 0 1 0 2 3 2 0 3 2 1 3 2 0 0 1 3 0 3 2 3 2 2 0 3 0 2 2 2 0 1 0 2 3 0 2 1 3 1 2 3 3 0 2 3 1 2 1 2 2 2 3 3 3 2 0 0 0 0 1 0 3 2 0 1 3 2 2 2 0 2 0 2 3 3 2 3 2 3 3 2 2 0 1 1 2 2 2"),
 "EP2MHB LL58 23": ("63 58 76 E5 AE D5 C0 00 00 00 00",
  "1 3 0 2 2 2 2 2 1 0 2 2 1 3 1 2 0 2 3 2 2 3 2 1 3 3 1 2 0 2 2 2 2 0 3 0 0 3 2 1 0 0 2 2 2 0 3 0 3 1 0 0 3 1 2 1 0 2 2 3 1 2 3 2 2 0 0 1 3 2 3 0 3 0 3 2 3 2 2 3 0 2 3 0 1 3 0 2 0 3 1 2 3 2 1 0 0 0 3 2 2 0 0 2 3 2 2 1 2 0 1 3 3 2 1 1 2 0 3 1 2 1 0 0 2 3 3 3 0 2 0 0 2 3 0 1 0 2 3 1 2 0 2 0 0 0 0 3 3 0 3 2 3 1 0 2 0 3 3 0 2 0"),
}
# sync vector recovered from the LSBs of the reference symbols
syncs = []
for m,(d,s) in ref.items():
    syms = [int(x) for x in s.split()]
    syncs.append([x & 1 for x in syms])
print("sync identical in both messages:", syncs[0] == syncs[1])
SYNC = syncs[0]
print(''.join(map(str,SYNC)))

def ch(c):
    if c.isdigit(): return int(c)
    if c.isalpha(): return ord(c) - 55
    return 36
def pack(msg):
    call, grid, pwr = msg.split()
    c = call.ljust(6) if call[2].isdigit() else (' ' + call).ljust(6)
    n = ch(c[0]); n = n*36 + ch(c[1]); n = n*10 + ch(c[2])
    for k in (3,4,5):
        v = 26 if c[k] == ' ' else ord(c[k]) - 65
        n = n*27 + v
    g = (179 - 10*(ord(grid[0])-65) - int(grid[2]))*180 + 10*(ord(grid[1])-65) + int(grid[3])
    m = g*128 + int(pwr) + 64
    bits = [(n >> (27-i)) & 1 for i in range(28)] + [(m >> (21-i)) & 1 for i in range(22)]
    return bits + [0]*31
def parity(x): return bin(x).count('1') & 1
P1, P2 = 0xF2D05351, 0xE4613C47
def conv(bits):
    reg = 0; out = []
    for b in bits:
        reg = ((reg << 1) | b) & 0xFFFFFFFF
        out += [parity(reg & P1), parity(reg & P2)]
    return out
def bitrev8(i): return int(format(i,'08b')[::-1],2)
def interleave(c):
    out = [0]*162; p = 0
    for i in range(256):
        j = bitrev8(i)
        if j < 162: out[j] = c[p]; p += 1
    return out
for m,(d,s) in ref.items():
    bits = pack(m)
    byts = ' '.join('%02X' % int(''.join(map(str,bits[i:i+8])).ljust(8,'0'),2) for i in range(0,88,8))
    syms = [int(x) for x in s.split()]
    tx = [SYNC[i] + 2*b for i,b in enumerate(interleave(conv(bits)))]
    print(m, "| packed bytes match:", byts[:32] == d[:32], "| symbols match:", tx == syms)
