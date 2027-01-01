/* Hailstone (made up): destroys the one monster of the other side that the player points at. The used card closes, a lump of ice rises out of the slit, gathers, flies at the
   target in an arc and shatters on it; the card is knocked back, cracks open and breaks as itself. */
{
const LEN=60,FLY=17,HIT=26,OPEN=HIT+3;                                    // name the beats once; the check and the notes use the same numbers
const FADE=[[0,0],[0,1],[1,3],[2,4],[5,4],[8,4]];                         // [dim, tint], from: node kit/fade.js arena 8 4 4,9,15
const run=function(t,s){                                                  // t: the frame; s: the picture of this frame. The first sprite added lies in front
  const [ux,uy]=at(...this.spent.split(',').map(Number),s.cam),[tr,tc]=this.target.split(',').map(Number),[tx,ty]=at(tr,tc,s.cam),name=s.cards.find(c=>c[1]===tr&&c[2]===tc)[0];
  const dark=E.io(prog(t,0,8))*(1-E.io(prog(t,44,13))),[dim,e]=FADE[Math.round(5*dark)];s.dim=dim;s.dimCards=Math.round(5*dark);s.tint={to:[4,9,15],e};s.ev=[16,16];
  s.cel=t<HIT?Math.min(7,Math.floor(t/4)+(t>=FLY?1:0)):t<OPEN?8:Math.min(12,9+(t-OPEN>>1));      // it turns while it flies; then the five drawings of its breaking
  s.add(fold(t,'hail',ux,uy,{rise:uy<80?-4:5}));                          // cause: the used card lifts, towards the middle of the board, and closes
  const hx=ux,hy=clamp(uy-20,24,136),l=Math.hypot(tx-hx,ty-hy),X=(tx-hx)/l,Y=(ty-hy)/l;          // where it hangs, whole on the screen; X,Y: the way it flies
  const back=5*E.io(prog(t,11,6))*(t<FLY?1:0),fly=E.in2(prog(t,FLY-1,HIT-FLY+1)),up=E.out2(prog(t,3,11));
  if(t>=3&&t<HIT)s.add(pic('stone',lerp(hx,tx,fly)-back*X,lerp(lerp(uy,hy,up),ty,fly)-back*Y-12*Math.sin(Math.PI*fly),{k:lerp(.2,1,up)}));
  if(t<HIT)return;
  const u=prog(t,OPEN,25),jx=tx+3*X,jy=ty+3*Y,tilt=3*Math.sign(X||1);s.hide.add(this.target);      // from the frame of the hit on, the card is ours to move
  if(t<OPEN+8)s.add(pic('stone',tx,ty));
  for(const a of [25,-40])s.add(burst(t,{at:OPEN+1,n:7,life:21,x:tx,y:ty,cells:['chip0','chip1','chip2'],r0:13,r1:50,grav:26,seed:a+50,m:{a}}));
  if(t<OPEN)s.add(card(name,jx,jy,{a:tilt}));                             // knocked back by the stone before anything breaks
  else if(u<1)s.add(pieces(name,jx,jy,tilt,(i,x,y)=>({dx:x*28*E.out2(u),dy:y*22*E.out2(u)+32*u*u,a:(i%2?70:-60)*u**1.5,k:1-.8*E.in2(u)})));
  if(t<OPEN+9){s.add(pic('burst',tx,ty,{glow:1}));s.ev=[Math.round(16*(1-prog(t,OPEN,9))),16]}
  quake(s,t,HIT,8,3)};
const make=(from,to)=>({ri,pick,row,MON})=>{const u=ri(5),c=ri(5);return{cards:[...row(to,.5).filter(k=>k[2]!==c),[pick(MON),to,c,0],...row(3-to,.6),['hail',from,u,0]],spent:from+','+u,target:to+','+c,gone:k=>k[1]===to&&k[2]===c}};
const both=(from,to)=>({art:'hail',len:LEN,field:'arena',glow:1,cam:76,still:31,run,make:make(from,to),
 spent:from+',2',target:to+',3',gone:c=>c[1]===to&&c[2]===3});            // what is used up, what is aimed at, what is off the board afterwards ('row,column')
scene('hail',{...both(3,1),cards:[['oak',1,1,0],['owl',1,3,0],['hound',2,0,0],['smith',2,3,0],['hail',3,2,0]]});
scene('hail-theirs',{...both(0,2),cards:[['oak',2,1,0],['owl',2,3,0],['hound',1,0,0],['smith',1,4,0],['hail',0,2,0]]});     // every place comes from `spent` and `target`, so the other side needs no second scene
}
