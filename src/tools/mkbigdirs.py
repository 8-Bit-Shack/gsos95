import subprocess, shutil, sys
src, dst = sys.argv[1], sys.argv[2]
shutil.copy(src, dst)
def ad(p): subprocess.run(['python3', 'tools/add_dir.py', dst, p], check=True, capture_output=True)
def af(p): subprocess.run(['python3', 'tools/add_file.py', dst, p, '/tmp/bigdata.bin', '04', '0000'], check=True, capture_output=True)
open('/tmp/bigdata.bin', 'wb').write(bytes(range(256)) * 8)
n = 0
ad('/VIEL'); n += 1
for a in range(1, 13):
    ad('/VIEL/A%d' % a); n += 1
    for b in range(1, 12):
        ad('/VIEL/A%d/B%d' % (a, b)); n += 1
        if a <= 9:
            for c in range(1, 2):
                ad('/VIEL/A%d/B%d/C%d' % (a, b, c)); n += 1
                af('/VIEL/A%d/B%d/C%d/DATEN' % (a, b, c))
print(n)
