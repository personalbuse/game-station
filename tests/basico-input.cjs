const { chromium } = require(process.env.PLAYWRIGHT_CORE || 'playwright-core');
const { spawn } = require('node:child_process');
const { once } = require('node:events');
const fs = require('node:fs');
const os = require('node:os');
const path = require('node:path');
const assert = require('node:assert/strict');
const root = path.resolve(__dirname, '..');
const delay = ms => new Promise(r => setTimeout(r, ms));
(async () => {
  const temp = fs.mkdtempSync('/tmp/gs-basico-test-');
  fs.cpSync(path.join(root, 'assets'), path.join(temp, 'assets'), { recursive: true });
  fs.mkdirSync(path.join(temp, 'bin'));
  fs.symlinkSync(path.join(root, 'bin/native-runner'), path.join(temp, 'bin/native-runner'));
  fs.mkdirSync(path.join(temp, 'ROMS/N64'), { recursive: true });
  const nested = path.join(root, 'research/tools/libdragon/examples/timers/timers.z64');
  const flat = path.join(root, 'research/tools/libdragon/examples/timers.z64');
  fs.copyFileSync(fs.existsSync(nested) ? nested : flat, path.join(temp, 'ROMS/N64/timers.z64'));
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
      const makePad = (index) => ({
        id: 'Test Pad ' + index,
        index,
        connected: true,
        mapping: 'standard',
        buttons: Array.from({ length: 16 }, () => ({ pressed: false, value: 0 })),
        axes: [0, 0, 0, 0]
      });
      window.__pads = [makePad(0), makePad(1)];
      Object.defineProperty(navigator, 'getGamepads', { configurable: true, value: () => window.__pads });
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
        await delay(60);
      }
      throw new Error('timeout: ' + JSON.stringify(s));
    };
    const cfg = await page.evaluate(() => ({
      gopher: window.GS_CONFIG.cores.gopher64,
      psx: window.GS_CONFIG.cores['beetle-psx'],
      keys: window.GS_CONFIG.keys,
      retroKeys: window.GS_CONFIG.retroKeys,
      gamepads: window.GS_CONFIG.gamepad,
      retroGamepads: window.GS_CONFIG.retroGamepad,
      phone: window.GS_CONFIG.phone,
      retroPhone: window.GS_CONFIG.retroPhone
    }));
    assert.equal(cfg.gopher.name, 'Gopher64');
    assert.equal(cfg.gopher.layout, 'n64');
    assert.equal(cfg.psx.layout, 'dual-analog');
    assert.equal(cfg.keys[7], 'KeyZ');
    assert.equal(cfg.retroKeys.KeyX, 8);
    assert.deepEqual(cfg.gamepads, [15, 14, 13, 12, 9, 6, 1, 0, 7, 8, 2, 3, 5, 4]);
    assert.equal(cfg.phone[5], 'L2');
    assert.equal(cfg.retroPhone[8], 'A');

    // Configure all four local slots through the UI.
    await page.locator('#nav-players').click();
    await page.locator('#view-players').waitFor({ state: 'visible' });
    await page.locator('#device-0').selectOption('keyboard');
    await page.locator('#device-1').selectOption('pad0');
    await page.locator('#device-2').selectOption('pad1');
    await page.locator('#device-3').selectOption('off');
    await page.locator('#nav-library').click();
    await page.locator('#view-library').waitFor({ state: 'visible' });
    await page.locator('#games button.open[aria-label="Jugar timers"]').click();
    await page.locator('#game-stage').waitFor({ state: 'visible' });
    await until(s => s.active && s.core === 'gopher64' && s.fps > 0);
    await page.waitForFunction(() => (document.getElementById('game-info')?.textContent || '').includes('Gopher64 en ejecución'));
    await until(s => s.active && s.input_words.every(v => v === 0));

    // Slot 1: keyboard, slot 2: pad0 button A (bit 7), slot 3: pad1 stick, slot 4: off.
    await page.keyboard.down('ArrowRight');
    await page.evaluate(() => {
      window.__pads[0].buttons[0] = { pressed: true, value: 1 };
      window.__pads[1].axes = [1, 0, 0, 0];
    });
    const expected = [80 << 16, 128, 85 << 16, 0];
    const got = await until(s => JSON.stringify(s.input_words) === JSON.stringify(expected));
    console.log('four-slot words', got.input_words);

    // Blur must release all local slots and keep them suppressed until release.
    await page.evaluate(() => window.dispatchEvent(new Event('blur')));
    await until(s => s.input_words.every(v => v === 0), 5000);
    await delay(350);
    let s = await session();
    assert.deepEqual(s.input_words, [0, 0, 0, 0], 'held input came back after blur');
    // Still held: release all, then press again -> must work.
    await page.keyboard.up('ArrowRight');
    await page.evaluate(() => {
      window.__pads[0].buttons[0] = { pressed: false, value: 0 };
      window.__pads[1].axes = [0, 0, 0, 0];
    });
    await delay(120);
    await page.evaluate(() => { window.__pads[0].buttons[0] = { pressed: true, value: 1 }; });
    await until(s => s.input_words[1] === 128, 5000);
    await page.evaluate(() => { window.__pads[0].buttons[0] = { pressed: false, value: 0 }; });
    await until(s => s.input_words.every(v => v === 0), 5000);

    // Pause/resume wait for release.
    await page.evaluate(() => { window.__pads[0].buttons[0] = { pressed: true, value: 1 }; });
    await until(s => s.input_words[1] === 128, 5000);
    await page.keyboard.press('Escape');
    await page.locator('#pause-overlay').waitFor({ state: 'visible' });
    await until(s => s.paused && s.input_words.every(v => v === 0));
    await page.locator('#resume-button').click();
    await page.locator('#pause-overlay').waitFor({ state: 'hidden' });
    await until(s => !s.paused);
    await delay(350);
    s = await session();
    assert.deepEqual(s.input_words, [0, 0, 0, 0], 'held pad reached game after resume');
    await page.evaluate(() => { window.__pads[0].buttons[0] = { pressed: false, value: 0 }; });
    await delay(120);
    await page.evaluate(() => { window.__pads[0].buttons[0] = { pressed: true, value: 1 }; });
    await until(s => s.input_words[1] === 128, 5000);

    console.log('basico input test PASS');
    assert.deepEqual(errors, []);
  } finally {
    if (browser) await browser.close().catch(() => {});
    child.kill('SIGTERM');
    await Promise.race([once(child, 'exit'), delay(5000)]);
    if (child.exitCode === null) child.kill('SIGKILL');
    fs.rmSync(temp, { recursive: true, force: true });
  }
})().catch(e => { console.error(e); process.exitCode = 1; });
