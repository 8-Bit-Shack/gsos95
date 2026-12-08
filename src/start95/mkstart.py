# Baut start95.s zu einem GS/OS-Treiber (OMF, Typ $BB, Aux $0101).
# Verschiebungen werden durch dreimaliges Binden (Basis 0, $0204, $10000)
# ermittelt und als SUPER RELOC2/RELOC3 und cRELOC (Bank, Shift -16) abgelegt.
import subprocess, sys, os
CC=os.environ.get('CC65_BIN','/home/claude/ext/cc65/bin')
H=os.path.dirname(os.path.abspath(__file__))
def link(base):
    cfg=os.path.join(H,'b.cfg')
    open(cfg,'w').write('MEMORY { M: start=$%X, size=$10000, file=%%O; }\nSEGMENTS { CODE: load=M; }\n'%base)
    out=os.path.join(H,'b%X.bin'%base)
    subprocess.check_call([CC+'/ld65','-C',cfg,'-o',out,os.path.join(H,'start95.o')])
    return open(out,'rb').read()
def asm(hb):
    subprocess.check_call([CC+'/ca65','-D','HB=%d'%hb,'-l',H+'/start95.lst',H+'/start95.s','-o',H+'/start95.o'])
asm(1); c=link(0)
asm(0); a=link(0); b=link(0x204)
assert len(a)==len(b)==len(c)
r2=[];r3=[];bk=[]
i=0
while i<len(a):
    if a[i]!=b[i] or a[i]!=c[i]:
        wa=int.from_bytes(a[i:i+2],'little'); wb=int.from_bytes(b[i:i+2],'little')
        if (wb-wa)&0xFFFF==0x204:
            if i+2<len(a) and c[i+2]==(a[i+2]+1)&0xFF and a[i:i+2]==c[i:i+2]:
                r3.append(i); i+=3; continue
            assert a[i:i+2]==c[i:i+2], hex(i)
            r2.append(i); i+=2; continue
        if a[i:i+2]==b[i:i+2] and int.from_bytes(c[i:i+2],'little')-wa==1:
            assert wa==0; bk.append(i); i+=2; continue
        raise SystemExit('unklar bei %X'%i)
    i+=1
def superrec(typ,offs):
    body=bytearray([typ]); page=0; k=0
    offs=sorted(offs)
    while k<len(offs):
        p=offs[k]>>8
        while p>page:
            n=min(p-page,127); body.append(0x80|n); page+=n
        grp=[o for o in offs if o>>8==p]
        body.append(len(grp)-1); body+=bytes(o&0xFF for o in grp)
        k+=len(grp); page+=1
    return bytes([0xF7])+len(body).to_bytes(4,'little')+bytes(body)
code=a
body=bytearray()
body+=bytes([0xF2])+len(code).to_bytes(4,'little')+code
body+=superrec(0,r2)+superrec(1,r3)
for o in bk:
    tgt=0  # Bank-Referenz: Ziel im eigenen Segment, Wert 0 + Basis
    body+=bytes([0xF5,1,0xF0])+o.to_bytes(2,'little')+tgt.to_bytes(2,'little')
body+=b'\x00'
# Kopf (64 Bytes) wie im Original: OMF 2, LABLEN 10, Bankgroesse $10000,
# Lade- und Segmentname 'ASRamdisk '
hdr=bytearray.fromhex('aa03000000000000fc020000000a04020000010000100000000000000000000000000100000000002c004000')+b'          main      '
hdr[0x14:0x16]=b'\x00\x00'   # KIND: Code, statisch
assert len(hdr)==0x40
seg=hdr+body
seg[0:4]=len(seg).to_bytes(4,'little')
seg[8:12]=len(code).to_bytes(4,'little')
open(sys.argv[1] if len(sys.argv)>1 else H+'/START95','wb').write(seg)
print('Code',len(code),'RELOC2',len(r2),'RELOC3',len(r3),'Bank',len(bk),'Datei',len(seg))
