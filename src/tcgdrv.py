# The CoGS driver with more than one thing in flight (cogsdrv.inc): frames
# for a socket nobody is reading at the moment are kept, a CONNECT that was
# given up frees its socket, and a reader with a small buffer gets what fits.
#   python3 tcgdrv.py            all six runs, each in its own emulator
#   python3 tcgdrv.py <mode>     one of: mail, esc, msn, msnd, ftp550, clock, clockoff
# Uses the start of tw5.py (emulator, card simulator, browser helpers). Where
# the simulator is changed to act like the card, the line is marked REAL.
import sys, os, subprocess
sys.path.insert(0, '.')
MODES = ['mail', 'esc', 'msn', 'msnd', 'ftp550', 'clock', 'clockoff']
if len(sys.argv) < 2:
    bad = []
    for m in MODES:
        r = subprocess.run([sys.executable, sys.argv[0], m], capture_output=True, text=True)
        last = [l for l in r.stdout.split('\n') if l.startswith('RESULT')]
        print('\n'.join(l for l in r.stdout.split('\n') if l.startswith(('ok ', 'FEHLER', 'FAIL', 'RESULT', '  ok', 'not ok')) or 'FEHLER' in l))
        if not last or not last[-1].endswith('OK'): bad.append(m)
    print('ALLES OK' if not bad else 'FEHLER: %s' % ' '.join(bad))
    sys.exit(1 if bad else 0)
MODE = sys.argv[1]
if MODE == 'msnd': MODE = 'msn'; os.environ['DELAY'] = '1'
exec(open('tw5.py').read().split("click(101, 193)\ntyp('frogfind.com')")[0])

def idle(n=8):
    for i in range(n): settle()

# ---------------------------------------------------------------- mail
if MODE == 'mail':
    net.dns['mail.test'] = '10.1.1.3'
    SMALL = b'From: a@test\r\nSubject: Klein\r\n\r\nKurzer Text.\r\n'
    BIGM = b'From: b@test\r\nSubject: Gross\r\n\r\n' + b''.join(
        b'Zeile %04d mit etwas Text darin, damit die Nachricht lang wird.\r\n' % i for i in range(330))
    MBOX = [SMALL, BIGM]
    print('big message bytes', len(BIGM))
    PL = []; PB = {'buf': b''}
    def pop(d):
        if d is None: PB['buf'] = b''; return b'+OK POP3 bereit\r\n'
        PB['buf'] += d; out = b''
        while b'\r\n' in PB['buf']:
            line, PB['buf'] = PB['buf'].split(b'\r\n', 1)
            c = line.decode(); PL.append(c); v = c.split(' ')
            if v[0] == 'USER': out += b'+OK\r\n'
            elif v[0] == 'PASS': out += b'+OK drin\r\n'
            elif v[0] == 'STAT': out += b'+OK %d 999\r\n' % len(MBOX)
            elif v[0] == 'TOP': out += b'+OK\r\n' + MBOX[int(v[1]) - 1].split(b'\r\n\r\n')[0] + b'\r\n\r\n.\r\n'
            elif v[0] == 'RETR': out += b'+OK\r\n' + MBOX[int(v[1]) - 1].replace(b'\r\n.', b'\r\n..') + b'.\r\n'
            elif v[0] == 'QUIT': out += b'+OK tschuess\r\n'
        return out
    net.pages[('10.1.1.3', 110, '*')] = pop
    click(101, 193)
    typ('pop://ich:geh%40im@mail.test/'); key(0x0D); idle()
    T = txt(); print('INBOX', T[:200], PL)
    check(w('NCARD') == 2 and b'Klein' in T and b'Gross' in T, 'POP3 inbox over CoGS')
    click(250, 150); click(150, 28); typ('pop://ich:geh%40im@mail.test:110/1'); key(0x0D); idle()
    T = txt(); print('MSG1', T[:120])
    check(b'Kurzer Text' in T, 'small message over CoGS')
    t0 = cpu.icount // 40000
    click(250, 150); click(150, 28); typ('pop://ich:geh%40im@mail.test:110/2'); key(0x0D); idle(12)
    t1 = cpu.icount // 40000
    T = txt(); print('MSG2', T[:300]); print('ticks used', t1 - t0, 'NERR', w('NERR'), 'WPTR', hex(w('WPTR')), 'rx left on card', len(card.rx))
    check(b'Zeile 0000' in T, 'big message (%d bytes) shown over CoGS' % len(BIGM))

