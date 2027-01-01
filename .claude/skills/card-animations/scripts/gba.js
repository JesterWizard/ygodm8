/* gba.js: the duel screen as the console draws it (240x160, 5-bit colours, sprites turned by whole-number matrices, no smoothing),
   and the few helpers scenes are written with. Runs in a page and in Node. Every number is a frame (60 a second) or a dot. */
const W=240,H=160,CAM=92,LEAD=14,TAIL=46,ROWY=[76,115,165,203,245],CX=c=>40+40*c,CY=(r,cam=CAM)=>ROWY[r]+16-cam;
const BASE={},ART={},SCENES={};
/* ---- time ---- */
const clamp=(v,a=0,b=1)=>Math.max(a,Math.min(b,v)),prog=(t,a,n)=>clamp((t-a)/n),lerp=(a,b,u)=>a+(b-a)*u,TAU=2*Math.PI;
const E={lin:u=>u,in2:u=>u*u,in3:u=>u**3,out2:u=>1-(1-u)**2,out3:u=>1-(1-u)**3,out5:u=>1-(1-u)**5,io:u=>u<.5?2*u*u:1-2*(1-u)**2,io3:u=>u<.5?4*u**3:1-4*(1-u)**3,
 back:(u,c=1.8)=>u<=0?0:u>=1?1:1+(c+1)*(u-1)**3+c*(u-1)**2,                                                        // shoots past 1 and settles
 bounce:u=>{const n=7.5625,d=2.75;return u<1/d?n*u*u:u<2/d?n*(u-=1.5/d)*u+.75:u<2.5/d?n*(u-=2.25/d)*u+.9375:n*(u-=2.625/d)*u+.984375}};
const mv=(t,at,n,a,b,ease=E.io)=>lerp(a,b,ease(prog(t,at,n)));                                                       // a before frame `at`, b from at+n on
const rnd=(i,seed=0)=>{let n=Math.imul(i+1,374761393)^Math.imul(seed+7,668265263);n=Math.imul(n^n>>>13,1274126177);return ((n^n>>>16)>>>0)/4294967296}; // 0..1, always the same for the same i
const wave=(t,period,phase=0)=>Math.sin(TAU*(t/period+phase));
/* ---- sprites ---- pic: a picture of this scene's sheet; card: a small card. m: {k|kx,ky scale, a degrees clockwise, fx,fy flips, pal bank, glow:1 added light, mos 0-15 mosaic, top:1 over the text box} */
const tidy=(o,m)=>{const kx=m.kx??m.k??1,ky=m.ky??m.k??1;return Math.abs(kx)<.05||Math.abs(ky)<.05?null:{...m,...o,x:Math.round(o.x),y:Math.round(o.y),kx,ky,a:m.a||0}};
const pic=(c,x,y,m={})=>tidy({c,x,y},m), card=(n,x,y,m={})=>tidy({n,x,y},m), at=(r,c,cam)=>[CX(c),CY(r,cam)];
/* loose bits flying out of a point: {at,n,life,x,y,cells:[...],r0,r1,dir,spread,grav,seed,lag,m} */
const burst=(t,o)=>{const l=[];for(let i=0;i<o.n;i++){const f=o.life*(.7+.6*rnd(i,(o.seed||0)+3)),u=(t-o.at-(o.lag||0)*rnd(i,(o.seed||0)+5))/f;if(u<0||u>=1)continue;const sp=o.spread??360,an=((o.dir??-90)-sp/2+sp*(i+rnd(i,o.seed))/o.n)*Math.PI/180,d=lerp(o.r0||0,o.r1*(.6+.6*rnd(i,(o.seed||0)+1)),E.out3(u));
 l.push(pic(o.cells[Math.floor(u*o.cells.length)],o.x+Math.cos(an)*d*(o.sx??1),o.y+Math.sin(an)*d*(o.sy??1)+(o.grav||0)*u*u,o.m||{}))}return l};
