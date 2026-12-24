const { chromium } = require(process.env.PLAYWRIGHT_CORE || 'playwright-core')
const { spawn } = require('node:child_process')
const fs = require('node:fs')
const os = require('node:os')
const path = require('node:path')
const assert = require('node:assert/strict')
const {once} = require('node:events')
const root = path.resolve(__dirname,'..')
async function main() {
 const temp=fs.mkdtempSync('/tmp/station-play-')
 fs.cpSync(path.join(root,'assets'),path.join(temp,'assets'),{recursive:true})
 fs.mkdirSync(path.join(temp,'bin'))
 fs.symlinkSync(path.join(root,'bin/native-runner'),path.join(temp,'bin/native-runner'))
 const lan=Object.values(os.networkInterfaces()).flat().find(a=>a.family==='IPv4'&&!a.internal)?.address
 const host=process.env.TEST_LAN ? lan : '127.0.0.1'
 assert(host,'No LAN IPv4 interface available')
 const child=spawn(path.join(root,'bin/game-station'),[],{cwd:temp,env:{...process.env,STATION_HOST:process.env.TEST_LAN?'0.0.0.0':host,STATION_PORT:'0'},stdio:['ignore','pipe','inherit']})
 let browser
 try {
 const announced=new URL((await once(child.stdout,'data'))[0].toString().trim().split(' ').pop())
 announced.hostname=host
 const base=announced.origin
 browser=await chromium.launch({executablePath:process.env.BRAVE || '/usr/lib/brave-browser/brave',headless:true})
 const page=await browser.newPage()
 const errors=[]
 page.setDefaultTimeout(60000)
 page.on('pageerror',e=>{errors.push(e.message);console.error(e)})
 await page.goto(base)
 if(process.env.TEST_LAN)assert.equal(await page.evaluate(()=>isSecureContext),false)
 assert.equal(await page.evaluate(()=>crossOriginIsolated),false)
 const session=()=>page.evaluate(async()=>await (await fetch('/api/session')).json())
 async function until(predicate,timeout=60000) {
   const deadline=Date.now()+timeout
   do {
     const s=await session()
     if(predicate(s))return s
     if(s.error)throw new Error(s.error)
     await new Promise(resolve=>setTimeout(resolve,100))
   }while(Date.now()<deadline)
   throw new Error('Session predicate timed out: '+JSON.stringify(await session()))
 }
 const button=name=>page.getByRole('button',{name,exact:true}).filter({visible:true})
 const demo=(name)=>{
   const nested=path.join(root,`research/tools/libdragon/examples/${name}/${name}.z64`)
   return fs.existsSync(nested)?nested:path.join(root,`research/tools/libdragon/examples/${name}.z64`)
 }
 await page.locator('input[type=file]').setInputFiles([demo('rdpqdemo'),demo('timers')])
 await button('Jugar rdpqdemo').click()
 await page.waitForFunction(()=>document.querySelector('#screen').naturalWidth>0)
 let status=await until(s=>s.active&&s.fps>0)
 await page.waitForFunction(()=>{
   const img=document.querySelector('#screen')
   if(!img.complete||!img.naturalWidth)return false
   const canvas=document.createElement('canvas')
   canvas.width=64;canvas.height=48
   const ctx=canvas.getContext('2d')
   ctx.drawImage(img,0,0,64,48)
   const bytes=ctx.getImageData(0,0,64,48).data
   return bytes.some((v,i)=>i%4!==3&&v>48)
 })
 // Press/release travels through the stream into the native runner.
 await page.keyboard.down('z')
 await until(s=>s.input_words[0]===128)
 await page.keyboard.up('z')
 await until(s=>s.input_words[0]===0)
 console.log('3D demo',status)
 if(process.env.GS_RENDERER!=='software')assert.equal(status.backend,'vulkan')
 assert.equal(status.unsupported,0)
 if(process.env.SCREENSHOT)await page.locator('#game-stage').screenshot({path:process.env.SCREENSHOT})
 await button('Pausa').click()
 await button('Pantalla completa').click()
 await page.waitForFunction(()=>document.fullscreenElement?.id==='game-stage')
 await page.evaluate(()=>document.exitFullscreen())
 await page.getByText('Partida en pausa',{exact:true}).first().waitFor()
 await button('Guardar estado').click()
 await page.getByText('Estado guardado',{exact:true}).first().waitFor()
 assert(fs.readdirSync(path.join(temp,'saves')).some(f=>f.endsWith('.state1')))
 await button('Cargar estado').click()
 await page.getByText('Estado recuperado',{exact:true}).first().waitFor()
 await button('Guardar').first().click()
 await page.getByText('Guardado de cartucho completado',{exact:true}).first().waitFor()
 await button('Continuar').first().click()
 const before=(await session()).game_id
 await button('Pausa').click()
 await button('Cerrar partida').click()
 await button('Jugar timers').waitFor()
 await button('Jugar timers').click()
 const second=await until(s=>s.active&&s.game_id!==before&&s.fps>0)
 await page.waitForFunction(()=>document.querySelector('#screen').naturalWidth>0)
 console.log('Second game',second)
 await button('Pausa').click()
 await button('Cerrar partida').first().click()
 await page.getByText('Partida cerrada',{exact:true}).first().waitFor()
 assert.equal((await session()).active,false)
 await button('Jugar timers').click()
 await until(s=>s.active&&s.fps>0)
 assert(fs.readdirSync(path.join(temp,'saves')).some(f=>f.endsWith('.battery')))
 const soak=Number(process.env.GS_SOAK_SECONDS||0)
 if(soak){
   await button('Pausa').click()
   await button('Cerrar partida').click()
   await button('Jugar timers').waitFor()
   await button('Jugar rdpqdemo').click()
   await until(s=>s.active&&s.game_id===before&&s.fps>0)
 }
 const deadline=Date.now()+soak*1000
 let lastImage='' 
 let count=0,total=0,min=Infinity
 while(Date.now()<deadline){
   const s=await session()
   assert(s.active&&!s.error&&s.fps>0)
   const image=await page.locator('#screen').getAttribute('src')
   assert(image&&image!==lastImage,'Video stream stopped updating')
   lastImage=image
   count++;total+=s.fps;min=Math.min(min,s.fps)
   if(count%12===1)console.log('Soak',Math.round((soak*1000-(deadline-Date.now()))/1000),'s',s.fps.toFixed(2),'FPS')
   await new Promise(resolve=>setTimeout(resolve,Math.min(5000,Math.max(0,deadline-Date.now()))))
 }
 if(soak)console.log('Soak completed',soak,'seconds',count,'samples, avg',total/count,'min',min)
 assert.deepEqual(errors,[])
 console.log('Plain HTTP playback, native state, game switching and reopen passed:',base)
 }finally{
 if(browser)await browser.close()
 child.kill('SIGTERM')
 if(child.exitCode===null)await once(child,'exit')
 fs.rmSync(temp,{recursive:true,force:true})
 }
}
main().catch(e=>{console.error(e);process.exitCode=1})
