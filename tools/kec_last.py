#!/usr/bin/env python3
"""Lasttest der Verbindung im Konfigurationsmodus: schickt N-mal „LED der anderen Seite blinken“ und zählt dort beschädigte Pakete.
Ändert keine Einstellungen. Aufruf: kec_last.py <USB-Port> <Anzahl>"""
import glob, os, select, struct, sys, time
PORT, N = sys.argv[1], int(sys.argv[2])
rd = lambda f: open(f'/sys/bus/usb/devices/{PORT}/{f}').read().strip()
assert rd('idVendor')+':'+rd('idProduct') == '2e8a:107c' and rd('product') == 'KEC', 'KEC nicht im Konfigurationsmodus'
dev = [h for h in glob.glob('/sys/class/hidraw/hidraw*') if f'/{PORT}/' in os.path.realpath(h+'/device') and open(h+'/device/report_descriptor','rb').read(3) == b'\x06\x00\xff']
fd = os.open('/dev/'+os.path.basename(dev[0]), os.O_RDWR | os.O_NONBLOCK)
def senden(typ, data):
    data = bytes(data)+bytes(8-len(data)); x = 0
    for b in data: x ^= b
    p = bytes([6, 0xaa, 0x55, typ])+data+bytes([x])
    while True:
        try: os.write(fd, p); return
        except BlockingIOError: time.sleep(0.0005)
def wert(i, fmt):
    for _ in range(5):
        senden(20, [i]); t = time.time()+0.4
        while time.time() < t:
            if select.select([fd], [], [], 0.05)[0]:
                r = os.read(fd, 64)
                if r[0] == 6 and r[3] == 20 and r[4] == i: return struct.unpack_from(fmt, r, 5)[0]
def stand(): return {'drüben beschädigt': wert(122, '<B'), 'hier beschädigt': wert(94, '<I'), 'hier gut': wert(93, '<I'), 'Version drüben': wert(90, '<H')}
print(time.strftime('%T'), rd('serial'), 'vorher', stand(), flush=True)
start = time.time()
for n in range(N):
    senden(23, bytes([9])+os.urandom(7))  # Blinkbefehl, die sieben Datenbytes wertet die Gegenseite nicht aus
    if n % 1000 == 999: print(time.strftime('%T'), n+1, 'drüben beschädigt:', wert(122, '<B'), flush=True)
dauer = time.time()-start; time.sleep(2.5)
print(time.strftime('%T'), f'{N} Pakete in {dauer:.1f} s, nachher', stand())
