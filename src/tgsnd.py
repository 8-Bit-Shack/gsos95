#!/usr/bin/env python3
# 2.4.9/2.4.10: neue Programme im Startmenue (ui12.inc, Fensterarten 72..): Stoppuhr/Wecker, Snake
from twbase import *
import twbase, t3
cpu = boot(); settle()
X12 = 0x390000
def v(n): return cpu.rd16(X12 + lbl[n])
# 2.4.11: Klaenge in den Spielen - gs_run beobachtet die Zustaende (FXSEL = zuletzt verlangter Klang)
X = {5: 0x320000, 7: 0x340000, 8: 0x350000, 9: 0x360000, 12: 0x390000}
def fx(): return cpu.rd16(X[7] + lbl['FXSEL'])
def setfx(v): cpu.wr16(X[7] + lbl['FXSEL'], v)
def later(t=30):
    cpu.tickofs = getattr(cpu, 'tickofs', 0) + t; settle(); settle()
later()
check(cpu.rd16(X[12] + lbl['GSI']) == 1, 'erster Durchlauf: nur gemerkt')
def probe(name, addr, new, want, old=None):
    if old is not None: cpu.wr16(addr, old); later()
    setfx(0x55); cpu.wr16(addr, new); later()
    check(fx() == want, '%s -> Klang %d (ist %d)' % (name, want, fx()))
probe('Minen: Mine getroffen', ADDR + lbl['MST'], 2, 1, old=1)
probe('Minen: geschafft', ADDR + lbl['MST'], 3, 3, old=1)
probe('Schach: Zug', X[8] + lbl['SCMN'], 5, 7, old=4)
probe('Schach: Schach', X[8] + lbl['SCST'], 2, 6, old=0)
probe('Schach: matt', X[8] + lbl['SCST'], 3, 3, old=0)
probe('Snake: Futter', X[12] + lbl['CSNP'], 3, 7, old=2)
probe('Snake: aus', X[12] + lbl['CSNS'], 3, 1, old=1)
probe('Tetris: Reihe', X[12] + lbl['CTTL'], 2, 4, old=1)
probe('Tetris: aus', X[12] + lbl['CTTS'], 3, 1, old=1)
probe('Spider: gewonnen', X[9] + lbl['ZPWON'], 1, 3, old=0)
probe('FreeCell: gewonnen', X[9] + lbl['FCWON'], 1, 3, old=0)
# Tick nicht zu dicht
setfx(0x55); cpu.wr16(X[12] + lbl['CSNP'], 4); settle(); settle(); a = fx()
later(30); setfx(0x55); cpu.wr16(X[12] + lbl['CSNP'], 5); settle(); settle(); b = fx()
setfx(0x55); cpu.wr16(X[12] + lbl['CSNP'], 6); settle(); settle(); c = fx()
check(b == 7 and c == 0x55, 'Tick: zweiter gleich danach bleibt aus (%x %x %x)' % (a, b, c))
setfx(0x55); cpu.wr16(X[12] + lbl['CSNP'], 0); later()
check(fx() == 0x55, 'Punkte auf 0 (neues Spiel): kein Klang')
print('ALLES OK' if twbase.ok else 'FEHLER')