# ---------------------------------------------------------------- clock
if MODE == 'clock':
    # the first page of a session sets the IIgs clock; with a CoGS card from the card's own
    card.ltime = (1, 1, 3876666000)   # 2026-11-04 19:40 local, seconds since 1904
    click(101, 193)
    typ('frogfind.com'); key(0x0D); idle()
    check(bstr(0xFC00) == b'FrogFind!', 'the page is up')
    check(('cogs', 0x0F) in net.log, 'the card was asked for its time (LOCALTIME)')
    print('time handed to WriteTimeHex', w('NT_Y'), w('NT_M') + 1, w('NT_D'), w('NT_H'), w('NT_MI'))
    check((w('NT_H'), w('NT_MI')) == (19, 40) and w('NT_Y') == 2026, 'and the IIgs clock is set from it')
    n = sum(1 for x in net.log if x == ('cogs', 0x0F))
    click(250, 150); click(150, 28); typ('frogfind.com'); key(0x0D); idle()
    check(sum(1 for x in net.log if x == ('cogs', 0x0F)) == n, 'once in a session')

if MODE == 'clockoff':
    # the card's own "set the clock automatically" is off: the IIgs clock is left alone
    card.ltime = (1, 0, 3876666000)
    click(101, 193)
    typ('frogfind.com'); key(0x0D); idle()
    check(bstr(0xFC00) == b'FrogFind!', 'the page is up')
    check(('cogs', 0x0F) in net.log, 'the card was asked for its time (LOCALTIME)')
    check(w('NT_Y') != 2026, 'the IIgs clock is not written (NT_Y %d)' % w('NT_Y'))

# ---------------------------------------------------------------- esc
if MODE == 'esc':
    # REAL: the card keeps connecting after the host gives up, and a CONNECT
    # on a socket that is not free answers CONNECTED with result 8.
    net.dns['a.test'] = '10.1.1.7'; net.dns['b.test'] = '10.1.1.8'
    net.pages[('10.1.1.7', 80, '/')] = H + b'<title>Seite A</title>Hier ist A.'
    net.pages[('10.1.1.8', 80, '/')] = H + b'<title>Seite B</title>Hier ist B.'
    _cmd = card.cmd
    ST = {'slow': True, 'held': None, 'polls': 0}
    def ccmd(op, p):
        if op == 0x10:
            sock = p[0]
            if sock in card.socks:                       # REAL
                card.frame(0x90, bytes([sock, 8])); return
            if ST['slow']:
                ST['slow'] = False
                n0 = len(card.rx); _cmd(op, p)            # sim opens and queues CONNECTED
                ST['held'] = bytes(card.rx[n0:]); del card.rx[n0:]   # hold it back (slow handshake)
                cpu.events.append((3, 160, 100, 0x1B, 0))  # user presses Esc while waiting
                return
        _cmd(op, p)
    card.cmd = ccmd
    _rd = card.io_rd
    def rd(r):
        if (r & 15) == 1 and ST['held'] is not None:
            ST['polls'] += 1
            if ST['polls'] > 400:                         # handshake completes later
                card.rx += ST['held']; ST['held'] = None
        return _rd(r)
    card.io_rd = rd
    click(101, 193)
    typ('a.test'); key(0x0D); idle()
    print('after Esc: NERR', w('NERR'), 'card sockets', {k: (v['ip'], v['port']) for k, v in card.socks.items()}, 'held', ST['held'] is not None)
    check(0 not in card.socks and ('cogs', 0x12) in net.log, 'Esc during a connect: the driver sends CLOSE and the card\'s socket 0 is free')
    for i in range(30): card.io_rd(1)      # let the held CONNECTED arrive
    for i in range(400): card.io_rd(1)
    print('rx queued on card', bytes(card.rx).hex())
    net.requests.clear()
    click(250, 150); click(150, 28); typ('b.test'); key(0x0D); idle()
    print('requests', net.requests)
    print('title', bstr(0xFC00), 'url', bstr(0xFD80), 'text', txt()[:80])
    got_a = bool(net.requests) and net.requests[-1][0] == ('10.1.1.7', 80) and b'Host: b.test' in net.requests[-1][1]
    check(not got_a and bool(net.requests) and net.requests[-1][0] == ('10.1.1.8', 80), 'the request for b.test goes to b.test, not down the connection to a.test')
    check(bstr(0xFC00) == b'Seite B', 'and page B is shown (%s)' % bstr(0xFC00))

