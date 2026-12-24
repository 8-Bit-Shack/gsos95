import sys, os
os.chdir('/home/claude/repo2410/src'); sys.path.insert(0, '.')
import t3
t3.FILES[':SYSTEM.DISK:SYSTEM:GSOS95.PREFS'] = bytes([0x0D, 0])
f = sys.argv[1]; sys.argv = sys.argv[1:]
exec(compile(open(f).read(), f, 'exec'))
