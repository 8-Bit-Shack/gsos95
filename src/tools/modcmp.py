import numpy as np, sys, subprocess, os
d=open(sys.argv[1],'rb').read(); NT=int(sys.argv[2]); RATE=26320.0
W='/tmp/mega/'; subprocess.check_call(['gcc','-O2','-w','-o',W+'docsim',os.path.dirname(os.path.abspath(__file__))+'/docsim.c']); subprocess.check_call([W+'docsim',W+'ram.bin',W+'log.bin',W+'out.raw',open(W+'o0.txt').read(),'4'])
eng=np.fromfile('/tmp/mega/out.raw',dtype=np.int16).reshape(-1,4).astype(np.float32)/ (127*255/2)
S=[]; q=1084+(max(d[952:1080])+1)*1024
for i in range(31):
    o=20+30*i; ln=((d[o+22]<<8)|d[o+23])*2
    S.append(dict(data=np.frombuffer(d[q:q+ln],dtype=np.int8).astype(np.float32)/128, ft=d[o+24]&15, vol=min(d[o+25],64), ls=((d[o+26]<<8)|d[o+27])*2, ll=((d[o+28]<<8)|d[o+29])*2)); q+=ln
order=list(d[952:952+d[950]])
ch=[dict(smp=0,per=0,vol=0,pos=0.0,on=False,tper=0,arp=0,ef=0,ep=0) for _ in range(4)]
spd=6; pos=0; row=0; tk=0; acc=0.0; ref=[]; info=[]
ARP=[2**(-n/12) for n in range(16)]
def render(c,n,per):
    s=S[c['smp']-1] if c['smp'] else None
    if not c['on'] or s is None or per<=0 or len(s['data'])<2: return np.zeros(n,np.float32)
    st=3546895.0/per/RATE; p=c['pos']+st*np.arange(n); c['pos']+=st*n
    L=len(s['data'])
    if s['ll']>2:
        le=min(s['ls']+s['ll'],L); ii=np.where(p<le,p,s['ls']+np.mod(p-s['ls'],le-s['ls'])).astype(int)
        return s['data'][np.clip(ii,0,L-1)]*c['vol']/64
    ii=p.astype(int); ok=ii<L
    return np.where(ok,s['data'][np.clip(ii,0,L-1)],0)*c['vol']/64
brk=None; jmp=None
for t in range(NT):
    if tk==0:
        brk=jmp=None
        for k in range(4):
            o=1084+order[pos]*1024+row*16+k*4; a,b,cc,dd=d[o:o+4]; sm=(a&0xF0)|(cc>>4); per=((a&15)<<8)|b; ef=cc&15; c=ch[k]
            c['ef'],c['ep']=ef,dd
            if sm: c['nsm']=sm; c['vol']=S[sm-1]['vol']
            if per and ef not in (3,5): c['smp']=c.get('nsm',0); c['per']=per; c['pos']=0.0; c['on']=True
            elif per: c['tper']=per
            if ef==12: c['vol']=min(dd,64)
            if ef==15 and dd and dd<32: spd=dd
            if ef==13: brk=(dd>>4)*10+(dd&15)
            if ef==11: jmp=dd
            if ef==14 and dd>>4==1: c['per']=max(113,c['per']-(dd&15))
            if ef==14 and dd>>4==2: c['per']=min(856,c['per']+(dd&15))
    n=int(acc+526.4); acc=acc+526.4-n
    outt=[]
    for k in range(4):
        c=ch[k]; per=c['per']; ef,ep=c['ef'],c['ep']
        if tk:
            if ef==1: c['per']=max(113,c['per']-ep); per=c['per']
            if ef==2: c['per']=min(856,c['per']+ep); per=c['per']
            if ef==10:
                c['vol']=min(64,c['vol']+(ep>>4)) if ep>>4 else max(0,c['vol']-(ep&15))
        if ef==0 and ep: per=c['per']*ARP[[0,ep>>4,ep&15][tk%3]]
        outt.append(render(c,n,per))
    ref.append(np.stack(outt,1)); info.append((pos,row,tk,[(c['smp'],c['ef'],c['ep'],c['vol']) for c in ch]))
    tk+=1
    if tk>=spd:
        tk=0; row+=1
        if jmp is not None: pos=jmp; row=0
        if brk is not None:
            if jmp is None: pos+=1
            row=brk
        if row>=64: row=0; pos+=1
        if pos>=len(order): pos=0
ref=np.concatenate(ref); m=min(len(ref),len(eng)); ref=ref[:m]; eng=eng[:m]
# Vergleich je Takt und Kanal: Pegel und Nulldurchgaenge
bad={}; i0=0; tot=0; nb=0
def zc(x): return int(np.sum((x[1:]>=0)!=(x[:-1]>=0)))
acc=0.0
for t,(pos,row,tk,cs) in enumerate(info):
    n=int(acc+526.4); acc=acc+526.4-n
    for k in range(4):
        a=ref[i0:i0+n,k]; b=eng[i0:i0+n,k]
        ra=float(np.sqrt(np.mean(a*a))); rb=float(np.sqrt(np.mean(b*b))); za,zb=zc(a),zc(b)
        if ra<0.01 and rb<0.01: continue
        tot+=1
        lv = rb/ra if ra>0.005 else 99
        zr = (zb+2)/(za+2)
        if lv<0.6 or lv>1.6 or zr<0.75 or zr>1.33:
            nb+=1; key=(cs[k][0], cs[k][1]); bad.setdefault(key,[]).append((pos,row,tk,k,round(lv,2),za,zb))
    i0+=n
print('Takte mit Klang',tot,'abweichend',nb)
for key,v in sorted(bad.items(), key=lambda x:-len(x[1])): print('Sample %d Effekt %X: %d'%(key[0],key[1],len(v)), v[:6])

print('ANTEIL %.4f' % (nb / max(tot, 1)))