# ---------------------------------------------------------------- msn
if MODE == 'msn':
    X10 = 0x370000
    def v10(n): return cpu.rd16(X10 + lbl[n])
    net.dns['irc.libera.chat'] = '10.1.1.30'
    IN = []; ST = {'nick': b''}
    def irc(d):
        if d is None: return b''
        IN.append(d); out = b''
        for ln in d.split(b'\r\n'):
            if ln.startswith(b'CAP REQ'): out += b':srv CAP * ACK :away-notify\r\n'
            if ln.startswith(b'NICK '): ST['nick'] = ln[5:]
            if ln.startswith(b'USER'): out += b':srv 001 ' + ST['nick'] + b' :Willkommen\r\n'
            if ln.startswith(b'JOIN #gsos95'):
                n = ST['nick']
                out += (b':' + n + b'!u@h JOIN :#gsos95\r\n:srv 353 ' + n + b' = #gsos95 :@Daniel Anna ' + n + b'\r\n'
                        b':srv 366 ' + n + b' #gsos95 :End\r\n')
            if ln.startswith(b'WHO #gsos95'):
                n = ST['nick']
                out += (b':srv 352 ' + n + b' #gsos95 d host srv Daniel H@ :0 GS Messenger\r\n'
                        b':srv 352 ' + n + b' #gsos95 a host srv Anna G :0 Anna Irc\r\n:srv 315 ' + n + b' #gsos95 :End\r\n')
        return out
    net.pages[('10.1.1.30', 6667, '*')] = irc
    if os.environ.get('DELAY'):
        # REAL: a server's answer reaches the card a network round trip after the
        # SEND (here 25 ms = 60,000 instructions), not in the same instant.
        PEND = []
        def irc_d(d):
            r = irc(d)
            if r: PEND.append((cpu.icount + 60000, r))
            return b''
        net.pages[('10.1.1.30', 6667, '*')] = irc_d
        _pump = card.pump
        def pump():
            while PEND and PEND[0][0] <= cpu.icount and 2 in card.socks:
                card.socks[2]['conn'].out += PEND.pop(0)[1]
            _pump()
        card.pump = pump
    def idl(n=12):
        for i in range(n): run(cpu, 200_000); settle()
    key(9); key(0x15); key(0x0A); key(0x0A); key(0x15)
    for i in range(10): key(0x0A)
    key(0x0D); idl(4)
    check(w('WIN') == 65, 'Messenger window open (WIN %d)' % w('WIN'))
    for c in b'\x08\x08\x08\x08\x08\x08\x08Marc': key(c)
    key(0x0D); idl(20)
    sent = b''.join(IN)
    print(sent)
    check(b'NICK Marc' in sent and b'JOIN #gsos95' in sent, 'signed in over CoGS')
    check(b'CAP END' in sent, 'CAP END sent: the CAP ACK that came before the SEND_ACK was kept')
    check(v10('MSON') == 2 and v10('MSREG') == 1 and v10('MSSOCK') == 2, 'MSON=%d MSREG=%d MSSOCK=%d' % (v10('MSON'), v10('MSREG'), v10('MSSOCK')))
    check(2 in card.socks and card.socks[2]['port'] == 6667 and ('cconnect', 'irc.libera.chat', 6667, 0) in net.log, 'card socket 2 to irc.libera.chat:6667, plain')
    check(v10('MSNC') == 2, 'two contacts (%d)' % v10('MSNC'))
    def hist(): return bytes(cpu.mem[X10 + lbl['MCH']: X10 + lbl['MCH'] + 4000])
    card.socks[2]['conn'].out += b':Daniel!d@h PRIVMSG Marc :Erste Nachricht\r\n'; idl(10)
    check(b'Erste Nachricht' in hist(), 'message received on socket 2 while idle')
    IN.clear()
    for c in b'Hi': key(c)
    key(0x0D); idl(4)
    check(b'PRIVMSG Daniel :Hi\r\n' in b''.join(IN), 'reply sent on socket 2')
    # A message that reaches the card while the browser is connecting on socket 0
    _cmd = card.cmd
    def ccmd(op, p):
        if op == 0x10 and p[0] == 0:
            card.frame(0x91, bytes([2]) + b':Daniel!d@h PRIVMSG Marc :Zweite Nachricht\r\n')
        _cmd(op, p)
    card.cmd = ccmd
    key(0x1B); idl(2)
    click(101, 193); idl(2)
    typ('frogfind.com'); key(0x0D); idl(12)
    print('browser title', bstr(0xFC00))
    check(bstr(0xFC00) == b'FrogFind!', 'page loaded on socket 0 with the Messenger signed in')
    idl(10)
    check(b'Zweite Nachricht' in hist(), 'a message that came during the page load is in the conversation')
    # A CLOSED for socket 2 that arrives during a page load
    def ccmd2(op, p):
        if op == 0x10 and p[0] == 0:
            card.socks.pop(2, None); card.frame(0x92, bytes([2, 0]))
        _cmd(op, p)
    card.cmd = ccmd2
    for i in range(3):                               # (the message opened its conversation window)
        if w('WIN') != 21: key(0x1B); idl(2)
    if w('WIN') != 21: click(101, 193); idl(2)
    check(w('WIN') == 21, 'the Internet window is in front again (WIN %d)' % w('WIN'))
    n16 = sum(1 for x in net.log if x == ('cogs', 0x10))
    click(250, 150); click(150, 28); typ('frogfind.com'); key(0x0D); idl(12)
    idl(10)
    check(sum(1 for x in net.log if x == ('cogs', 0x10)) == n16 + 1 and 2 not in card.socks, 'the page was loaded again and the card closed socket 2 meanwhile')
    print('MSON after remote close during load', v10('MSON'), 'MSERR', v10('MSERR'))
    check(v10('MSON') == 0, 'the Messenger sees that its connection closed during the page load')

