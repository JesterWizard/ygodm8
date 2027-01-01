/* node kit/motion.js <scene id | all>   how a scene moves, in numbers: which stretches stand still, how light the picture is, flashes.
   change = share of the screen's dots that differ from the frame before; light = mean relative luminance 0..100. A flash = the light of at least a quarter of the
   screen going up by 10% or more and back down (or the reverse); three in one second is the limit of the usual photosensitivity rule. */
const fs=require('fs'),path=require('path'),zlib=require('zlib'),R=path.join(__dirname,'..');
const inflate=z=>new Uint8Array(zlib.inflateSync(Buffer.from(z,'base64')));
const fine=d=>{try{new Function(fs.readFileSync(path.join(R,'scenes',d,'scene.js'),'utf8'));return true}catch(e){return false}};
const dirs=fs.readdirSync(path.join(R,'scenes')).filter(d=>fs.existsSync(path.join(R,'scenes',d,'scene.js'))&&fine(d));
const K=new Function(fs.readFileSync(path.join(__dirname,'gba.js'),'utf8')+'\n'+dirs.map(d=>`(()=>{${fs.readFileSync(path.join(R,'scenes',d,'scene.js'),'utf8')}\n})();`).join('\n')+'\nreturn {BASE,ART,SCENES,render,play,lengthOf,LEAD,TAIL,W,H}')();
const D=JSON.parse(fs.readFileSync(path.join(__dirname,'base.json')));K.BASE.fields={};for(const n in D.fields){const f=D.fields[n];K.BASE.fields[n]={...f,px:inflate(f.z)}}K.BASE.cardpal=D.cardpal;K.BASE.font=D.font;K.BASE.cards={};for(const n in D.cards)K.BASE.cards[n]=inflate(D.cards[n]);
for(const d of fs.readdirSync(path.join(R,'scenes')).filter(d=>fs.existsSync(path.join(R,'scenes',d,'sheet.json')))){try{const a=JSON.parse(fs.readFileSync(path.join(R,'scenes',d,'sheet.json')));K.ART[d]={...a,px:inflate(a.z)}}catch(e){}}
const lin=Array.from({length:256},(_,v)=>{v/=255;return v<=.03928?v/12.92:((v+.055)/1.055)**2.4});
const ids=process.argv[2]==='all'||!process.argv[2]?Object.keys(K.SCENES):process.argv.slice(2);
for(const id of ids){const n=K.lengthOf(id),N=K.W*K.H;let prev=null,out=new Uint8Array(N*4),row=[],L=[],dir=new Int8Array(N),ext=new Float32Array(N),cur=new Float32Array(N),flashes=[];
 for(let t=0;t<n;t++){K.render(K.play(id,t),out);let ch=0,l=0,up=0,dn=0;
  for(let i=0;i<N;i++){const q=i*4,y=.2126*lin[out[q]]+.7152*lin[out[q+1]]+.0722*lin[out[q+2]];l+=y;cur[i]=y;if(prev&&(prev[q]!==out[q]||prev[q+1]!==out[q+1]||prev[q+2]!==out[q+2]))ch++;
   if(!t)ext[i]=y;else{const d=y-ext[i];if(d>=.1&&Math.min(y,ext[i])<.8){if(dir[i]!==1){up++;dir[i]=1}ext[i]=y}else if(d<=-.1&&Math.min(y,ext[i])<.8){if(dir[i]!==-1){dn++;dir[i]=-1}ext[i]=y}else if((dir[i]===1&&y>ext[i])||(dir[i]===-1&&y<ext[i]))ext[i]=y}}
  if(up>N/4)flashes.push([t-K.LEAD,'+']);if(dn>N/4)flashes.push([t-K.LEAD,'-']);
  row.push(ch/N);L.push(l/N);prev=out.slice()}
 const len=K.SCENES[id].len,bar='.:-=+*#%@',s=(a,m)=>a.slice(K.LEAD,K.LEAD+len+1).map(v=>bar[Math.min(8,Math.floor(v/m*9))]).join('');
 let still=[],a=-1;for(let t=1;t<=len;t++){const q=row[t+K.LEAD]<.012;if(q&&a<0)a=t;if((!q||t===len)&&a>=0){if(t-a>=3)still.push(`${a}-${t-1}`);a=-1}}
 console.log(`${id} (${len} frames; one character a frame, ruler every 10)\n  ruler  ${Array.from({length:len+1},(_,i)=>i%10?' ':String(i/10%10)).join('')}\n  change ${s(row,.5)}\n  light  ${s(L,.45)}\n  nearly still (3 frames or more): ${still.join(', ')||'none'} | light ${Math.round(100*Math.min(...L.slice(K.LEAD,K.LEAD+len)))} to ${Math.round(100*Math.max(...L.slice(K.LEAD,K.LEAD+len)))} | big light changes at ${flashes.map(f=>f[0]+f[1]).join(' ')||'none'}`)}
