/* node kit/fade.js <field> <dim> <tint> <r,g,b>   e.g. node kit/fade.js arena 8 4 4,9,15
   The steps from the field in full light to s.dim=<dim>, s.tint={to:[r,g,b],e:<tint>} on which its color changes evenly. The console has 32 shades of red, green and
   blue, so a field that is darkened and tinted by two separate curves drops its red here and its green there, and shimmers greenish and bluish on the way down although
   nothing in it ever gets brighter. This looks for the steps on which all three fall together, and prints them as a table for the scene. Use it backwards on the way up. */
const K=require('./load.js'),[,,name,D,T,to]=process.argv,f=K.BASE.fields[name];
if(!f||!(+D>=0)||!(+T>=0)||+T&&!/^\d+,\d+,\d+$/.test(to)){console.log('node kit/fade.js <field> <dim 0-16> <tint 0-16> <r,g,b, each 0-31: the color it is tinted toward>; fields:',Object.keys(K.BASE.fields).join(' '));process.exit(1)}
const mix=(c,t,e)=>c.map((v,i)=>v+((t[i]-v)*e>>4)),AIM=(to||'0,0,0').split(',').map(Number),DARK=[0,0,0];                // as the console does it, the same line as in gba.js
const count=new Map;for(const q of f.px){const k=f.pal[q].join();count.set(k,(count.get(k)||0)+1)}
const main=[...count].filter(([,n])=>n>f.px.length/300),all=main.reduce((a,[,n])=>a+n,0),COLORS=main.map(([k,n])=>({c:k.split(',').map(Number),share:n/all}));
const states=[];for(let e=0;e<=+T;e++)for(let d=0;d<=+D;d++)states.push({d,e,look:COLORS.map(({c})=>mix(mix(c,DARK,d),AIM,e))});
// what a step costs: a change of hue, most of all one that comes in a single jump; anything that gets brighter; a big jump at once; two colors of the field falling into one,
// which wipes out its pattern
const light=c=>2*c[0]+5*c[1]+c[2],hue=(a,b)=>{const x=b[2]-b[1]-a[2]+a[1],y=b[1]-b[0]-a[1]+a[0];return 2*Math.abs(x)+Math.abs(y)+(x*x+y*y)/2};
const jump=(a,b)=>COLORS.reduce((n,{share},i)=>{const p=a.look[i],q=b.look[i];return n+share*(Math.abs(q[2]-q[1]-p[2]+p[1])+Math.abs(q[1]-q[0]-p[1]+p[0]))},0);      // how far the hue moves in one step
const step=(a,b)=>COLORS.reduce((n,{share},i)=>{const l=light(b.look[i])-light(a.look[i]);return n+share*(hue(a.look[i],b.look[i])+3*Math.max(0,l)+.0025*l*l)},0)+.2*jump(a,b)**3;
const flat=s=>new Set(s.look.map(String)).size<COLORS.length?3:0;
const best=new Map([[states[0],{cost:0}]]);
for(const s of states.slice(1).sort((a,b)=>a.d+a.e-b.d-b.e)){let b=null;for(const [p,{cost}] of best){if(p.d>s.d||p.e>s.e)continue;const n=s.d-p.d+s.e-p.e,c=cost+step(p,s)+flat(s)+.5*Math.max(0,n-3);if(!b||c<b.cost-1e-9)b={cost:c,from:p}}best.set(s,b)}
const way=[];for(let s=states.find(s=>s.d===+D&&s.e===+T);s;s=best.get(s).from)way.unshift(s);
console.log(`${name}, ${COLORS.length} colors, the most common first`);const order=COLORS.map((_,i)=>i).sort((a,b)=>COLORS[b].share-COLORS[a].share);
way.forEach((s,k)=>console.log(`dim ${String(s.d).padStart(2)}  tint ${String(s.e).padStart(2)}  hue moves ${(k?jump(way[k-1],s):0).toFixed(1)}   ${order.map(i=>s.look[i].join(',').padEnd(9)).join('  ')}`));
console.log(`const FADE=${JSON.stringify(way.map(s=>[s.d,s.e]))};                 // [dim, tint]
const [dim,e]=FADE[Math.round(${way.length-1}*dark)];s.dim=dim;s.tint={to:[${AIM}],e};    // dark: 0 to 1`);
