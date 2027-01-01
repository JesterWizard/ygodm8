/* Loads every scene the way kit/motion.js does, for the tools beside it. Reads only. */
const fs=require('fs'),path=require('path'),zlib=require('zlib'),R=path.join(__dirname,'..');
const inflate=z=>new Uint8Array(zlib.inflateSync(Buffer.from(z,'base64')));
const fine=d=>{try{new Function(fs.readFileSync(path.join(R,'scenes',d,'scene.js'),'utf8'));return true}catch(e){return false}};
const dirs=fs.readdirSync(path.join(R,'scenes')).filter(d=>fs.existsSync(path.join(R,'scenes',d,'scene.js'))&&fine(d));
const K=new Function(fs.readFileSync(path.join(R,'kit','gba.js'),'utf8')+'\n'+dirs.map(d=>`(()=>{${fs.readFileSync(path.join(R,'scenes',d,'scene.js'),'utf8')}\n})();`).join('\n')+'\nreturn {BASE,ART,SCENES,render,play,lengthOf,LEAD,TAIL,W,H,CX,CY,ROWY}')();
const D=JSON.parse(fs.readFileSync(path.join(R,'kit','base.json')));K.BASE.fields={};for(const n in D.fields){const f=D.fields[n];K.BASE.fields[n]={...f,px:inflate(f.z)}}K.BASE.cardpal=D.cardpal;K.BASE.font=D.font;K.BASE.cards={};for(const n in D.cards)K.BASE.cards[n]=inflate(D.cards[n]);
for(const d of fs.readdirSync(path.join(R,'scenes')).filter(d=>fs.existsSync(path.join(R,'scenes',d,'sheet.json')))){try{const a=JSON.parse(fs.readFileSync(path.join(R,'scenes',d,'sheet.json')));K.ART[d]={...a,px:inflate(a.z)}}catch(e){}}
K.order=Object.keys(K.SCENES);
module.exports=K;
