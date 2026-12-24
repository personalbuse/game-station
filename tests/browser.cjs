const { chromium } = require(process.env.PLAYWRIGHT_CORE || 'playwright-core')
const { spawn, execFileSync } = require('node:child_process')
const { once } = require('node:events')
const fs = require('node:fs')
const path = require('node:path')
const os = require('node:os')
const assert = require('node:assert/strict')
const root = path.resolve(__dirname, '..')
const delay = ms => new Promise(resolve => setTimeout(resolve, ms))

async function scan(locator, filename) {
  await locator.screenshot({path: filename})
  return execFileSync('zbarimg', ['--quiet','--raw', filename], {encoding:'utf8'}).trim()
}

async function connectPhone(browser, invitation) {
  const page = await browser.newPage({viewport:{width:850,height:430},hasTouch:true})
  await page.goto(invitation)
  await page.locator('#board').waitFor()
  const cdp = await page.context().newCDPSession(page)
  async function hold(...keys) {
    const points = []
    for (const key of keys) {
      const offset = {left:[.15,.5],right:[.85,.5],up:[.5,.15],down:[.5,.85]}[key]
      const rect = await page.locator(offset ? '[data-piece=pad]' : `[data-control="${key}"]`).boundingBox()
      assert(rect, key)
      points.push({x:rect.x+rect.width*(offset?.[0]??.5), y:rect.y+rect.height*(offset?.[1]??.5), id:points.length+1})
    }
    await cdp.send('Input.dispatchTouchEvent', {type:'touchStart',touchPoints:points})
  }
  async function release() {
    await cdp.send('Input.dispatchTouchEvent', {type:'touchEnd',touchPoints:[]})
    await delay(110)
  }
  async function press(key) { await hold(key); await delay(75); await release() }
  return {page, hold, release, press}
}

