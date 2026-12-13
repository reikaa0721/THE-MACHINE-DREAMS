import {mkdirSync,writeFileSync} from 'node:fs'
import {createHash} from 'node:crypto'
const ref='9f4ccd65cc2b3873090a651ea0543b49d9caa592'
mkdirSync('public',{recursive:true})
for(const file of ['index.html','sea.jpg','dream.mp4']){
 const r=await fetch('https://raw.githubusercontent.com/reikaa0721/THE-MACHINE-DREAMS/'+ref+'/public/'+file)
 if(!r.ok)throw Error(file+' '+r.status)
 const bytes=Buffer.from(await r.arrayBuffer())
 if(file.endsWith('mp4')&&createHash('sha256').update(bytes).digest('hex')!=='1e6414da97bb9ae28a3ca3a74b9058e408670bbfe7474b224acd2bd597e65bee')throw Error('Checksum mismatch')
 writeFileSync('public/'+file,bytes)
}