const quake=(s,t,from,n=9,amp=3)=>{const u=t-from;if(u>=0&&u<n){const f=amp*(1-u/n);s.dx+=Math.round(f*(u%2?-1:1));s.dy+=Math.round(f*.7*(u%4<2?1:-1))}};   // the whole field and its cards shake
const flash=(s,t,from,peak=12,n=8)=>{const u=t-from;if(u>=0&&u<n)s.lit=Math.max(s.lit,Math.round(peak*(1-u/n)))};                                         // the field lights up in its OWN colours and fades back (s.white is a white veil: on a dimmed field that is fog)
/* a used card closes: from its Set side it turns once, face up, and shuts edge-on by frame n; light or the hero comes out of the slit. {n:frames, rise, face:picture without its Set mark} */
const fold=(t,name,x,y,o={})=>{const n=o.n??7;if(t<0||t>=n)return null;const u=(t/n)**1.5;return card(o.face&&t>=n*.35?o.face:name,x,y-(o.rise??5)*u,{kx:Math.max(.12,Math.cos(Math.PI/2*u)),ky:1+.1*u,a:o.a||0})};
/* a card breaks as itself. bit: a tile-aligned piece of a small card, [left,top,width,height] in the console's sprite shapes (8x8 16x8 8x16 16x16 32x8 8x32 32x16 16x32), x,y = the middle of the piece; costs no room on the sheet.
   pieces: the card at x,y (turn degrees) in eight pieces; fn(i,ux,uy) says where piece i is now, relative to its place: {dx,dy,a,k,...} or null; ux,uy point away from the card's middle */
const bit=(n,cut,x,y,m={})=>tidy({n,cut,x,y},m), BITS=[[0,0,16,16],[16,0,16,8],[16,8,8,16],[24,8,8,16],[0,16,16,8],[0,24,8,8],[8,24,16,8],[24,24,8,8]];
const pieces=(n,x,y,turn,fn)=>BITS.map((c,i)=>{const hx=c[0]+c[2]/2-16,hy=c[1]+c[3]/2-16,h=turn*Math.PI/180,X=hx*Math.cos(h)-hy*Math.sin(h),Y=hx*Math.sin(h)+hy*Math.cos(h),l=Math.hypot(X,Y)||1,o=fn(i,X/l,Y/l);return o?bit(n,c,x+X+(o.dx||0),y+Y+(o.dy||0),{...o,a:turn+(o.a||0)}):null});
/* the opponent plays it: the scene is worked out as if the card were yours, then turned over about the middle of the field, light and objects upside down, cards the way they lie.
   slide(t): how many dots the view moves to show their side. A picture sent with up:1 stays upright */
const flipPlace=v=>typeof v==='string'&&/^\d,\d$/.test(v)?(3-+v[0])+v.slice(1):Array.isArray(v)&&v.some(e=>typeof e==='string')?v.map(flipPlace):v;   // 'row,col' of the other side; lists of them too
const over=(run,slide)=>function(t,s){const turn=([n,r,c,a])=>[n,3-r,c,(360-a)%360],place=v=>v&&(3-+v.split(',')[0])+','+v.split(',')[1],me=Object.create(this),real=s.cards;
 me.cards=this.cards.map(turn);me.after=this.after?.map(turn);for(const k of ['spent','attacker','by','target','from','to','parts','shots'])if(this[k]!=null)me[k]=flipPlace(this[k]);me.gone=this.gone&&(c=>this.gone(turn(c)));s.cards=real.map(turn);const flip=()=>s.hide=new Set([...s.hide].map(place));flip();run.call(me,t,s);flip();
 const k=Math.round(slide(t));s.cards=real;s.cam=184-k-s.cam;s.dy=-s.dy;
 for(const o of s.sprites){o.y=128+k-o.y;o.a=-o.a;if(o.n){if(o.cut)o.cut=[o.cut[0],32-o.cut[1]-o.cut[3],o.cut[2],o.cut[3]];else for(const r of [0,3]){const y=CY(r,s.cam+s.dy);if(Math.abs(o.y-y)===1&&o.a%90===0&&o.kx===1)o.y=y}}else if(!o.up)o.fy=o.fy?0:1}};
/* ---- a scene ---- */
const stage=(d,cards)=>({art:d.art,field:d.field,cam:d.cam??CAM,dx:0,dy:0,dim:0,dimCards:0,white:0,lit:0,black:0,cards,hide:new Set,sprites:[],cel:0,ev:[12,16],palfx:{},bar:true,box:null,shown:999,add(...l){for(const o of l.flat(9))if(o)this.sprites.push(o);return this}});
const spot=c=>c[1]+','+c[2], scene=(id,d)=>{SCENES[id]={id,art:id,...d}};
const lengthOf=id=>LEAD+SCENES[id].len+TAIL;
/* frame t of a scene: LEAD frames of the board as it was, the scene (frame 0 is t=LEAD), then the board as the effect leaves it */
function play(id,t){const d=SCENES[id],q=t-LEAD;if(q<0)return stage(d,d.cards);
 if(q>=d.len){const s=stage(d,[...d.cards.filter(c=>!d.gone?.(c)&&spot(c)!==d.spent),...(d.after||[])]);d.tail?.(q-d.len,s);return s}
 const s=stage(d,d.cards);s.bar=d.glow?Math.max(1-prog(q,0,7),prog(q,d.len-8,8)):true;if(d.spent&&!d.keep)s.hide.add(d.spent);d.run(q,s);return s}
