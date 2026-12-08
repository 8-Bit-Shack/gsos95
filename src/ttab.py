# Browser: Reiter wechseln. Strg-N vom ersten zum zweiten und dritten Reiter
# zeigt dessen Seite (tb_load: xf_bro_rst kam mit A = 0 zurueck, es kam immer
# die Seite des ersten Reiters).   python3 ttab.py
import sys
from twbase import *
import twbase
cpu = boot(); settle()
click(101, 193)
check(w('WIN') == 21, 'Internet-Fenster offen')
typ('about:keys'); key(0x0D)
t1 = bstr(0xFC00)
key(0x14)                                   # Strg-T: Reiter 2 mit der Startseite
t2 = bstr(0xFC00)
check(t1 != t2, 'Reiter 1 %r, Reiter 2 %r' % (t1, t2))
key(0x14); typ('about:fav'); key(0x0D)    # Reiter 3
t3_ = bstr(0xFC00)
check(t3_ not in (t1, t2), 'Reiter 3 %r' % t3_)
key(0x0E)
check(bstr(0xFC00) == t1, 'Strg-N: Reiter 1 (%r)' % bstr(0xFC00))
key(0x0E)
check(bstr(0xFC00) == t2, 'Strg-N: Reiter 2 (%r)' % bstr(0xFC00))
key(0x0E)
check(bstr(0xFC00) == t3_, 'Strg-N: Reiter 3 (%r)' % bstr(0xFC00))
key(0x17)
check(bstr(0xFC00) == t1, 'Strg-W: Reiter 3 zu, Reiter 1 (%r)' % bstr(0xFC00))
key(0x0E)
check(bstr(0xFC00) == t2, 'Strg-N: Reiter 2 (%r)' % bstr(0xFC00))
print('ALLES OK' if twbase.ok else 'FEHLER')
sys.exit(0 if twbase.ok else 1)
