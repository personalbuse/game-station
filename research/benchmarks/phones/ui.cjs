// Run in Brave with an ephemeral browser profile and loopback-only requests.
const { chromium } = require(process.env.PLAYWRIGHT_CORE || "playwright-core");
const assert = require("node:assert/strict");

(async () => {
  const address = process.argv[2];
  const host = await (await fetch(address + "/api/host")).json();
  const qr = Buffer.from(await (await fetch(address + "/api/qr/2")).arrayBuffer());
  const browser = await chromium.launch({
    executablePath: process.env.BRAVE || "/usr/bin/brave",
    headless: true,
    chromiumSandbox: true
  });
  try {
    const page = await browser.newPage({ viewport: { width: 900, height: 480 } });
    page.setDefaultTimeout(6000);
    await page.route("**/*", route => new URL(route.request().url()).origin === address
      ? route.continue() : route.abort());
    await page.goto(address + "/play#" + host.codes[0]);
    await page.click("#menu");
    await page.click("#invite");
    const image = page.locator("#invitations img");
    await image.waitFor();
    assert.equal(await image.getAttribute("alt"), "QR para J2");
    assert.equal(await image.getAttribute("src"), "data:image/svg+xml;base64," + qr.toString("base64"));
    assert.equal(await page.locator(".manual-code").innerText(), host.codes[1]);
    await page.click("#previous");
    await page.click("#screen");
    await page.selectOption("#theme select", "Noche");
    await page.click('#styles [data-style="Arcade"]');
    await page.click("#previous");
    await page.click("#edit");
    await page.waitForSelector("#save");
    const button = page.locator('#board [data-control="A"]');
    const box = await button.boundingBox();
    const x = box.x + box.width / 2;
    const y = box.y + box.height / 2;
    await page.mouse.move(x, y);
    await page.mouse.down();
    await page.mouse.move(x - 60, y + 10, {steps: 6});
    await page.mouse.up();
    await page.click("#save");
    await page.waitForSelector("#menu");
    await page.reload();
    await page.waitForSelector("#menu");
    assert.equal(await page.locator("html").getAttribute("data-theme"), "Noche");
    assert.equal(await page.locator("#game").getAttribute("data-style"), "Arcade");
    const after = await button.boundingBox();
    assert(Math.abs(after.x - box.x + 60) < 1);
    console.log(JSON.stringify({browser: browser.version(), invitation_j2_qr_and_code: true,
      theme_after_reload: "Noche", style_after_reload: "Arcade", layout_after_reload: true}));
  } finally {
    await browser.close();
  }
})().catch(err => { console.error(err); process.exitCode = 1; });
