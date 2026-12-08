# JavaScript-Einzelfaelle (testpages/js_faelle.txt): jedes Skript einzeln, Ausgabe "Nr:Ergebnis"
import sys
exec(open('tw1.py').read().split("# 1) Schnellstart")[0])
RAW = [l for l in open(sys.argv[1] if len(sys.argv) > 1 else 'testpages/js_faelle.txt').read().split('\n----\n') if l.strip()]
CASES = [r.split('\n=> ')[0] for r in RAW]
EXP = [r.split('\n=> ')[1].strip() if '\n=> ' in r else None for r in RAW]
body = b''.join(b'<p>%d:<script>' % i + c.strip().encode('latin-1') + b'</script>|</p>' for i, c in enumerate(CASES))
net.pages[('10.1.1.1', 80, '/x')] = b'HTTP/1.0 200 OK\r\nContent-Type: text/html\r\n\r\n<title>X</title>' + body
click(101, 193)
typ('frogfind.com/x'); key(0x0D)
T = ' '.join(lines())
import re
nf = 0
for i, e in enumerate(EXP):
    m = re.search(r'(?:^| )%d:(.*?)\|' % i, T)
    got = m.group(1).strip() if m else None
    if e is not None and got != e:
        nf += 1; print('FEHLER %d: %r erwartet %r  (%s)' % (i, got, e, CASES[i][:60]))
print('%d Faelle' % len(CASES)); print('ALLES OK' if nf == 0 else '%d Fehler' % nf)
jb = (cpu.rd16(0x340000 + lbl['QJBANK']) & 0xFF) << 16
def jw(a): return cpu.rd16(jb + a)
