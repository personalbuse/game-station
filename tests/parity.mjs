import {readFileSync} from 'node:fs'
import assert from 'node:assert/strict'
const read = s=>readFileSync(new URL(s,import.meta.url))
const {instance:{exports:w}}=await WebAssembly.instantiate(read('../assets/gopher64-1.2.6.wasm'))
const expected=read('../research/upstream/expected.txt').toString().trim().split('\n')
const responses=[]
responses.push('addiu '+BigInt.asUintN(64,w.addiu(0x7fffffffn,1)).toString(16))
const b=[-32768,32767,1,1,0,-16384,999,999]
const lanes=[-32768,32767,-1,1,0,16384,12345,-12345].map((a,i)=>w.vmulf(a,b[i]))
responses.push('vmulf ['+lanes.join(', ')+']')
for(const [n,len] of [[1,8],[4,8],[2,4096]])responses.push(`sp ${n} x ${len} read ${w.dma_cycles(1,n,len)} write ${w.dma_cycles(0,n,len)}`)
for(const n of [0,2,12])responses.push(`audio queued ${n} ratio ${w.frequency_ratio(1,n,0.02).toFixed(6)}`)
const log=read('../research/upstream/four-ports.txt').toString().split('\n').filter(s=>s.startsWith('|'))
for(const [index,row] of log.entries()){
 const fields=row.split('|').slice(1)
 const words=[]
 for(let i=0;i<4;i++){
  const [x,y]=fields[2*i+1].split(',').map(Number)
  words.push((w.controller_word(({A:128,B:64,S:16,Z:32,'.':0})[fields[2*i]],x,y)>>>0).toString(16).padStart(8,'0'))
 }
 responses.push(`input ${index} [${words.join(', ')}]`)
}
for(let m=0;m<4;m++){
 const v=w.rectangle(m,0x36000000|(319<<14)|(239<<2),0,2)
 responses.push(`rdp mode ${m} pixels ${v>>32n} cpu_cycles ${v&0xffffffffn}`)
}
assert.deepEqual(responses,expected.filter(s=>/^(addiu|vmulf|sp |audio |input [01] |rdp mode)/.test(s)))
console.log(responses.join('\n'))