/* ---- drawing ---- */
const mix=(c,to,e)=>c.map((v,i)=>v+((to[i]-v)*e>>4)),BLACK=[0,0,0],WHITE=[31,31,31];
function edge(a,cel,p){const k=cel+':'+p.join(),m=a.edges??={};if(m[k])return m[k];let x0=99,y0=99,x1=-1,y1=-1,r=0;for(let y=0;y<p[3];y++)for(let x=0;x<p[2];x++)if(a.px[cel*12288+(p[5]+y)*128+p[4]+x]){x0=Math.min(x0,x);y0=Math.min(y0,y);x1=Math.max(x1,x);y1=Math.max(y1,y);r=Math.max(r,Math.hypot(x+.5-p[2]/2,y+.5-p[3]/2))}
 return m[k]=x1<0?null:{x0:x0-p[2]/2,y0:y0-p[3]/2,x1:x1+1-p[2]/2,y1:y1+1-p[3]/2,r:r+.5}}
const SHAPES=new Set(['8x8','16x8','8x16','16x16','32x8','8x32','32x16','16x32','32x32']);
function render(s,out,st){
 const f=BASE.fields[s.field],w=Math.max(s.white,s.lit>>2),bk=s.black,tone=(c,d)=>{let q=mix(mix(c,BLACK,clamp(Math.round(d-1.25*s.lit),0,16)),WHITE,w);if(s.tint)q=mix(q,s.tint.to,s.tint.e);return mix(q,BLACK,bk)};
 const fp=f.pal.map(c=>tone(c,s.dim)),cp=BASE.cardpal.map(c=>tone(c,s.dimCards)),a=ART[s.art],pals=a?a.pals.map((p,i)=>p.map(c=>{const x=s.palfx[i];return mix(mix(x?mix(c,x.to,x.e):c,WHITE,a.light[i]?0:s.whiteArt??w),BLACK,bk)})):[];
 const N=W*H,bg=new Uint8Array(N*3),buf=new Uint8Array(N*3),cost=new Uint16Array(H),cam=s.cam+s.dy,put=(b,i,c)=>{b[i*3]=c[0];b[i*3+1]=c[1];b[i*3+2]=c[2]};let objs=0;const mats=new Set;
 for(let y=0;y<H;y++)for(let x=0;x<W;x++)put(bg,y*W+x,fp[f.px[clamp(y+cam-f.y0,0,f.h-1)*248+x+4+clamp(s.dx,-4,4)]]);buf.set(bg);
 const game=s.cards.filter(c=>!s.hide.has(spot(c))).map(([n,r,c,t])=>({n,x:CX(c)-s.dx,y:CY(r,cam),a:t,kx:1,ky:1,game:1})),all=[...s.sprites,...game],cel=clamp(Math.floor(s.cel),0,(a?.n||1)-1);
 const draw=o=>{let tex,tw,base=0,parts,pal,cw=32,ch=32;
  if(o.n){tex=BASE.cards[o.n];if(!tex)throw Error('no card '+o.n);tw=32;pal=cp;const q=o.cut||[0,0,32,32];if(o.cut&&!(SHAPES.has(q[2]+'x'+q[3])&&q.every(v=>v%8===0)))throw Error('no sprite has the shape of the piece '+q);cw=q[2];ch=q[3];parts=[[0,0,cw,ch,q[0],q[1]]]}
  else{const c=a.cells[o.c];if(!c)throw Error('no picture '+o.c);if(!(cel in c.cels))throw Error(`picture ${o.c} is not on cel ${cel}`);tex=a.px;tw=128;base=cel*12288;pal=pals[o.pal??c.pal];cw=c.w;ch=c.h;parts=c.parts.map(([x,y,pw,ph])=>[x,y,pw,ph,c.u+x,c.v+y])}
  const aff=o.game||o.a%360||o.kx!==1||o.ky!==1,th=o.a*Math.PI/180,co=Math.cos(th),si=Math.sin(th),A=Math.round(256*co/o.kx),Bm=Math.round(256*si/o.kx),C=Math.round(-256*si/o.ky),D=Math.round(256*co/o.ky);
  for(const p of parts){const [px,py,bw0,bh0,u0,v0]=p,mx=(px+bw0/2-cw/2)*(o.fx?-1:1)*o.kx,my=(py+bh0/2-ch/2)*(o.fy?-1:1)*o.ky,cx=o.x+(aff?Math.round(mx*co-my*si):mx),cy=o.y+(aff?Math.round(mx*si+my*co):my);let dbl=0;
   if(aff&&!o.game){const e=o.n?{x0:-bw0/2,y0:-bh0/2,x1:bw0/2,y1:bh0/2,r:Math.hypot(bw0,bh0)/2+.1}:edge(a,cel,p);if(!e)continue;let ex=0,ey=0;for(const X of [e.x0,e.x1])for(const Y of [e.y0,e.y1]){ex=Math.max(ex,Math.abs(X*o.kx*co-Y*o.ky*si));ey=Math.max(ey,Math.abs(X*o.kx*si+Y*o.ky*co))}const R=e.r*Math.max(Math.abs(o.kx),Math.abs(o.ky));ex=Math.min(ex,R);ey=Math.min(ey,R);dbl=ex>bw0/2+.6||ey>bh0/2+.6;if(st&&(ex>bw0+1||ey>bh0+1))st.clip.add(o.c||o.n)}
   const bw=dbl?bw0*2:bw0,bh=dbl?bh0*2:bh0,x0=Math.round(cx-bw/2),y0=Math.round(cy-bh/2);if(x0>=W||x0+bw<=0||y0>=H||y0+bh<=0)continue;if(!o.game){objs++;if(aff)mats.add([A,Bm,C,D,o.fx?1:0,o.fy?1:0].join())}
   if(st?.log)st.log.push([y0,bh,aff?10+2*bw:bw,o.c||'card '+o.n+(o.cut?'/'+o.cut[3]:'')+(o.a%180?' side':'')]);                        // for busy.js: what each sprite takes from which lines
   for(let j=0;j<bh;j++){const y=y0+j;if(y<0||y>=H)continue;cost[y]+=aff?10+2*bw:bw;const Y=o.mos?y-y%(o.mos+1)-y0:j;if(Y<0)continue;
    for(let i=0;i<bw;i++){const x=x0+i;if(x<0||x>=W)continue;const X=o.mos?x-x%(o.mos+1)-x0:i;if(X<0)continue;let u=X,v=Y;
     if(aff){const dx=X-bw/2+.5,dy=Y-bh/2+.5;u=Math.floor((A*dx+Bm*dy)/256+bw0/2);v=Math.floor((C*dx+D*dy)/256+bh0/2);if(u<0||v<0||u>=bw0||v>=bh0)continue}
     if(o.fx)u=bw0-1-u;if(o.fy)v=bh0-1-v;const q=tex[base+(v0+v)*tw+u0+u];if(!q&&!o.n)continue;if(o.n&&!q)continue;const k=y*W+x,c=pal[q];
     if(o.glow){const g=s.ev;put(buf,k,[0,1,2].map(z=>Math.min(31,c[z]*g[0]+bg[k*3+z]*g[1]>>4)))}else put(buf,k,c)}}}};
 for(let k=all.length-1;k>=0;k--)if(!all[k].top)draw(all[k]);
 const shade=(y0,y1,x0,x1,m)=>{for(let y=y0;y<y1;y++)for(let x=x0;x<x1;x++){const i=y*W+x;put(buf,i,[buf[i*3]*m>>4,buf[i*3+1]*m>>4,Math.min(31,buf[i*3+2]*m+15>>4)])}};
 if(s.box!=null)shade(67,141,3,237,9);const bar=+s.bar||0;if(bar>0)shade(142,H,0,W,Math.round(16-10*bar));
 if(s.box!=null){let n=0,row=0,col=0;for(const ch of s.box){if(ch==='\n'){row++;col=0;continue}if(n++>=s.shown)break;const g=BASE.font[ch];for(let r=0;r<16;r++)for(let b=0;b<8;b++)if(g[r]<<1>>(7-b)&1)put(buf,(72+16*row+r)*W+8+8*col+b,WHITE);col++}}
 for(let k=all.length-1;k>=0;k--)if(all[k].top)draw(all[k]);
 if(st){const m=Math.max(...cost);if(m>st.line){st.line=m;st.at=st.t}st.objs=Math.max(st.objs,objs);st.mats=Math.max(st.mats,mats.size)}
 for(let i=0;i<N;i++){out[i*4]=buf[i*3]<<3|buf[i*3]>>2;out[i*4+1]=buf[i*3+1]<<3|buf[i*3+1]>>2;out[i*4+2]=buf[i*3+2]<<3|buf[i*3+2]>>2;out[i*4+3]=255}
 return out}
