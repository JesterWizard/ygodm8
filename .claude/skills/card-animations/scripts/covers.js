/* node kit/covers.js [ids]   cards the effect does not touch: in which frames is their number band (32x10 or 10x32 dots) or their face hidden by art?
   Compares the frame with the same board drawn without any sprites, so cards a scene draws by hand at rest count as uncovered. Shaking frames are skipped. */
const K=require('./load.js');const ids=process.argv.length>2?process.argv.slice(2):K.order,N=K.W*K.H;
for(const id of ids){const d=K.SCENES[id],L=d.len,res={};const o1=new Uint8Array(N*4),o2=new Uint8Array(N*4);
 const gone=c=>(d.gone&&d.gone(c))||(c[1]+','+c[2])===d.spent;
 for(let q=0;q<L;q++){const s=K.play(id,q+K.LEAD);if(s.dx||s.dy)continue;K.render(s,o1);s.sprites=[];s.hide=new Set;K.render(s,o2);
  for(const c of d.cards){if(gone(c))continue;const [n,r,cc,t]=c,x0=K.CX(cc)-16,y0=K.CY(r,s.cam)-16,side=t%180!==0;let g=0,T=0,gn=0,tn=0;
   for(let y=0;y<32;y++)for(let x=0;x<32;x++){const X=x0+x,Y=y0+y;if(X<0||Y<0||X>=240||Y>=160)continue;const k=(Y*240+X)*4,ch=Math.abs(o1[k]-o2[k])+Math.abs(o1[k+1]-o2[k+1])+Math.abs(o1[k+2]-o2[k+2])>30?1:0;T++;g+=ch;const band=side?(x>=11&&x<21):(t===180?(y>=9&&y<17):(y>=15&&y<23));if(band){tn++;gn+=ch}}
   if(T<500)continue;(res[n+' ('+r+','+cc+')']??=[]).push([q,g/T,gn/tn])}}
 console.log('== '+id);
 for(const k in res){const run=(ix,m)=>{const o=[];let a=-1,p=0,last=-1;const l=res[k];for(let i=0;i<=l.length;i++){const on=i<l.length&&l[i][ix]>m;if(on){if(a<0)a=l[i][0];p=Math.max(p,l[i][ix]);last=l[i][0]}else if(a>=0){if(last-a>=2)o.push(`${a}-${last} (${Math.round(p*100)}%)`);a=-1;p=0}}return o.join(' ')};
  const f=run(1,.25),n=run(2,.3);if(f||n)console.log(`   ${k.padEnd(18)} face>25%: ${f||'-'}   | numbers>30%: ${n||'-'}`)}}
