set -e
CC=${CC65_BIN:-/home/claude/ext/cc65/bin}
python3 mkx5str.py >/dev/null      # (erzeugt auch rdtab.inc, das farcheck braucht)
python3 farcheck.py
python3 tools/chkrel.py $(ls *.inc *.s | grep -v 'str.inc\|scdata\|assets\|keyhtml') >/dev/null || { python3 tools/chkrel.py $(ls *.inc *.s | grep -v 'str.inc\|scdata\|assets\|keyhtml'); exit 1; }
python3 mkwebstr.py >/dev/null      # Versionstext (BUILD) fuer Hilfe > Info
python3 mkx5str.py
python3 assets.py >/dev/null
python3 split_assets.py >/dev/null
$CC/ca65 -g -l app.lst app.s -o app.o
python3 mkomf2.py
