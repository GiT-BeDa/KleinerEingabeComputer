#!/usr/bin/env python3
"""Liest KEC-Diagnosewerte im Konfigurationsmodus (nur GET_VAL, ändert nichts). Wartet bis 15 min auf USB 3-1.2."""
import glob, os, select, struct, sys, time
PORT = sys.argv[1] if len(sys.argv) > 1 else '3-1.2'
D = f'/sys/bus/usb/devices/{PORT}/'
F = {78: ('Version hier', '<H'), 90: ('Version drüben', '<H'),
     100: ('SYS hier', '<H'), 101: ('Port hier', '<H'), 102: ('Flags hier', '<B'), 103: ('Störungen hier', '<B'), 104: ('SYS min hier', '<H'), 105: ('Port min hier', '<H'), 106: ('Port-Einschaltungen hier', '<B'),
     110: ('SYS drüben', '<H'), 111: ('Port drüben', '<H'), 112: ('Flags drüben', '<B'), 113: ('Störungen drüben', '<B'), 114: ('SYS min drüben', '<H'), 115: ('Port min drüben', '<H'), 116: ('Port-Einschaltungen drüben', '<B'),
     95: ('Anmeldungen hier', '<B'), 96: ('Anmeldungen drüben', '<B'),
     93: ('Pakete gut', '<I'), 94: ('beschädigt', '<I'), 97: ('UART-Fehler hier', '<B'),
     121: ('Wiederholungen drüben', '<H'), 122: ('beschädigt drüben', '<B'), 123: ('UART-Fehler drüben', '<B'), 124: ('Update-Fehler drüben', '<B'),
     125: ('ersetzte Tastenpakete', '<H'),
     126: ('USB-Neustarts', '<H'), 127: ('Grund', '<B'), 128: ('ms ohne SOF', '<I'), 129: ('SIE_STATUS', '<I'), 130: ('INTE', '<I'),
     131: ('Puffer EP1', '<I'), 132: ('USB-Adresse', '<I'),
     98: ('geliefert', '<I'), 99: ('erneut angefragt', '<I'), 120: ('Adresse', '<I')}
rd = lambda p: open(p).read().strip() if os.path.exists(p) else ''
def dev():
    if rd(D+'idVendor')+':'+rd(D+'idProduct') != '2e8a:107c': return
    for h in glob.glob('/sys/class/hidraw/hidraw*'):
        r = os.path.realpath(h+'/device')
        if f'/{PORT}/' in r and open(h+'/device/report_descriptor','rb').read(3) == b'\x06\x00\xff': return '/dev/'+os.path.basename(h)
end = time.time()+900
while not (d := dev()):
    if time.time() > end: sys.exit('Zeit abgelaufen')
    time.sleep(1)
print(time.strftime('%T'), d, rd(D+'serial'), flush=True)
time.sleep(6)
fd = os.open(d, os.O_RDWR | os.O_NONBLOCK)
def lesen():
    got = {}
    for i in F:
        data = bytes([i]+[0]*7); x = 0
        for b in data: x ^= b
        os.write(fd, bytes([6, 0xaa, 0x55, 20])+data+bytes([x])); t = time.time()+0.5
        while time.time() < t and i not in got:
            if select.select([fd], [], [], 0.1)[0]:
                r = os.read(fd, 64)
                if r[0] == 6 and r[3] == 20 and r[4] in F: got[r[4]] = struct.unpack_from(F[r[4]][1], r, 5)[0]
    return got

# Aufruf: kec_lesen.py [USB-Port] [Sekunden]; endet früher, sobald eine beobachtete Übertragung angekommen ist
DAUER = int(sys.argv[2]) if len(sys.argv) > 2 else 10
start = time.time(); alt = None; naechste = 0; ungleich = False; fertig = 0
while time.time()-start < DAUER and fertig < 3:
    g = lesen(); t = time.time()
    if g.get(78) != g.get(90): ungleich = True
    elif ungleich: fertig += 1
    if t >= naechste or fertig == 1:
        naechste = t+20
        rate = f", {(g.get(98,0)-alt[1])/(t-alt[0]):.0f} Worte/s" if alt else ''
        alt = (t, g.get(98, 0))
        print(time.strftime('%T'), f"{g.get(120,0)*100//262144} %{rate} |", ', '.join(f'{F[i][0]}: {g.get(i, "?")}' for i in F), flush=True)
    time.sleep(1)