async function main() {
  const temp = fs.mkdtempSync('/tmp/station-couch-')
  fs.cpSync(path.join(root,'assets'),path.join(temp,'assets'),{recursive:true})
  fs.mkdirSync(path.join(temp,'bin'))
  fs.symlinkSync(path.join(root,'bin/native-runner'),path.join(temp,'bin/native-runner'))
  const lan = process.env.TEST_LAN
  const host = lan ? Object.values(os.networkInterfaces()).flat().find(a=>a.family==='IPv4'&&!a.internal)?.address : '127.0.0.1'
  assert(host)
  const controller = path.join(temp,'controller')
  const env = {...process.env, CONTROLLER_DIR:controller, PHONE_PORT:'0', STATION_HOST:host, STATION_PORT:process.env.STATION_PORT || '0', MANDOS_IP:host}
  const child = spawn(path.join(root,'bin/game-station'),[], {cwd:temp,env,stdio:['ignore','pipe','inherit']})
  let browser, tv
  try {
    const base = (await Promise.race([once(child.stdout,'data').then(([buf])=>buf.toString().trim().split(' ').pop()),once(child,'exit').then(()=>{throw Error('Servidor detenido')})]))
    browser = await chromium.launch({executablePath:process.env.BRAVE || '/usr/lib/brave-browser/brave',headless:true,args:['--autoplay-policy=document-user-activation-required']})
    tv = await browser.newPage()
    tv.setDefaultTimeout(10000)
    const errors = []
    tv.on('pageerror', err=>{errors.push(err.message); console.error(err)})
    const focused = () => tv.evaluate(()=>document.activeElement.getAttribute('aria-label') || document.activeElement.textContent.trim())
    const session = () => tv.evaluate(async()=>await (await fetch('/api/session')).json())
    const until = async predicate => {
      const start = Date.now()
      let s
      do {
        s=await session()
        if(predicate(s))return s
        await delay(80)
      } while(Date.now()-start<30000)
      throw Error('Estado inesperado: '+JSON.stringify(s))
    }
    await tv.goto(base)
    await tv.getByText(/Directorio de Controller no disponible/).waitFor()
    fs.symlinkSync(process.env.CONTROLLER_DIR || path.join(root,'../controller'),controller)
    await tv.getByRole('button',{name:'Reintentar'}).click()
    let invitation
    for(const [width,height] of [[1280,720],[1920,1080]]) {
      await tv.setViewportSize({width,height})
      const image = tv.getByAltText('QR del jugador 1')
      invitation = await scan(image,path.join(temp,'join.png'))
      assert.equal(new URL(invitation).hostname,host)
      const box=await image.boundingBox()
      assert(box.width>=200 && box.y+box.height<=height)
    }
    // A fresh TV document has no local activation. All actions below come from the phones.
    await tv.close()
    tv=await browser.newPage()
    tv.setDefaultTimeout(10000)
    tv.on('pageerror', err=>{errors.push(err.message);console.error(err)})
    await tv.goto(base)
    const hostPhone = await connectPhone(browser, invitation)
    await tv.getByText('Jugador 1 conectado').waitFor()
    await tv.waitForFunction(()=>document.activeElement.id==='import-games')
    await hostPhone.press('A')
    const uploadUrl = await scan(tv.getByAltText('QR de carga móvil'),path.join(temp,'upload.png'))
    assert.equal(uploadUrl,base+'/importar')
    const mobile = await browser.newPage({viewport:{width:390,height:844}})
    await mobile.goto(uploadUrl)
    const nestedDemo = path.join(root,'research/tools/libdragon/examples/timers/timers.z64')
    const demo = fs.existsSync(nestedDemo) ? nestedDemo : path.join(root,'research/tools/libdragon/examples/timers.z64')
    const files = [{name:'01 timers.z64', mimeType:'application/octet-stream',buffer:fs.readFileSync(demo)}]
    for(let i=2;i<=9;i++){
      const buffer=Buffer.alloc(4096); buffer.set([128,55,18,64,i])
      files.push({name:`0${i} Un título largo para comprobar el desplazamiento horizontal.z64`,mimeType:'application/octet-stream',buffer})
    }
    files.push({...files[0], name:'Copia.z64'})
    await mobile.locator('input[type=file]').setInputFiles(files)
    await mobile.getByText('Importados 9 · Duplicados 1').waitFor()
    assert.equal(await tv.locator('dialog[open]').count(),1)
    async function phoneHome(phone) {
      await phone.page.getByRole('button',{name:'Opciones del mando'}).tap()
      await phone.page.getByRole('button',{name:'Volver al menú principal'}).tap()
      await tv.waitForFunction(()=>!document.querySelector('dialog[open]') &&
        document.querySelector('nav button.active')?.textContent==='Inicio' &&
        document.activeElement.matches('.open'))
    }
    await phoneHome(hostPhone)
    await tv.reload()
    await tv.waitForFunction(()=>document.activeElement.getAttribute('aria-label')==='Jugar 01 timers')
    const oldInvite = await tv.evaluate(async()=> (await (await fetch('/api/phones')).json()).qr[0])
    await hostPhone.page.close()
    await tv.getByAltText('QR del jugador 1').waitFor()
    assert.equal(await tv.getByAltText('QR del jugador 1').getAttribute('src'),oldInvite)
    const p1=await connectPhone(browser,invitation)
    await tv.waitForFunction(()=>document.activeElement.getAttribute('aria-label')==='Jugar 01 timers')
    for(const [width,height] of [[1280,720],[1920,1080]]) {
      await tv.setViewportSize({width,height})
      for(let i=0;i<7;i++)await p1.press('right')
      assert.match(await focused(), /Jugar 08 Un título largo/)
      const bounds=await tv.locator(':focus').boundingBox()
      assert(bounds.x>=0 && bounds.x+bounds.width<=width+1)
      for(let i=0;i<7;i++)await p1.press('left')
    }
    await p1.hold('A')
    await until(s=>s.active && s.fps>0)
    assert.equal((await session()).input_words[0],0)
    await p1.release()
    await tv.waitForFunction(()=>document.querySelector('#screen').naturalWidth>0)
    const stage=await tv.locator('#game-stage').boundingBox()
    assert.deepEqual(stage,{x:0,y:0,width:1920,height:1080})
    await p1.hold('A')
    await until(s=>s.input_words[0]===128)
    await p1.release()
    await until(s=>s.input_words[0]===0)
    await p1.hold('Start','Select')
    await until(s=>s.paused)
    await p1.release()
    assert.equal(await focused(),'Continuar')
    await p1.press('down')
    assert.equal(await focused(),'Ranura de estado')
    await p1.press('A')
    await p1.press('down')
    await p1.press('A')
    assert.equal(await tv.locator('#pause-menu select').inputValue(),'2')
    await p1.press('right')
    assert.equal(await focused(),'Guardar estado')
    await p1.press('A')
    await tv.locator('#pause-menu').getByText('Estado guardado').waitFor()
    assert(fs.readdirSync(path.join(temp,'saves')).some(f=>f.endsWith('.state2')))
    await p1.press('left'); await p1.press('down')
    assert.equal(await focused(),'Cargar estado')
    await p1.press('A')
    await tv.locator('#pause-menu').getByText('Estado recuperado').waitFor()
    await p1.press('right');assert.equal(await focused(),'Volumen de la partida')
    await p1.press('left')
    assert.equal(await tv.getByLabel('Volumen de la partida').inputValue(),'70')
    await p1.press('B')
    await until(s=>!s.paused)
    await p1.hold('Start','Select'); await until(s=>s.paused); await p1.release()
    for(let i=0;i<4;i++)await p1.press('down')
    assert.equal(await focused(),'Cerrar partida')
    await p1.press('A')
    await until(s=>!s.active)
    await tv.waitForFunction(()=>document.activeElement.getAttribute('aria-label')==='Jugar 01 timers')
    await p1.press('right'); assert.match(await focused(),/Favorito/)
    await p1.press('A')
    await tv.locator('.star[aria-pressed=true]').first().waitFor()
    await p1.press('up')
    assert.equal(await focused(),'Buscar por nombre')
    await p1.press('A')
    await p1.press('down');await p1.press('A')
    assert.equal((await tv.getByRole('searchbox').inputValue()).length,1)
    await p1.press('B')
    await p1.press('right');assert.equal(await focused(),'Filtrar')
    await p1.press('A');await p1.press('down');await p1.press('A')
    assert.equal(await tv.getByLabel('Filtrar').inputValue(),'fav')
    await p1.press('B')
    assert(await tv.locator('[data-shelf=Recientes]').isVisible())
    assert(await tv.locator('[data-shelf=Favoritos]').isVisible())
    await p1.press('down');await p1.press('down')
    await p1.press('right');await p1.press('right')
    const remembered=await focused()
    await p1.press('up')
    assert.equal(await tv.locator(':focus').evaluate(el=>el.closest('[data-shelf]').dataset.shelf),'Favoritos')
    await p1.press('down');assert.equal(await focused(),remembered)
    await p1.press('up');await p1.press('up')
    await p1.press('up')
    assert.equal(await focused(),'Inicio')
    await p1.press('right');await p1.press('right');await p1.press('A')
    await tv.getByRole('heading',{name:'Sala de jugadores'}).waitFor()
    assert.equal(await tv.getByLabel('Dispositivo J1').inputValue(),'phone0')
    await p1.press('A');await p1.press('up');await p1.press('A')
    assert.equal(await tv.getByLabel('Dispositivo J1').inputValue(),'keyboard')
    await tv.reload()
    await tv.waitForFunction(()=>document.activeElement.matches('.open'))
    await p1.press('up');await p1.press('right');await p1.press('right');await p1.press('A')
    assert.equal(await tv.getByLabel('Dispositivo J1').inputValue(),'keyboard')
    await p1.press('A');await p1.press('down');await p1.press('A')
    assert.equal(await tv.getByLabel('Dispositivo J1').inputValue(),'phone0')
    const j2=await scan(tv.getByAltText('Invitación J2'),path.join(temp,'j2.png'))
    const p2=await connectPhone(browser,j2)
    await p2.page.getByRole('button',{name:'Opciones del mando'}).tap()
    const permission = await p2.page.evaluate(async()=> (await fetch('/game-station/home',{
      method:'POST', headers:{'X-Controller-Code':sessionStorage.getItem('puesto')}
    })).status)
    assert.equal(permission,403)
    assert.equal(await p2.page.getByRole('button',{name:'Volver al menú principal'}).count(),0)
    await p2.page.getByRole('button',{name:'Volver al mando'}).tap()
    const before=await focused()
    await p2.press('right'); await p2.press('A')
    assert.equal(await focused(),before)
    await p1.press('B')
    await p1.press('A')
    await until(s=>s.active)
    await p2.hold('B');await until(s=>s.input_words[1]===64 && s.input_words[0]===0);await p2.release()
    const playing = await session()
    const launches = []
    tv.on('request',r=>{if(r.url().endsWith('/api/session/start'))launches.push(r.url())})
    await phoneHome(p1)
    await until(s=>s.active && s.paused && s.game_id===playing.game_id)
    await p1.press('A')
    await until(s=>s.active && !s.paused && s.game_id===playing.game_id)
    assert.equal(launches.length,0,'El juego pausado debe continuar sin reiniciarse')
    // Playwright's evaluate() grants transient activation. Observe a fresh TV
    // document over CDP without granting a gesture until the explicit local click.
    await tv.close()
    tv=await browser.newPage()
    tv.on('pageerror', err=>errors.push(err.message))
    const observer=await tv.context().newCDPSession(tv)
    const observe=async expression=>(await observer.send('Runtime.evaluate',{expression,returnByValue:true,userGesture:false})).result.value
    async function waitForTV(expression) {
      const start=Date.now()
      while(!await observe(expression)){
        if(Date.now()-start>15000) throw Error('Sin respuesta de la TV: '+expression)
        await delay(90)
      }
    }
    await observer.send('Page.navigate',{url:base})
    await waitForTV("document.querySelector('#screen')?.naturalWidth > 0")
    assert.equal(await observe('navigator.userActivation.hasBeenActive'),false)
    await p1.hold('Start','Select')
    await waitForTV("document.querySelector('#pause-menu')?.open")
    await p1.release();await p1.press('B')
    await waitForTV("!document.querySelector('#pause-menu').open && document.querySelector('main').textContent.includes('Audio sin activar')")
    assert.equal(await observe('navigator.userActivation.hasBeenActive'),false)
    await p1.hold('Start','Select')
    await waitForTV("document.querySelector('#pause-menu').open")
    await p1.release()
    await tv.getByRole('button',{name:'Activar audio'}).click()
    await p1.press('B')
    await waitForTV("document.querySelector('main').textContent.includes('Audio PCM')")
    assert.deepEqual(errors,[])
    console.log('QR decodificados en 720p y 1080p, carga móvil, mandos J1/J2, pausa, estado, reconexión y audio comprobados en',base)
  } catch (error) {
    if(tv && !tv.isClosed()) console.error('Foco de la TV:',await tv.locator(':focus').count() ? await tv.locator(':focus').getAttribute('aria-label') || await tv.locator(':focus').textContent() : 'ninguno')
    throw error
  } finally {
    if(browser) await browser.close()
    if(child.exitCode===null && child.signalCode===null) {child.kill('SIGTERM'); await once(child,'exit')}
    fs.rmSync(temp,{recursive:true,force:true})
  }
}
main().catch(err=>{console.error(err);process.exitCode=1})
