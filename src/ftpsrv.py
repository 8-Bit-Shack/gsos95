# Kleiner FTP-Server fuer die Treiber-Tests (Marinetti, CoGS): Steuerung auf
# Port 21, Daten (PASV) auf Port 2000. data() liefert die Gegenstelle (netconn.Conn)
# der offenen Datenverbindung.
LIST_ROOT = (b'total 3\r\n'
    b'drwxr-xr-x   2 ftp  ftp      4096 Jan  1  2020 pub\r\n'
    b'-rw-r--r--   1 ftp  ftp      1234 Mar  3 12:00 README.TXT\r\n')
BIG = bytes((i * 7 + 3) & 0xFF for i in range(20000))
class FTPSrv:
    def __init__(s, net, ip, data):
        s.cmds = []; s.buf = b''; s.up = []; s.data = data; s.stor = False
        net.pages[(ip, 21, '*')] = s.ctl
        net.pages[(ip, 2000, '*')] = s.dsrv
    def dsrv(s, d):
        if d: s.up.append(d)
        return b''
    def ctl(s, d):
        if d is None: s.buf = b''; return b'220 apple2 FTP\r\n'
        s.buf += d; out = b''
        while b'\r\n' in s.buf:
            line, s.buf = s.buf.split(b'\r\n', 1)
            c = line.decode('latin-1'); s.cmds.append(c)
            v = c.split(' ', 1); arg = v[1] if len(v) > 1 else ''
            if v[0] == 'USER': out += b'331 Passwort bitte\r\n'
            elif v[0] == 'PASS': out += b'230 Drin\r\n'
            elif v[0] == 'TYPE': out += b'200 ok\r\n'
            elif v[0] == 'CWD': out += b'250 ok\r\n' if arg.rstrip('/') == '/pub' else b'550 Kein Verzeichnis\r\n'
            elif v[0] == 'PASV': out += b'227 Entering Passive Mode (10,1,1,2,7,208)\r\n'
            elif v[0] in ('LIST', 'RETR'):
                c = s.data()
                if c is None: out += b'425 keine Daten\r\n'; continue
                c.out += LIST_ROOT if v[0] == 'LIST' else BIG
                c.closing = True
                out += b'150 Daten\r\n'
            elif v[0] == 'STOR':
                if s.data() is None: out += b'425 keine Daten\r\n'; continue
                s.stor = True; out += b'150 Bitte senden\r\n'
        return out
    def closed(s, ctlconn):
        # Datenverbindung vom IIgs geschlossen: nach STOR kommt 226
        if s.stor and ctlconn is not None:
            s.stor = False; ctlconn.out += b'226 Fertig\r\n'
