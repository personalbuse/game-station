const { chromium } = require(process.env.PLAYWRIGHT_CORE || 'playwright-core');
const { spawn } = require('node:child_process');
const { once } = require('node:events');
const fs = require('node:fs');
const path = require('node:path');
const assert = require('node:assert/strict');
const root = path.resolve(__dirname, '..');
const delay = ms => new Promise(r => setTimeout(r, ms));
(async () => {
  const temp = fs.mkdtempSync('/tmp/gs-basico-dom-');
  fs.cpSync(path.join(root, 'assets'), path.join(temp, 'assets'), { recursive: true });
  fs.mkdirSync(path.join(temp, 'bin'));
  fs.symlinkSync(path.join(root, 'bin/native-runner'), path.join(temp, 'bin/native-runner'));
  const env = { ...process.env, STATION_HOST: '127.0.0.1', STATION_PORT: '0', PHONE_PORT: '0', CONTROLLER_DIR: path.join(temp, 'no-controller') };
  const child = spawn(path.join(root, 'bin/game-station'), [], { cwd: temp, env, stdio: ['ignore', 'pipe', 'pipe'] });
  let browser;
  try {
    const base = (await once(child.stdout, 'data'))[0].toString().trim().split(' ').pop();
    browser = await chromium.launch({ executablePath: process.env.BRAVE || '/usr/lib/brave-browser/brave', headless: true, args: ['--no-sandbox', '--disable-dev-shm-usage'] });
    const page = await browser.newPage({ viewport: { width: 1280, height: 720 } });
    page.setDefaultTimeout(20000);
    const errors = [];
    page.on('pageerror', e => errors.push(e.message));
    await page.addInitScript(() => {
      class FakeES {
        constructor(url) {
          this.url = url; this.onmessage = null; this.onerror = null; this.onopen = null;
          (window.__es = window.__es || {})[url] = this;
        }
        close() {}
      }
      window.EventSource = FakeES;
      window.__images = [];
      window.__srcHistory = [];
      window.__revoked = [];
      window.__blobSeq = 0;
      class FakeImage {
        constructor() { this.onload = null; this.onerror = null; this._src = ''; window.__images.push(this); }
        set src(value) { this._src = value; window.__srcHistory.push(value); }
        get src() { return this._src; }
      }
      window.Image = FakeImage;
      const origCreate = URL.createObjectURL.bind(URL);
      const origRevoke = URL.revokeObjectURL.bind(URL);
      URL.createObjectURL = function () { return 'blob:fake-' + (++window.__blobSeq); };
      URL.revokeObjectURL = function (url) { window.__revoked.push(url); };
      class FakeWS {
        constructor(url) {
          this.url = url; this.readyState = 1; this.bufferedAmount = 0;
          this.onopen = null; this.onclose = null; this.onerror = null; this.onmessage = null;
          this.sent = [];
          window.__fws = this;
        }
        send(data) { this.sent.push(data); }
        close() { this.readyState = 3; }
      }
      window.WebSocket = FakeWS;
    });
    await page.goto(base + '/basico');
    await page.locator('#view-inicio').waitFor({ state: 'visible' });
    await page.waitForFunction(() => window.__es && window.__es['/api/inputs'] && window.__fws);
    await page.evaluate(() => { window.__fws.onopen && window.__fws.onopen(); });
    // --- phones SSE controls-only updates skip UI ---
    await page.evaluate(() => {
      const root = document.getElementById('players');
      window.__mutations = 0;
      window.__mo = new MutationObserver(list => { window.__mutations += list.length; });
      window.__mo.observe(root, { subtree: true, childList: true, characterData: true, attributes: true });
      const es = window.__es['/api/inputs'];
      const snap = { running: true, address: 'http://127.0.0.1:9', connected: [false,false,false,false], controls: [[],[],[],[]], qr: ['qr1','qr2','qr3','qr4'], home_request: 0 };
      es.onmessage({ data: JSON.stringify(snap) });
    });
    await delay(100);
    let count = await page.evaluate(() => window.__mutations);
    assert(count > 0, 'initial phone UI update had no mutations?');
    await page.evaluate(() => { window.__mutations = 0; });
    await page.evaluate(() => {
      const es = window.__es['/api/inputs'];
      const snap = { running: true, address: 'http://127.0.0.1:9', connected: [false,false,false,false], controls: [['A'],['Start'],[],[]], qr: ['qr1','qr2','qr3','qr4'], home_request: 0 };
      es.onmessage({ data: JSON.stringify(snap) });
    });
    await delay(80);
    count = await page.evaluate(() => window.__mutations);
    assert.equal(count, 0, 'controls-only SSE update wrote DOM: ' + count);
    await page.evaluate(() => {
      window.__mutations = 0;
      const es = window.__es['/api/inputs'];
      const snap = { running: true, address: 'http://127.0.0.1:9', connected: [true,false,false,false], controls: [[],['Start'],[],[]], qr: ['qr1','qr2','qr3','qr4'], home_request: 0 };
      es.onmessage({ data: JSON.stringify(snap) });
    });
    await delay(80);
    count = await page.evaluate(() => window.__mutations);
    assert(count > 0, 'connected change did not update UI');
    assert.equal(await page.locator('#phone-status-0').textContent(), 'Celular 1 · Conectado');

    // --- image loader generation / object URL revocation ---
    const result = await page.evaluate(async () => {
      const fws = window.__fws;
      const status = (active) => ({ active, paused: false, error: null, fps: 0, frame_ms: 0, backend: null, core: null, game_id: active ? 'g' : null, unsupported: 0, input_words: [0,0,0,0], input_layout: 'n64', players: 4, disc_index: 0, disc_count: 0 });
      const frame = (seq) => {
        const b = new ArrayBuffer(12);
        const v = new DataView(b);
        v.setUint8(0, 1); v.setUint32(1, seq, true); v.setUint16(5, 320, true); v.setUint16(7, 240, true);
        new Uint8Array(b).set([0xff, 0xd8, 0xff, 0xd9], 8);
        return b;
      };
      fws.onmessage({ data: JSON.stringify(status(true)) });
      window.__images.length = 0; window.__srcHistory.length = 0; window.__revoked.length = 0;
      fws.onmessage({ data: frame(1) }); // image A loading -> blob:fake-1
      const a = window.__images[0];
      fws.onmessage({ data: frame(2) }); // pending B
      // clear image due to game change
      fws.onmessage({ data: JSON.stringify(status(false)) });
      const aCleared = a.onload === null;
      const revokedAfterClear = window.__revoked.slice();
      const screenAfterClear = document.getElementById('screen').hasAttribute('src');
      // new image C
      fws.onmessage({ data: JSON.stringify(status(true)) });
      fws.onmessage({ data: frame(3) }); // placeholder pending? actually clearImage then status active doesn't clear; pending B was cleared so new C
      const c = window.__images[window.__images.length - 1];
      c.onload(); // shows blob:fake-2
      const srcAfterC = document.getElementById('screen').getAttribute('src');
      // image D error -> revoked, screen stays C
      fws.onmessage({ data: frame(4) });
      const d = window.__images[window.__images.length - 1];
      d.onerror();
      const srcAfterDError = document.getElementById('screen').getAttribute('src');
      // image E -> load -> shows new, revokes old C
      fws.onmessage({ data: frame(5) });
      const e = window.__images[window.__images.length - 1];
      e.onload();
      const srcAfterE = document.getElementById('screen').getAttribute('src');
      return { aCleared, revokedAfterClear, screenAfterClear, srcAfterC, srcAfterDError, srcAfterE, revoked: window.__revoked.slice(), history: window.__srcHistory.slice(), blobs: window.__blobSeq };
    });
    console.log(JSON.stringify(result, null, 2));
    assert.equal(result.aCleared, true);
    assert.deepEqual(result.revokedAfterClear, ['blob:fake-1']);
    assert.equal(result.screenAfterClear, false);
    assert.equal(result.srcAfterC, 'blob:fake-2');
    assert.equal(result.srcAfterDError, 'blob:fake-2');
    assert.equal(result.srcAfterE, 'blob:fake-4');
    assert(result.revoked.includes('blob:fake-3'), 'errored image URL not revoked');
    assert(result.revoked.includes('blob:fake-2'), 'previous displayed URL not revoked');
    console.log('basico DOM guard + image race test PASS');
    assert.deepEqual(errors, []);
  } finally {
    if (browser) await browser.close().catch(() => {});
    child.kill('SIGTERM');
    await Promise.race([once(child, 'exit'), delay(5000)]);
    if (child.exitCode === null) child.kill('SIGKILL');
    fs.rmSync(temp, { recursive: true, force: true });
  }
})().catch(e => { console.error(e); process.exitCode = 1; });
