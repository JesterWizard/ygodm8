/* node kit/busy.js <id>            how full the fullest line is in every frame, and what lies on it in the three fullest
   node kit/busy.js <id> 42 43      what lies on it in these frames
   strip.js names the frame that is too full; this names the sprites. "5 x stone at 138" are five sprites that take 138 of the line's 1210 cycles each. */
const K=require('./load.js'),px=new Uint8Array(K.W*K.H*4);
function busy(id,t){const st={line:0,at:0,objs:0,mats:0,clip:new Set,t,log:[]},c=new Uint16Array(K.H),m={};K.render(K.play(id,t+K.LEAD),px,st);
 for(const [y,h,n] of st.log)for(let j=Math.max(0,y);j<Math.min(K.H,y+h);j++)c[j]+=n;const full=Math.max(...c),y=c.indexOf(full);
 for(const [a,h,n,name] of st.log)if(a<=y&&a+h>y){const k=(name.startsWith('card ')?name.includes('/')?'piece of a card':'card':name.replace(/\d+$/,''))+' at '+n;(m[k]??=[0,0])[0]++;m[k][1]+=n}
 return {t,full,what:`frame ${t}, line ${y}: ${full} of 1210 = ${Object.entries(m).sort((a,b)=>b[1][1]-a[1][1]).map(([k,[n]])=>n+' x '+k).join(', ')||'nothing'}`}}
module.exports=busy;
if(require.main===module){const [,,id,...few]=process.argv,d=K.SCENES[id];if(!d){console.log('no scene '+id+'; there are '+Object.keys(K.SCENES).join(' '));process.exit(1)}
 const l=(few.length?few.map(Number):Array.from({length:d.len},(_,t)=>t)).map(t=>busy(id,t));if(few.length)l.forEach(e=>console.log(e.what));
 else{console.log(id+', frame:cycles  '+l.map(e=>e.t+':'+e.full).join(' '));l.sort((a,b)=>b.full-a.full).slice(0,3).forEach(e=>console.log(e.what))}}
