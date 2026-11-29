# JavaScript: document.write, Rechnen, Schleifen, Funktionen, Texte
exec(open('tw1.py').read().split("# 1) Schnellstart")[0])
P = (b'HTTP/1.0 200 OK\r\nContent-Type: text/html\r\n\r\n<title>JS</title>'
     b'<p>A<script>document.write("Hallo " + (2+3*4));</script>B</p>'
     b'<script language="JavaScript">\n<!--\nfunction f(n){ if(n<2) return 1; return n*f(n-1); }\n'
     b'var s=""; for(var i=0;i<5;i++){ s += i; }\n'
     b'document.write("<p>F=" + f(6) + " S=" + s + "</p>");\n'
     b'var a=new Array(3,4,5); document.write("<p>L=" + a.length + " J=" + a.join("-") + "</p>");\n'
     b'var t="Apple IIgs"; document.write("<p>" + t.toUpperCase() + " " + t.indexOf("II") + " " + t.substring(0,5) + "</p>");\n'
     b'document.write("<p>D=" + (7/2) + " M=" + Math.max(3,9) + " T=" + typeof t + "</p>");\n'
     b'var o=0; while(true){ o++; if(o>9) break; } document.write("<p>W=" + o + "</p>");\n'
     b'// -->\n</script><noscript>KEIN</noscript>Ende')
net.pages[('10.1.1.1', 80, '/j')] = P
click(101, 193)
typ('frogfind.com/j'); key(0x0D)
L = lines(); print(L)
T = ' '.join(L)
check('AHallo 14B' in T.replace(' ', '') or 'Hallo 14' in T, 'document.write mitten im Text')
check('F=720' in T and 'S=01234' in T, 'Funktion/Rekursion und Schleife')
check('L=3' in T and 'J=3-4-5' in T, 'Array')
check('APPLE IIGS 6 Apple' in T, 'Text-Methoden')
check('D=3.5' in T and 'M=9' in T and 'T=string' in T, 'Zahlen/Math/typeof')
check('W=10' in T, 'while/break')
render(cpu, 'tjs1.png', 3)
print('ALLES OK' if ok else 'FEHLER')
