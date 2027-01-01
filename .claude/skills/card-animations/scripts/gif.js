/* node kit/gif.js <id> [scale=3] [out.gif]   a scene as a looping GIF at true speed: 0.3 s of the board before, the scene, 0.75 s of the board after.
   A GIF's clock ticks 50 times a second, so every 1.2th frame is taken. gif.py (beside this file) writes it without spoiling the colors. */
const K=require('./load.js'),fs=require('fs'),path=require('path'),os=require('os');
const [,,id,scale='3',to]=process.argv;if(!K.SCENES[id]){console.log('no scene '+id+'; there are '+Object.keys(K.SCENES).join(' '));process.exit(1)}
const L=K.lengthOf(id),n=Math.ceil(L/1.2),a=new Uint8Array(K.W*K.H*4),b=Buffer.alloc(n*K.W*K.H*3);
for(let i=0;i<n;i++){K.render(K.play(id,Math.min(L-1,Math.floor(i*1.2))),a);for(let k=0;k<K.W*K.H;k++)for(let z=0;z<3;z++)b[(i*K.W*K.H+k)*3+z]=a[k*4+z]}
const raw=path.join(fs.mkdtempSync(path.join(os.tmpdir(),'gif-')),'raw.rgb'),look=path.join(__dirname,'..','scenes',K.SCENES[id].art,'look');fs.writeFileSync(raw,b);if(!to)fs.mkdirSync(look,{recursive:true});
require('child_process').execFileSync('python3',[path.join(__dirname,'gif.py'),raw,to||path.join(look,id+'.gif'),scale],{stdio:'inherit'});fs.rmSync(path.dirname(raw),{recursive:true});
