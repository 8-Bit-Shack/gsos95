#!/usr/bin/env python3
"""GS/OS95-Update-Server (fuer den Mac oder jeden anderen Rechner im Netz).

Startet einen kleinen Server, den GS/OS95 in der Netzwerkumgebung als
"Update-Server" sieht. In seinem freigegebenen Ordner liegen
  GSOS95         das Programm aus dem neuesten Image (image/GSOS95_v*_System.hdv)
  BUILD a.b.c    Kennung des Builds (leere Datei)
Ist der Build neuer als der laufende, zeigt GS/OS95 in der Ordnerfreigabe
den Knopf "Update".

Aufruf (im Ordner gsos95, also dort, wo README.md liegt):
    python3 src/tools/updateserver.py            # Port 80 (HTTP) und 6502
    python3 src/tools/updateserver.py --image pfad/zum/Image.hdv

Ports: TCP 80 (Ordnerfreigabe, HTTP/1.0), UDP und TCP 6502 (Netzwerkumgebung).
Auf macOS ab 10.14 darf ein normaler Benutzer Port 80 oeffnen; sonst mit sudo.
Die Firewall des Macs muss eingehende Verbindungen fuer Python erlauben.
"""
import argparse, glob, os, re, socket, socketserver, sys, threading, http.server

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from pdtool import Vol      # noqa: E402

NAME = b'Update-Server'
AUX = 0xDB03


def newest_image(root):
    imgs = glob.glob(os.path.join(root, 'image', 'GSOS95_v*_System.hdv'))
    if not imgs:
        sys.exit('Kein Image unter image/ gefunden (--image angeben).')
    def key(p):
        m = re.search(r'_v(\d+)_', p)
        return int(m.group(1)) if m else 0
    return max(imgs, key=key)


def load(image):
    v = Vol(bytearray(open(image, 'rb').read()))
    info = v.lookup('SYSTEM/GSOS95')[2]
    data, _ = v.read(info)
    global AUX
    AUX = info['aux']
    root = os.path.dirname(os.path.dirname(os.path.abspath(image)))
    build = None
    vf = os.path.join(root, 'GSOS95-VERSION.txt')
    if os.path.exists(vf):
        build = open(vf).read().split()[0]
    m = re.search(r'_v(\d)(\d)(\d+)_', os.path.basename(image))
    if m:                                   # Dateiname hat Vorrang: v2176 -> 2.1.76
        build = '%s.%s.%s' % m.groups()
    if not build:
        sys.exit('Build-Nummer unbekannt.')
    return bytes(data), build


class Http(http.server.BaseHTTPRequestHandler):
    protocol_version = 'HTTP/1.0'

    def log_message(self, fmt, *a):
        print('HTTP', self.client_address[0], fmt % a)

    def send(self, body, ctype='text/plain'):
        self.send_response(200)
        self.send_header('Content-Type', ctype)
        self.send_header('Content-Length', str(len(body)))
        self.end_headers()
        self.wfile.write(body)

    def do_GET(self):
        prog, build = self.server.prog, self.server.build
        path = self.path
        if path.startswith('/?gs95'):
            lst = 'GSOS95-LISTE\n'
            lst += 'FB3%04X%08X GSOS95\n' % (AUX, len(prog))
            lst += 'F040000%08X BUILD %s\n' % (0, build)
            self.send(lst.encode('ascii'))
        elif path == '/GSOS95':
            self.send(prog, 'application/octet-stream')
        elif path.startswith('/BUILD'):
            self.send(b'')
        elif path == '/':
            self.send(('<html><body><h1>GS/OS95 Update-Server</h1><p>Build %s</p>'
                       '<p><a href="/GSOS95">GSOS95</a></p></body></html>' % build).encode(), 'text/html')
        else:
            self.send_error(404)


def hier():
    return b'GSOS95-HIER\r' + NAME + b'\rW\r'


def udp_loop():
    s = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
    s.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
    s.bind(('', 6502))
    while True:
        data, addr = s.recvfrom(1500)
        if data.startswith(b'GSOS95-WER'):
            print('Suche von', addr[0])
            s.sendto(hier(), addr)


class Tcp6502(socketserver.BaseRequestHandler):
    def handle(self):
        buf = b''
        self.request.settimeout(5)
        try:
            while buf.count(b'\r') < 3:
                d = self.request.recv(256)
                if not d:
                    break
                buf += d
        except OSError:
            pass
        if buf.startswith(b'GSOS95-WER'):
            print('Anfrage von', self.client_address[0])
            self.request.sendall(hier())


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('--image', help='Image mit dem neuen GS/OS95 (sonst das neueste unter image/)')
    ap.add_argument('--port', type=int, default=80)
    a = ap.parse_args()
    root = os.path.dirname(os.path.dirname(HERE))
    image = a.image or newest_image(root)
    prog, build = load(image)
    print('Image', image, '- Build', build, '-', len(prog), 'Bytes')
    threading.Thread(target=udp_loop, daemon=True).start()
    t = socketserver.ThreadingTCPServer(('', 6502), Tcp6502)
    t.allow_reuse_address = True
    threading.Thread(target=t.serve_forever, daemon=True).start()
    http.server.ThreadingHTTPServer.allow_reuse_address = True
    srv = http.server.ThreadingHTTPServer(('', a.port), Http)
    srv.prog, srv.build = prog, build
    print('Bereit: GS/OS95 > Netzwerkumgebung > Suchen > "Update-Server" > Ordner > Update')
    srv.serve_forever()


if __name__ == '__main__':
    main()
