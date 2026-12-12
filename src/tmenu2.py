# 2.2.3: Klick neben das Startmenue raeumt auch die offene Gruppe (Zubehoer) weg
src=open('t21.py').read().split("click(12,193)                      # Start")[0]
exec(src)
m=cpu.mem
px=lambda x,y: (m[0xE12000+y*160+x//2]>>(0 if x&1 else 4))&15
S2X=lbl['MNX'] if 'MNX' in lbl else 2
before=[px(x,y) for x in range(240,318,3) for y in range(60,180,3)]
click(12,193)
MNY=cpu.rd16(ADDR+lbl['itemy'])-3 if 'itemy' in lbl else 0
for (h,v) in [(40,MNY+8),(130,MNY+8)]:
    cpu.events += [(0,h,v,0)]; settle(); settle()
suby=cpu.rd16(ADDR+lbl['SUBY'])
for r in range(5):
    cpu.events += [(0,150,suby+2+r*12+6,0)]; settle(); settle()
    if cpu.rd16(ADDR+lbl['S2G']): break
g=cpu.rd16(ADDR+lbl['S2G']); render(cpu,'tmenu2a.png',3)
print('Gruppe offen', g)
click(300,20)
for i in range(3): settle()
render(cpu,'tmenu2b.png',3)
after=[px(x,y) for x in range(240,318,3) for y in range(60,180,3)]
diff=sum(1 for a,b in zip(before,after) if a!=b)
print('S2G', cpu.rd16(ADDR+lbl['S2G']), 'Restpixel', diff)
print('OK' if g and cpu.rd16(ADDR+lbl['S2G'])==0 and diff==0 else 'FAIL Gruppe bleibt stehen')