# ---------------------------------------------------------------- ftp550
if MODE == 'ftp550':
    from ftpsrv import FTPSrv, BIG
    net.dns['ftp.apple2.org'] = '10.1.1.2'
    def conn(port):
        for so in card.socks.values():
            if so['port'] == port and 'conn' in so: return so['conn']
    srv = FTPSrv(net, '10.1.1.2', lambda: conn(2000))
    _ctl = srv.ctl
    def ctl(d):
        if d is not None and d.startswith(b'RETR /pub/fehlt.shk'):
            srv.cmds.append(d.decode().strip())
            return b'550 /pub/fehlt.shk: No such file or directory\r\n'
        if d is not None and d.startswith(b'CWD /pub/fehlt.shk'):
            srv.cmds.append(d.decode().strip())
            return b'550 Kein Verzeichnis\r\n'
        return _ctl(d)
    net.pages[('10.1.1.2', 21, '*')] = ctl
    click(101, 193)
    t0 = cpu.icount // 40000
    typ('ftp://ftp.apple2.org/pub/fehlt.shk'); key(0x0D); idle(10)
    t1 = cpu.icount // 40000
    T = txt()
    print(srv.cmds); print('TEXT', T[:300]); print('ticks', t1 - t0, 'NERR', w('NERR'), 'sockets left on card', list(card.socks))
    check(b'550' in T or b'No such file' in T, 'the server\'s 550 is shown')
    check(t1 - t0 < 600, 'answer within 10 s (%d ticks)' % (t1 - t0))

print('RESULT', MODE, 'OK' if ok else 'FAIL')
