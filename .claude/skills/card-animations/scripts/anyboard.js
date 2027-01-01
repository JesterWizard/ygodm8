/* node kit/anyboard.js <id> [how many=60] [seed=1]   the scene on random boards: every column, full and empty rows. Prints the console's limits, errors, and dots that differ from the finished board on the last frame,
   sprites whose place, angle or size is not a number (the console model just leaves them out),
   then the board with the fullest line and what fills it.  A range of seeds, such as 1-35, runs them all, several at a time.
   The scene says what a fair board for it is:  make({ri,pick,rn,row,MON}) returns the fields to replace: {cards, spent, target, gone, after, ...}, or null to try again.
   ri(n) 0..n-1, pick(list), rn() 0..1, row(r,p) cards in row r, each column filled with chance p. */
const K=require('./load.js'),busy=require('./busy.js'),[,,id,N='60',seed='1']=process.argv,d=K.SCENES[id];
if(!d||!d.make){console.log(d?id+' has no make(): add one, see the top of this file':'no scene '+id);process.exit(1)}
const tell=(boards,bad,W)=>{console.log(`${id}: ${boards}, ${bad} bad | worst line ${W.line}/1210, sprites ${W.objs}/98, turned ${W.mats}/27, last frame off by ${W.end} dots`);if(W.full)console.log('  the fullest line: '+W.full)};
if(/^\d+-\d+$/.test(seed)){const {fork}=require('child_process'),[a,b]=seed.split('-').map(Number),W={line:0,objs:0,mats:0,end:0},hit=[];let next=a,boards=0,bad=0,left=b-a+1;if(left<1){console.log('from the smaller seed to the larger one: 1-35');process.exit(1)}
 const start=()=>{if(next>b)return;const s=next++;let got;fork(__filename,[id,N,String(s)],{silent:true}).on('message',m=>got=m).on('exit',()=>{if(!got?.boards){hit.push(s);bad++;got??={boards:0,bad:0,W:{line:0},say:['  it did not run: node kit/anyboard.js '+[id,N,s].join(' ')]}}
  boards+=got.boards;bad+=got.bad;if(got.bad)hit.push(s);if(hit.length<=5)got.say.slice(0,2).forEach(l=>console.log(`seed ${s}${l}`));if(got.W.line>W.line)W.full=`seed ${s}, `+got.W.full;for(const k of ['line','objs','mats','end'])W[k]=Math.max(W[k],got.W[k]||0);
  if(--left)start();else{tell(`${b-a+1} seeds, ${boards} boards`,bad,W);if(hit.length)console.log(`  seeds with a bad board: ${hit.sort((x,y)=>x-y).join(' ')}`);process.exitCode=bad?1:0}})};
 for(let i=0;i<Math.min(b-a+1,8,Math.max(1,require('os').cpus().length));i++)start();return}
let S=+seed*7919;const rn=()=>{S=S+0x9E3779B9|0;let z=S;z=Math.imul(z^z>>>16,0x21f0aaad);z=Math.imul(z^z>>>15,0x735a2d97);return ((z^z>>>15)>>>0)/4294967296},ri=n=>Math.floor(rn()*n),pick=l=>l[ri(l.length)];
const MON=Object.keys(K.BASE.cards).filter(n=>n!=='back'&&!n.endsWith('_d')),row=(r,p)=>[0,1,2,3,4].filter(()=>rn()<p).map(c=>[pick(MON),r,c,r<2?180:0]);
const a=new Uint8Array(K.W*K.H*4),b=new Uint8Array(K.W*K.H*4),W={line:0,objs:0,mats:0,end:0};let done=0,bad=0,tries=0,top;const say=[];
while(done<+N&&tries++<+N*50){const o=d.make({ri,pick,rn,row,MON});if(!o)continue;done++;const s=K.SCENES.random={...d,...o,id:'random',art:d.art},st={line:0,at:0,objs:0,mats:0,clip:new Set,t:0},why=[];
 try{for(let q=0;q<s.len;q++){st.t=q;const f=K.play('random',K.LEAD+q),lost=f.sprites.find(o=>o&&['x','y','a','kx','ky'].some(v=>o[v]!==undefined&&!Number.isFinite(o[v])));if(lost&&!why.length)why.push(`${lost.c||lost.n} has no place at ${q}`);K.render(f,a,st)}K.render(K.play('random',K.LEAD+s.len),b);let n=0;for(let p=0;p<240*142;p++){const k=p*4;if(Math.abs(a[k]-b[k])+Math.abs(a[k+1]-b[k+1])+Math.abs(a[k+2]-b[k+2])>24)n++}W.end=Math.max(W.end,n);if(n>60)why.push('last frame differs by '+n+' dots')}catch(e){why.push('frame '+st.t+': '+e.message)}
 if(st.line>W.line)top={s,at:st.at};for(const k of ['line','objs','mats'])W[k]=Math.max(W[k],st[k]);if(st.line>1210)why.push('line '+st.line+' at '+st.at);if(st.objs>98)why.push(st.objs+' sprites');if(st.mats>27)why.push(st.mats+' turned');if(st.clip.size)why.push('cut off '+[...st.clip].join(' '));
 if(why.length&&bad++<5)say.push('  bad: '+why.join('; ')+' '+JSON.stringify(s.cards))}
if(top){K.SCENES.random=top.s;W.full=busy('random',top.at).what+' | '+JSON.stringify(top.s.cards)}
if(process.send)process.send({boards:done,bad,W,say});else{say.forEach(l=>console.log(l));tell(done+' boards',bad,W)}process.exitCode=bad||!done?1:0;
