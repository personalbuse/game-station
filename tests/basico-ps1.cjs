const { chromium } = require(process.env.PLAYWRIGHT_CORE || 'playwright-core');
const { spawn } = require('node:child_process');
const { once } = require('node:events');
const fs = require('node:fs');
const path = require('node:path');
const assert = require('node:assert/strict');
const root = path.resolve(__dirname, '..');
const delay = ms => new Promise(r => setTimeout(r, ms));
(async () => {
  const temp = fs.mkdtempSync('/tmp/gs-basico-ps1-');
  fs.cpSync(path.join(root, 'assets'), path.join(temp, 'assets'), { recursive: true });
  fs.symlinkSync(path.join(root, 'bin'), path.join(temp, 'bin'));
  const ps1 = path.join(temp, 'ROMS/PS1/disc');
  fs.mkdirSync(ps1, { recursive: true });
  fs.writeFileSync(path.join(ps1, 'disc.cue'), 'FILE "disc.bin" BINARY\n  TRACK 01 MODE2/2352\n    INDEX 01 00:00:00\n');
  fs.writeFileSync(path.join(ps1, 'disc.bin'), Buffer.alloc(2352 * 40, 3));
  const env = { ...process.env, STATION_HOST: '127.0.0.1', STATION_PORT: '0', PHONE_PORT: '0', CONTROLLER_DIR: path.join(temp, 'no-controller') };
  const child = spawn(path.join(root, 'bin/game-station'), [], { cwd: temp, env, stdio: ['ignore', 'pipe', 'pipe'] });
  let stderr = '';
  child.stderr.on('data', d => stderr += d);
  let browser;
  try {
    const base = (await once(child.stdout, 'data'))[0].toString().trim().split(' ').pop();
    browser = await chromium.launch({ executablePath: process.env.BRAVE || '/usr/lib/brave-browser/brave', headless: true, args: ['--no-sandbox', '--disable-dev-shm-usage'] });
    const page = await browser.newPage({ viewport: { width: 1280, height: 720 } });
    page.setDefaultTimeout(30000);
    const errors = [];
    page.on('pageerror', e => errors.push(e.message));
    await page.addInitScript(() => {
      const makePad = (index) => ({ id: 'Pad ' + index, index, connected: true, mapping: 'standard', buttons: Array.from({ length: 16 }, () => ({ pressed: false, value: 0 })), axes: [0, 0, 0, 0] });
      window.__pads = [makePad(0)];
      Object.defineProperty(navigator, 'getGamepads', { configurable: true, value: () => window.__pads });
      window.__sent = [];
      const send = WebSocket.prototype.send;
      WebSocket.prototype.send = function (data) {
        try {
          if (data instanceof ArrayBuffer) window.__sent.push(Array.from(new Uint8Array(data)));
          else if (ArrayBuffer.isView(data)) window.__sent.push(Array.from(new Uint8Array(data.buffer, data.byteOffset, data.byteLength)));
        } catch (e) {}
        return send.apply(this, arguments);
      };
    });
    await page.goto(base + '/basico');
    await page.locator('#view-inicio').waitFor({ state: 'visible' });
    await page.getByText('Servidor conectado', { exact: true }).waitFor();
    const session = () => page.evaluate(async () => await (await fetch('/api/session')).json());
    const until = async (pred, ms = 15000) => {
      const end = Date.now() + ms; let s;
      while (Date.now() < end) {
        s = await session();
        if (pred(s)) return s;
        if (s.error) throw new Error('session error: ' + s.error);
        await delay(80);
      }
      throw new Error('timeout: ' + JSON.stringify(s));
    };
    await page.locator('#nav-players').click();
    await page.locator('#view-players').waitFor({ state: 'visible' });
    await page.locator('#device-0').selectOption('pad0');
    await page.locator('#device-1').selectOption('off');
    await page.locator('#device-2').selectOption('off');
    await page.locator('#device-3').selectOption('off');
    await page.locator('#nav-library').click();
    await page.locator('#view-library').waitFor({ state: 'visible' });
    await page.locator('#games button.open[aria-label="Jugar disc"]').click();
    await page.locator('#game-stage').waitFor({ state: 'visible' });
    const st = await until(s => s.active && s.core === 'beetle-psx' && s.input_layout === 'dual-analog');
    assert.equal(await page.evaluate(() => document.getElementById('game-info').textContent.includes('Beetle PSX en ejecución')), true);
    await until(s => s.active && s.input_words.every(v => v === 0));
    // Move only the right stick on pad 0; PS1 DualAnalog must send 24 bytes with right stick.
    await page.evaluate(() => {
      window.__sent.length = 0;
      window.__pads[0].buttons[2] = { pressed: true, value: 1 }; // Retro X bit 9
      window.__pads[0].axes = [0, 0, 1, 1];
    });
    await page.waitForFunction(() => {
      return window.__sent.some(p => p.length === 24 && (p[16] !== 0 || p[17] !== 0));
    }, null, { timeout: 5000 });
    const packets = await page.evaluate(() => window.__sent.filter(p => p.length === 24));
    const last = packets[packets.length - 1];
    const word = (last[0] | (last[1] << 8) | (last[2] << 16) | (last[3] << 24)) >>> 0;
    const right = last[16] | (last[17] << 8);
    console.log('ps1 word', word.toString(16), 'right', right.toString(16));
    assert.equal(word & (1 << 9), 1 << 9);
    assert.equal(last[16], 72);
    assert.equal(last[17], 72);
    await delay(300);
    const after = await session();
    assert(after.active && !after.error, JSON.stringify(after));
    console.log('basico PS1 right-stick test PASS', st.core, st.input_layout);
    assert.deepEqual(errors, []);
  } finally {
    if (browser) await browser.close().catch(() => {});
    child.kill('SIGTERM');
    await Promise.race([once(child, 'exit'), delay(5000)]);
    if (child.exitCode === null) child.kill('SIGKILL');
    fs.rmSync(temp, { recursive: true, force: true });
  }
})().catch(e => { console.error(e); process.exitCode = 1; });
