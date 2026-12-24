# Zufallsklicks und -tasten gegen den Emulator: sucht Abstuerze und Haenger (kein Teil des Gesamttests)
import sys, random, traceback
from twbase import *
import t3
seed = int(sys.argv[1]); N = int(sys.argv[2]) if len(sys.argv) > 2 else 400
rnd = random.Random(seed)
cpu = boot(); settle()
log = []
def step(ev, desc):
    log.append(desc)
    cpu.events += ev
    for k in range(40):
        if run(cpu, 20_000_000, stop_at=ML) and not cpu.events: return True
    return False
try:
    for i in range(N):
        r = rnd.random()
        x, y = rnd.randrange(0, 320), rnd.randrange(0, 200)
        cpu.icount += 40000 * rnd.choice([1, 1, 5, 40, 130])
        if r < 0.45:
            ok = step([(0, x, y, 0), (1, x, y, 0), (2, x, y, 0)], 'click %d,%d' % (x, y))
        elif r < 0.60:
            ok = step([(0, x, y, 0), (1, x, y, 0), (2, x, y, 0), (1, x, y, 0), (2, x, y, 0)], 'dclick %d,%d' % (x, y))
        elif r < 0.75:
            x2, y2 = rnd.randrange(0, 320), rnd.randrange(0, 200)
            ev = [(0, x, y, 0), (1, x, y, 0)] + [(0, x + (x2 - x) * k // 5, y + (y2 - y) * k // 5, 0) for k in range(1, 6)] + [(2, x2, y2, 0)]
            ok = step(ev, 'drag %d,%d->%d,%d' % (x, y, x2, y2))
        elif r < 0.80:
            ok = step([(0, x, y, 0), (1, x, y, 0, 0x0800), (2, x, y, 0, 0x0800)], 'optclick %d,%d' % (x, y))
        else:
            c = rnd.choice([9, 13, 27, 8, 10, 11, 21, 32] + list(range(97, 123)))
            m = rnd.choice([0, 0, 0, 0x0100])
            if m and c in (ord('q'),): m = 0
            ok = step([(3, x, y, c, m)], 'key %d mods %x' % (c, m))
        if getattr(cpu, 'quit', None): print('beendet durch', log[-1], cpu.quit); break
        if not ok:
            print('HAENGER nach', log[-6:], 'PC %02X%04X' % (cpu.PBR, cpu.PC), 'NWIN', w('NWIN'), 'WIN', w('WIN')); break
    else:
        print('durch: %d Schritte, NWIN %d' % (N, w('NWIN')))
except StopIteration:
    print('beendet (Programmende) nach', log[-3:])
except Exception as e:
    print('AUSNAHME', repr(e)[:200], 'nach', log[-8:], 'PC %02X%04X' % (cpu.PBR, cpu.PC), 'NWIN', w('NWIN'), 'WIN', w('WIN'))
