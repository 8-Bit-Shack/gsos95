# 2.1.66: Chat zwischen zwei IIgs (Uthernet II): Empfang auf Port 6502, Senden, Fenster springt nach vorn
exec(open('tw1.py').read().split("# 1) Schnellstart")[0])
X6 = 0x330000
def w6(n): return cpu.rd16(X6 + lbl[n])
def pstr(n): a = X6 + lbl[n]; return bytes(cpu.mem[a + 1:a + 1 + cpu.mem[a]])
def hist():
    out = []
    for i in range(8):
        a = X6 + lbl['CHH'] + i * 36
        if cpu.mem[a]: out.append((cpu.mem[a + 1], bytes(cpu.mem[a + 2:a + 2 + cpu.mem[a]]).decode('latin-1')))
    return out
def idle(n=4):
    for _ in range(n): settle(); cpu.events.append((0, 200, 150, 0)); settle()
def typ(s):
    for c in s: key(ord(c))
got = []
def peer(data):
    if data: got.append(data)
    return None
net.pages[('10.0.2.99', 6502, '*')] = peer
# Start > Programme > Internet > Chat
key(9); key(0x15); key(0x0A); key(0x0A); key(0x15)
for i in range(8): key(0x0A)
key(0x0D)
idle()
check(w('WIN') == 44, 'Chat-Fenster offen (%d)' % w('WIN'))
check(w6('CHON') == 1 and chip.sock[3]['st'] == 0x14, 'Socket 3 lauscht (%x)' % chip.sock[3]['st'])
check(chip.be(0x0704) == 6502, 'Port 6502 (%d)' % chip.be(0x0704))
check(pstr('CHNM_') == b'IIgs', 'Standardname IIgs')
render(cpu, 'tchat_a.png', 3)
# Nachricht kommt an
ok = chip.client(3, b'GSOS95-CHAT\r10.0.2.99\rAnna\rHallo Marc, wie geht es dem IIgs heute?\r')
idle()
h = hist(); print(h)
check(ok and w6('CHCNT') == 1, 'Nachricht empfangen')
check(h[-2:] == [(0, 'Anna: Hallo Marc, wie geht es dem'), (0, 'IIgs heute?')], 'im Verlauf, am Leerzeichen umbrochen')
check(pstr('CHTO_') == b'10.0.2.99', 'Antwortadresse uebernommen (%r)' % pstr('CHTO_'))
check(chip.sock[3]['st'] == 0x14, 'danach wieder lauschen')
# antworten: Feld Nachricht, Return sendet
check(w6('CHF') == 2, 'gleich im Feld Nachricht (%d)' % w6('CHF'))
typ('Hi Anna!')
key(0x0D); idle()
print(got)
check(got == [b'GSOS95-CHAT\r10.0.2.15\rIIgs\rHi Anna!\r'], 'gesendet: %r' % got)
check(hist()[-1] == (1, 'IIgs: Hi Anna!') and pstr('CHTX') == b'' and w6('CHMSG') == 0, 'eigene Zeile, Eingabe leer')
check(t3.FILES.get(':SYSTEM.DISK:SYSTEM:GSOS95.CHAT', b'')[:10] == b'\x0910.0.2.99', 'Gegenstelle gemerkt')
render(cpu, 'tchat_b.png', 3)
# Name aendern (Klick ins Namensfeld)
click(32 + 190, 18 + 16 + 4)
check(w6('CHF') == 1, 'Klick: Namensfeld')
for i in range(4): key(8)
typ('Marc'); key(0x0D)
check(pstr('CHNM_') == b'Marc', 'Name geaendert')
# Fenster zu, Nachricht kommt: Fenster springt wieder auf
key(0x1B); idle()
check(w('WIN') != 44, 'Fenster zu')
chip.client(3, b'GSOS95-CHAT\r10.0.2.99\rAnna\rBist du noch da?\r')
idle(6)
check(w('WIN') == 44 and hist()[-1] == (0, 'Anna: Bist du noch da?'), 'neue Nachricht holt das Fenster nach vorn')
snds = getattr(cpu, 'sounds', [])
check(snds and snds[-1][0] == 0x0201, 'Ding ueber Generator 2')
if snds:
    pb = snds[-1][1]; p = pb[0] | pb[1] << 8 | pb[2] << 16
    wv = bytes(cpu.mem[p:p + 4401])
    check(0 not in wv[:4400] and wv[4400] == 0 and len(set(wv[:4400])) > 2, 'Ding-Wellenform ohne Nullbytes, Ende markiert')
# Gegenstelle nicht erreichbar
click(32 + 60, 18 + 16 + 4)
for i in range(12): key(8)
typ('10.0.2.77'); key(0x0A); key(0x0A)
typ('Test'); key(0x0D); idle()
check(w6('CHMSG') == 5 and pstr('CHTX') == b'Test', 'nicht erreichbar: Meldung, Text bleibt')
render(cpu, 'tchat_c.png', 3)
# kaputte Nachricht wird ignoriert
n = w6('CHCNT')
chip.client(3, b'HALLO\r1\r2\r3\r'); idle()
check(w6('CHCNT') == n and chip.sock[3]['st'] == 0x14, 'fremde Daten ignoriert')
print('ALLES OK' if ok else 'FEHLER')
