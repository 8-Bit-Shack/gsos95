#!/usr/bin/env python3
# Legt auf der SD-Karte der AppleSqueezer das Abbild an, in das GS/OS95 das
# RAM-Laufwerk blockweise sichert (ab Build 2.1.80).
#
#   python3 mksdimage.py /Volumes/SDKARTE          # 32 MB (RAM-Laufwerk 32 MB)
#   python3 mksdimage.py /Volumes/SDKARTE 224      # 224 MB (RAM-Laufwerk 224 MB)
#
# Die Datei heisst RAMDISK.PO (genau so, ohne Nummer davor: GS/OS95 erkennt
# das Abbild am kurzen Namen RAMDISK; nach der ersten Sicherung zusaetzlich
# an einer Marke im Block 1). Sie wird mit Nullen gefuellt und in einem Zug
# geschrieben, damit sie auf einer frisch formatierten Karte am Stueck liegt
# (die AppleSqueezer meldet zerstueckelte Abbilder als "zu zerstueckelt").
# Hoechstens acht Abbilder pro Karte; RAMDISK.PO zaehlt mit.
import os, sys

def main():
    if len(sys.argv) < 2:
        sys.exit(__doc__ or 'Aufruf: mksdimage.py ORDNER [32|224]')
    folder = sys.argv[1]
    mb = int(sys.argv[2]) if len(sys.argv) > 2 else 32
    if mb not in (32, 224):
        sys.exit('Groesse 32 oder 224 (MB)')
    if not os.path.isdir(folder):
        sys.exit('Ordner nicht gefunden: %s' % folder)
    path = os.path.join(folder, 'RAMDISK.PO')
    if os.path.exists(path):
        sys.exit('%s gibt es schon (erst loeschen, wenn ein neues angelegt werden soll)' % path)
    blocks = mb * 2048
    st = os.statvfs(folder)
    if st.f_bavail * st.f_frsize < blocks * 512 + (1 << 20):
        sys.exit('Zu wenig Platz auf %s' % folder)
    chunk = bytes(1 << 20)
    with open(path, 'wb') as f:
        for i in range(mb):
            f.write(chunk)
            print('\r%d / %d MB' % (i + 1, mb), end='', flush=True)
        f.flush()
        os.fsync(f.fileno())
    print('\nAngelegt: %s (%d Bloecke). Karte auswerfen, in die AppleSqueezer stecken,' % (path, blocks))
    print('IIgs starten: GS/OS95 sichert das RAM-Laufwerk dann blockweise dorthin.')

if __name__ == '__main__':
    main()
