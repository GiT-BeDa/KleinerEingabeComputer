const fs = require('fs'), path = require('path');
const { chromium } = require(process.env.PLAYWRIGHT);
const [, , daten, seite, bilder] = process.argv;
let fehler = 0, n = 0;
const ok = (name, wahr, mehr = '') => { n++; if (!wahr) { fehler++; console.log('  FEHLER', name, mehr); } };

(async () => {
  const exe = fs.globSync(process.env.HOME + '/.cache/ms-playwright/chromium_headless_shell-*/*/chrome-headless-shell')[0];
  const browser = await chromium.launch({ executablePath: exe });
  async function laden(bild, breite = 1400) {
    const kontext = await browser.newContext({ viewport: { width: breite, height: 1000 } });
    const page = await kontext.newPage(); page.fehler = [];
    page.on('pageerror', e => page.fehler.push(String(e)));
    page.dialoge = []; page.antwort = false;
    page.on('dialog', d => { page.dialoge.push(d.message()); page.antwort ? d.accept() : d.dismiss(); });
    const pakete = fs.readFileSync(path.join(daten, bild + '.txt'), 'utf8').trim().split('\n').map(z => z.match(/../g).map(b => parseInt(b, 16)));
    await page.addInitScript(pakete => {
      window.gesendet = [];
      const k = { opened: false, h: null, async open() { this.opened = true; }, addEventListener(_, h) { this.h = h; },
        melde(p) { setTimeout(() => this.h({ data: new DataView(new Uint8Array(p).buffer) }), 0); },
        async sendReport(id, r) { r = [...r]; window.gesendet.push(r);
          if (r[2] === 22) pakete.forEach(p => this.melde(p));
          if (r[2] === 20) { const p = pakete.find(p => p[3] === r[3]); if (p) this.melde(p); } } };
      Object.defineProperty(navigator, 'hid', { value: { requestDevice: async () => [k] } });
      /* die Zwischenablage ist im Testbrowser gesperrt */
      Object.defineProperty(navigator, 'clipboard', { value: { writeText: async t => { window.kopiert = t; } } });
      window.pakete = pakete;
    }, pakete);
    await page.goto('file://' + path.resolve(seite));
    await page.click('text=Connect'); await page.waitForSelector('#kec-status tbody tr', { timeout: 5000 });
    page.zeile = async name => page.$$eval('#kec-status tbody tr', (z, name) => z.map(r => [...r.cells].map(c => c.textContent)).find(r => r[0] === name)?.slice(1).join('|'), name);
    page.hinweise = async () => page.$$eval('#kec-hints li', l => l.map(x => x.textContent));
    return page;
  }
  const gleich = async (p, name, soll) => { const ist = await p.zeile(name); ok(name, ist === soll, `soll ${soll}, ist ${ist}`); };

  let p = await laden('gut');
  for (const [name, soll] of Object.entries({ 'Device number': '1|not set', 'Board': 'C3 wire|not set', 'Chip ID': '0A33|F00D', 'Firmware': '0.841|0.841', 'Power from': 'own PC|other PC', 'PC connected': 'on|off', 'PC OS': 'Windows|Windows', 'Temperature': '41 °C|38 °C',
    'Temperature max': '48 °C|40 °C', 'Voltage': '4.93 V|4.56 V', 'Voltage min': '4.91 V|4.10 V', 'USB port': 'on|on', 'Port voltage': '4.90 V|4.55 V', 'Port voltage min': '4.87 V|4.53 V',
    'Converter': 'on|off', 'Power faults': '0|0', 'USB resets': '3|65535', 'USB restarts': '0|0', 'Device connects': '2|1', 'Bad packets': '70000|255 or more', 'Rescued inputs': '6|300' })) await gleich(p, name, soll);
  ok('keine Hinweise', (await p.hinweise()).length === 0, await p.hinweise());
  ok('Überschrift', (await p.textContent('h3 >> nth=1')).trim() === 'KEC Config' && await p.title() === 'KEC Config', await p.textContent('h3 >> nth=1'));
  ok('Fußzeile verweist auf Beitrag und GitHub', (await p.$$eval('.kec-footer a', l => l.map(a => a.href).join(' '))) === 'https://www.bk99.de/en/kec https://github.com/GiT-BeDa/KleinerEingabeComputer', 'Links');
  ok('kein Hinweis im Seitenkopf', !(await p.textContent('.container')).includes('Cavrak'), 'steht noch da');
  ok('Hinweis Seite A', (await p.textContent('#kec-since')).startsWith('Side A restarted'));
  if (bilder) await p.screenshot({ path: path.join(bilder, 'gut.png'), fullPage: true });
  /* Auffrischen liest nur, und ungespeicherte Eingaben bleiben stehen */
  await p.selectOption('[data-key="46"]', '4');
  ok('Android-Hinweis sofort', (await p.hinweise()).some(h => h.startsWith('Side B is set to Android')));
  await p.fill('[data-key="14"]', '77'); await p.locator('[data-key="14"]').blur(); /* Zahlenfelder sendet die Seite beim Verlassen */
  await p.evaluate(() => { window.gesendet = []; const q = window.pakete.find(q => q[3] === 100); q[4] = 4000 & 255; q[5] = 4000 >> 8; });
  await p.click('#kec-refresh'); await p.waitForTimeout(300);
  ok('nur GET_VAL', await p.evaluate(() => window.gesendet.length > 30 && window.gesendet.every(r => r[2] === 20)));
  await gleich(p, 'Voltage', '4.00 V|4.56 V');
  ok('zu niedrig', (await p.hinweise())[0].startsWith('Side A: voltage too low'), await p.hinweise());
  ok('Eingaben bleiben', await p.inputValue('[data-key="14"]') === '77' && await p.inputValue('[data-key="46"]') === '4');
  await p.click('#kec-copy'); const text = await p.evaluate(() => window.kopiert);
  ok('Kopie', text.includes('Bad packets         70000           255 or more\n') && text.includes('Side A: voltage too low') && text.startsWith('KEC STATUS          SIDE A          SIDE B\n'), text);
  /* Gerätenummer: Felder zeigen den Stand, Ändern schickt beide Werte an beide Seiten */
  ok('Gerätefelder', await p.inputValue('[data-key="140"]') === '1' && await p.inputValue('[data-key="141"]') === '2');
  await p.evaluate(() => { window.gesendet = []; }); await p.fill('[data-key="140"]', '513'); await p.locator('[data-key="140"]').blur(); await p.waitForTimeout(100);
  ok('Gerätenummer an beide Seiten', JSON.stringify(await p.evaluate(() => window.gesendet.map(r => r.slice(2, 7)))) === '[[23,21,140,1,2],[21,140,1,2,0]]', JSON.stringify(await p.evaluate(() => window.gesendet)));
  await p.evaluate(() => { window.gesendet = []; }); await p.selectOption('[data-key="141"]', '1'); await p.click('#submitButton'); await p.waitForTimeout(200);
  ok('Platinenstand und Speichern', await p.evaluate(() => window.gesendet.some(r => r[2] === 21 && r[3] === 141 && r[4] === 1) && window.gesendet.some(r => r[2] === 18) && window.gesendet.some(r => r[2] === 23 && r[3] === 18)));
  /* Rückfragen: Abbrechen sendet nichts, Zustimmen schickt an beide Seiten */
  for (const [knopf, typ] of [['Wipe Config', 10]]) {
    await p.evaluate(() => { window.gesendet = []; }); p.dialoge = []; p.antwort = false;
    await p.click('text=' + knopf); ok(knopf + ' abgebrochen', p.dialoge.length === 1 && await p.evaluate(() => window.gesendet.length) === 0);
    p.antwort = true; await p.click('text=' + knopf);
    ok(knopf + ' bestätigt', await p.evaluate(t => window.gesendet.length === 2 && window.gesendet[0][2] === 23 && window.gesendet[0][3] === t && window.gesendet[1][2] === t, typ));
  }
  await p.evaluate(() => { window.gesendet = []; }); p.dialoge = []; await p.click('text=Bootloader'); await p.waitForTimeout(100);
  ok('Bootloader erklärt nur', p.dialoge.length === 1 && p.dialoge[0].includes('F12 + A') && await p.evaluate(() => window.gesendet.length) === 0);
  ok('keine Skriptfehler', p.fehler.length === 0, p.fehler);

  p = await laden('stoerung');
  await gleich(p, 'Firmware', '0.829|0.841'); await gleich(p, 'USB restarts', '63 or more|2'); await gleich(p, 'PC OS', 'Android|Windows'); await gleich(p, 'Temperature', '38 °C|41 °C');
  const h = await p.hinweise(); const hat = t => ok(t, h.some(x => x.includes(t)), h.join('\n'));
  hat('Side A: the keyboard/mouse port was overloaded (down to 3.10 V)'); hat('Side B: voltage too low (down to 4.18 V, needs 4.30 V)');
  hat('Side A restarted its USB connection to the PC 63 or more time(s). Last reason: PC signal lost, no answer.'); hat('Side B restarted its USB connection to the PC 2 time(s). Last reason: PC did not reconnect.');
  hat('Side A is set to Android'); hat('different firmware'); hat('Side B refused the last update: the file is not KEC firmware.'); ok('sieben Hinweise', h.length === 7, h.join('\n'));
  if (bilder) await p.screenshot({ path: path.join(bilder, 'stoerung.png'), fullPage: true });
  ok('keine Skriptfehler', p.fehler.length === 0, p.fehler);

  p = await laden('stumm', 1000);
  await gleich(p, 'Firmware', '0.841|no answer'); await gleich(p, 'Bad packets', '70000|no answer'); await gleich(p, 'PC OS', 'Windows|Windows');
  ok('stumm', (await p.hinweise()).join() === 'Side B does not answer. It has no power, or the connection between the sides is disturbed.', await p.hinweise());
  if (bilder) await p.screenshot({ path: path.join(bilder, 'stumm.png'), fullPage: true });
  await browser.close();
  console.log(`${n} Prüfungen, ${fehler} Fehler`); process.exit(fehler ? 1 : 0);
})();
