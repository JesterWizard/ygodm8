/* node kit/walk.js <id> [zoom=2 or 3]   walk a scene frame by frame: every frame in order, enlarged, and what changed from each one to the next.
     scenes/<art>/look/<id>-walk-1.png ...   all frames, numbered; an orange number means the list has a "!" for that frame
     scenes/<art>/<id>-walk.txt              the list. Each line ends in "| why:", and what makes the change happen in the picture goes after it
   node kit/walk.js <id> close 56-61 [x,y,w,h]   these frames side by side, up to 8 times enlarged: look/<id>-close-56-61.png. Without a box: the part that changes
   node kit/walk.js <id> seams ft,fl/ca,cb   where pieces of ONE thing meet, here the pictures ft and fl on one side, ca and cb on the other (no "/": all of them among each
                                    other; "fog*": all that begin so). The hardest breaks on all fields, enlarged in look/<id>-seams.png and listed in <id>-seams.txt; why each may stay goes after
                                    "| why:". Without names: those of the last time, or a list of what touches what. A place the scene's other boards
                                    have too gets their reason with a "?". "seams none" writes down that nothing here is made of more than one picture
   node kit/walk.js <id> compare before/hail [chip0,s.ev]   what differs from an older version, whose scene.js and sheet.json lie in that folder: which things, in which frames.
                                    The frames that differ most, before and now, in look/<id>-compare.png. With names of what was meant to change it fails if anything else did
   node kit/walk.js <id> check       fails while a line of either list has no reason, says FAULT, or has a "?", and when the scene has changed since
   A card the scene moves is told from others with the same picture, and followed when it turns over, if it says which place it came from: card(name,x,y,{who:'1,3'}). So is a picture: pic('beam',x,y,{who:'1,3'}), one beam among several.
   Walking again replaces the pages and keeps the reasons: a line that changed gets its old reason back with a "?" in front. Look again,
   then take the "?" away. The list only measures: it can miss a fault or suspect a good frame. Whether a change makes sense is for you to see in the pictures. */
const fs=require('fs'),path=require('path'),zlib=require('zlib'),crypto=require('crypto');
const ROOT=path.join(__dirname,'..'),[,,id,arg,span,boxed]=process.argv,SCENES=path.join(ROOT,'scenes');

/* ---- the kit, loaded as load.js does, with one addition: render() notes in s.own which sprite drew each dot, and in s.cut how many dots of a sprite lie under a see-through one.
   The console mixes a see-through sprite with the field only, so those dots are not dimmed but gone ---- */
const HOOK='const k=y*W+x,c=pal[q];',inflate=z=>new Uint8Array(zlib.inflateSync(Buffer.from(z,'base64')));
const kit=fs.readFileSync(path.join(__dirname,'gba.js'),'utf8').split(HOOK);if(kit.length!==2)throw Error('gba.js has changed: walk.js cannot tell any more where it draws a dot');
const runs=d=>{try{new Function(fs.readFileSync(path.join(SCENES,d,'scene.js'),'utf8'));return true}catch(e){return false}},dirs=fs.readdirSync(SCENES).filter(d=>fs.existsSync(path.join(SCENES,d,'scene.js'))&&runs(d));
const B=JSON.parse(fs.readFileSync(path.join(__dirname,'base.json'))),FIELDS={},CARDS={};for(const n in B.fields)FIELDS[n]={...B.fields[n],px:inflate(B.fields[n].z)};for(const n in B.cards)CARDS[n]=inflate(B.cards[n]);let home;
const world=older=>{const file=(d,n)=>{const p=older&&d===home&&path.join(older,n);return p&&fs.existsSync(p)?p:path.join(SCENES,d,n)},code=d=>fs.readFileSync(file(d,'scene.js'),'utf8');                     // older: a folder that stands in for the scene's own
 const K=new Function(kit.join(HOOK+'if(s.own){const w=s.own[k];if(o.glow&&w&&w!==o.no){const j=o.no*1000+w;s.cut[j]=(s.cut[j]||0)+1}s.own[k]=o.no||0}')+'\n'+dirs.map(d=>`(()=>{${code(d)}\n})();`).join('\n')+'\nreturn {BASE,ART,SCENES,render,play,LEAD,W,H,CX,CY}')();
 Object.assign(K.BASE,{cardpal:B.cardpal,font:B.font,fields:FIELDS,cards:CARDS});const d=K.SCENES[id];if(!d){console.log('no scene',id,older?'in '+older:'; there are '+Object.keys(K.SCENES).join(' '));process.exit(1)}
 home??=dirs.find(x=>new RegExp(`scene\\(\\s*['"]${id}['"]`).test(code(x)))||(dirs.includes(d.art)?d.art:dirs.find(x=>new RegExp(`['"]${id}['"]`).test(code(x))));const sheet=fs.readFileSync(file(d.art,'sheet.json')),A=JSON.parse(sheet);A.px=inflate(A.z);K.ART[d.art]=A;
 return {K,d,A,pics:{},made:crypto.createHash('sha1').update(code(home)).update(sheet).digest('hex').slice(0,10)}};
const NOW=world(),{K,d,A,made}=NOW,LIST=path.join(SCENES,home,id+'-walk.txt'),BREAKS=path.join(SCENES,home,id+'-seams.txt');
const text=file=>fs.existsSync(file)?fs.readFileSync(file,'utf8'):'',readList=file=>text(file).split('\n').filter(l=>l.includes('| why:')).map(l=>{const [what,why]=l.split('| why:');return {what:what.replace(/^!?\s*/,'').trim(),why:why.trim()}});

if(arg==='check'){const at=l=>`${l.slice(0,8).map(e=>e.what.split('|')[0].trim()).join(', ')}${l.length>8?' ...':''}`;
 const judge=(file,redo)=>{const l=readList(file),open=l.filter(e=>e.why.split(/\s+/).filter(Boolean).length<2),bad1=l.filter(e=>/\bFAULT\b/.test(e.why)),bad2=l.filter(e=>e.why.startsWith('?'));
  return [text(file)&&!text(file).split('\n')[0].includes(made)&&`the scene has changed since: ${redo} again`,open.length&&`${open.length} of ${l.length} lines have no reason: ${at(open)}`,bad1.length&&`${bad1.length} lines name a FAULT: ${at(bad1)}`,bad2.length&&`${bad2.length} lines changed, look again and take the "?" away: ${at(bad2)}`].filter(Boolean)};
 const n=readList(LIST).length,m=readList(BREAKS).length,bad=n?judge(LIST,'walk it'):['not walked yet'];let bad2=judge(BREAKS,'seams');if(/THE PIECES NEVER TOUCH/.test(text(BREAKS).split('\n')[0]))bad2.push('the pieces named never touch: name the ones that do, or close the gap between them');
 console.log(`${id}: ${bad.length?'NOT DONE, '+bad.join('; '):`walked, ${d.len} frames, ${n} lines, each with a reason`}`);
 if(!text(BREAKS))bad2.push(`nobody has looked at them: node kit/walk.js ${id} seams <the pieces>, or "seams none" when nothing here is made of more than one picture`);else if(/ pieces none /.test(text(BREAKS).split('\n')[0])&&!text(BREAKS).split('\n')[0].includes(made))bad2=['the scene has changed since: seams none again, if it still holds'];
 console.log(`${id}: breaks between pieces ${bad2.length?'NOT DONE, '+bad2.join('; '):/ pieces none /.test(text(BREAKS))?'none: nothing here is made of more than one picture':m?`looked at, ${m} places, each with a reason`:'looked at, none is hard'}`);process.exit(bad.length+bad2.length?1:0)}

// from here on: a new drawing counts as another thing, not as the next one (% that differs); a change of color counts (%); a hole (dots); an edge that leaps (dots); open field enough to judge it (dots)
const LOOK=60,PAINT=25,CUT=40,EDGE=20,SEEN=6000;

/* ---- what lies on the screen in each frame ---- a thing is all sprites with the same picture or card; z: 1 lies in front */
const {W,H}=K,N=W*H;
const picture=({A,pics},c,cel)=>pics[c+' '+cel]??=(()=>{const p=A.cells[c];if(!p)return {is:'',dots:new Map};const h=crypto.createHash('md5'),dots=new Map;for(let y=0;y<p.h;y++){const row=A.px.subarray(cel*12288+(p.v+y)*128+p.u,cel*12288+(p.v+y)*128+p.u+p.w);h.update(row);row.forEach((q,x)=>q&&dots.set((y-(p.h>>1)+128)*256+x-(p.w>>1)+128,q))}return {is:h.digest('hex'),dots}})();
function film(w=NOW){const {K,d,A}=w,F=[],WHO=new Set;for(let t=0;t<d.len;t++)for(const o of K.play(id,t+K.LEAD).sprites)if(o.who&&o.n)WHO.add(o.who);                       // cards the scene moves under the name of their place
 for(let t=-1;t<=d.len;t++){const s=K.play(id,t+K.LEAD);s.own=new Uint16Array(N);s.cut={};s.sprites.forEach((o,i)=>o.no=i+1);const rgb=new Uint8Array(N*4);K.render(s,rgb);
 const at=Array.from({length:s.sprites.length+1},()=>[]),dots=at.map(()=>0);for(let k=0;k<N;k++)if(s.own[k]){at[s.own[k]].push(k);dots[s.own[k]]++}const cel=Math.max(0,Math.min((A.n||1)-1,Math.floor(s.cel))),things=new Map,cam=s.cam+s.dy;
 const add=(key,o)=>{things.has(key)||things.set(key,[]);things.get(key).push(o)},name=no=>{const o=s.sprites[no-1];return o.n?(o.cut?'pieces of ':'card ')+(o.who||o.n):o.c+(o.who?' of '+o.who:'')},cuts={};
 for(const j in s.cut){const x=name(Math.floor(j/1000)),y=name(j%1000);if(x!==y||s.cut[j]>=CUT)cuts[x+'>'+y]=(cuts[x+'>'+y]||0)+s.cut[j]}
 s.sprites.forEach((o,i)=>{const p=o.n?{w:o.cut?.[2]??32,h:o.cut?.[3]??32}:A.cells[o.c];add(name(i+1),{c:o.c,x:o.x,y:o.y,w:p.w*Math.abs(o.kx),h:p.h*Math.abs(o.ky),kx:o.kx,ky:o.ky,a:o.a,z:i+1,no:i+1,dots:dots[i+1],pic:o.n?'':picture(w,o.c,cel).is+(o.pal??''),card:!!o.n,glow:!!o.glow,cel,pal:o.pal??p.pal,flip:[o.fx,o.fy].map(v=>v?1:0).join()})});
 for(const [n,r,c,a] of s.cards)if(!s.hide.has(r+','+c))add('card '+(WHO.has(r+','+c)?r+','+c:n),{x:K.CX(c)-s.dx,y:K.CY(r,cam),w:32,h:32,kx:1,ky:1,a,z:999,no:0,dots:1024,pic:'',card:true,rest:true,flip:'0,0'});
 F.push({t,things,own:s.own,at,rgb,cuts,vx:-s.dx,vy:-cam,s})}return F}
const F=film();

/* ---- pictures ---- frames side by side, box = the part of the screen shown, Z times enlarged */
const DIGIT={'-':[0,0,7,0,0],0:[7,5,5,5,7],1:[2,6,2,2,7],2:[7,1,7,4,7],3:[7,1,7,1,7],4:[5,5,7,1,1],5:[7,4,7,1,7],6:[7,4,7,5,7],7:[7,1,1,1,1],8:[7,5,7,5,7],9:[7,5,7,1,7]};
const CRC=Array.from({length:256},(_,n)=>{let c=n;for(let k=0;k<8;k++)c=c&1?0xedb88320^c>>>1:c>>>1;return c>>>0}),crc=b=>{let c=~0;for(const v of b)c=CRC[(c^v)&255]^c>>>8;return ~c>>>0};
const chunk=(t,b)=>{const l=Buffer.alloc(4),c=Buffer.alloc(4),q=Buffer.concat([Buffer.from(t),b]);l.writeUInt32BE(b.length);c.writeUInt32BE(crc(q));return Buffer.concat([l,q,c])};
const look=path.join(SCENES,home,'look');fs.mkdirSync(look,{recursive:true});
function sheetOf(part,box,Z,cols,file,loud){const cw=(box[2]-box[0])*Z+4,ch=(box[3]-box[1])*Z+4,GW=Math.min(cols,part.length)*cw,GH=Math.ceil(part.length/cols)*ch,img=Buffer.alloc(GW*GH*3,70);
 part.forEach((f,i)=>{const ox=i%cols*cw+2,oy=Math.floor(i/cols)*ch+2,[x0,y0]=f.corner||box;for(let y=0;y<ch-4;y++)for(let x=0;x<cw-4;x++){const q=((y0+(y/Z|0))*W+x0+(x/Z|0))*4,p=((oy+y)*GW+ox+x)*3;for(let c=0;c<3;c++)img[p+c]=f.rgb[q+c]}
  const ink=loud.has(f.t)?[255,140,0]:[255,255,255];String(f.t).split('').forEach((c,k)=>DIGIT[c].forEach((r,y)=>{for(let x=-1;x<4;x++)for(let q=0;q<9;q++){const on=x>=0&&x<3&&r>>(2-x)&1,p=((oy+3+y*3+(q/3|0))*GW+ox+3+k*12+(x+1)*3+q%3)*3;if(p+2<img.length)for(let c=0;c<3;c++)img[p+c]=on?ink[c]:0}}))});
 const raw=Buffer.alloc(GH*(GW*3+1)),hd=Buffer.alloc(13);for(let y=0;y<GH;y++)img.copy(raw,y*(GW*3+1)+1,y*GW*3,(y+1)*GW*3);hd.writeUInt32BE(GW,0);hd.writeUInt32BE(GH,4);hd[8]=8;hd[9]=2;
 fs.writeFileSync(path.join(look,file),Buffer.concat([Buffer.from([137,80,78,71,13,10,26,10]),chunk('IHDR',hd),chunk('IDAT',zlib.deflateSync(raw,{level:6})),chunk('IEND',Buffer.alloc(0))]));return GW}
const far3=(p,q,k)=>Math.abs(p.rgb[k*4]-q.rgb[k*4])+Math.abs(p.rgb[k*4+1]-q.rgb[k*4+1])+Math.abs(p.rgb[k*4+2]-q.rgb[k*4+2])>72;                 // a dot that changes for the eye
const around=dots=>{let x0=W,x1=0,y0=H,y1=0;for(const k of dots){const x=k%W,y=k/W|0;x0=Math.min(x0,x);x1=Math.max(x1,x);y0=Math.min(y0,y);y1=Math.max(y1,y)}return x1<x0?[0,0,W,H]:[Math.max(0,x0-6),Math.max(0,y0-6),Math.min(W,x1+7),Math.min(H,y1+7)]};
if(arg==='close'){const [a,b=a]=(String(span||'').match(/^(-?\d+)(?:-(-?\d+))?$/)||[]).slice(1).filter(v=>v!=null).map(Number),part=F.filter(f=>f.t>=a&&f.t<=b);if(!part.length){console.log('which frames? node kit/walk.js',id,'close 56-61');process.exit(1)}
 const dots=[];for(let i=1;i<part.length;i++)for(let k=0;k<N;k++)if((part[i].own[k]||part[i-1].own[k])&&far3(part[i-1],part[i],k))dots.push(k);const v=boxed?.split(',').map(Number),box=v?[v[0],v[1],Math.min(W,v[0]+v[2]),Math.min(H,v[1]+v[3])]:around(dots);
 const fit=z=>Math.max(1,Math.floor(1900/((box[2]-box[0])*z+4))),Z=[8,7,6,5,4,3].find(z=>(box[2]-box[0])*z<1900&&Math.ceil(part.length/fit(z))*((box[3]-box[1])*z+4)<=1500)||2,cols=fit(Z),file=`${id}-close-${span}.png`;sheetOf(part,box,Z,cols,file,new Set);
 console.log(`${path.relative(ROOT,path.join(look,file))}: frames ${a} to ${b}, ${Z} times enlarged, from dot ${box[0]},${box[1]}, ${box[2]-box[0]} x ${box[3]-box[1]} dots`);process.exit(0)}

/* ---- an older version beside this one ---- only what was meant to change may differ */
if(arg==='compare'){const folder=span&&path.resolve(span);if(!folder||!['scene.js','sheet.json'].some(n=>fs.existsSync(path.join(folder,n)))){console.log('which older version? node kit/walk.js',id,'compare <a folder with its scene.js and sheet.json>');process.exit(1)}
 const old=world(folder),P=film(old),n=Math.min(P.length,F.length),seen=new Set,said={},first={},meant=boxed?.split(',').filter(Boolean),gap=[],may=k=>meant.some(m=>m.endsWith('*')?k.startsWith(m.slice(0,-1)):m===k);
 const note=(k,what,t,v=0)=>{const e=(said[what]??={})[k]??={from:t,to:t,v};e.to=t;if(v>e.v)e.v=v},apart=(p,q)=>{let shape=0,shade=0;for(const [k,v] of p)if(!q.has(k))shape++;else if(q.get(k)!==v)shade++;for(const k of q.keys())if(!p.has(k))shape++;return [shape,shade]};
 for(let i=0;i<n;i++){const p=P[i],q=F[i],t=q.t;let dots=0;for(let k=0;k<N;k++)if(p.rgb[k*4]!==q.rgb[k*4]||p.rgb[k*4+1]!==q.rgb[k*4+1]||p.rgb[k*4+2]!==q.rgb[k*4+2])dots++;gap.push(dots);
  for(const v of ['cam','dx','dy','dim','dimCards','tint','ev','lit','white','whiteArt','black','palfx','bar']){const [x,y]=[p,q].map(f=>{const u=f.s[v];return u?.e===0?undefined:v==='palfx'?Object.fromEntries(Object.entries(u).filter(e=>e[1].e)):u}).map(u=>JSON.stringify(u)??'none');if(x!==y){first[v]??=`set differently (${x} before, ${y} now, in frame ${t})`;note('s.'+v,first[v],t)}}
  const order=(f,g)=>[...f.things].filter(([k,l])=>g.things.has(k)&&!l[0].rest&&!g.things.get(k)[0].rest).sort((a,b)=>a[1][0].z-b[1][0].z).map(e=>e[0]).join();if(order(p,q)!==order(q,p))note('the layers','in another order',t);
  for(const key of new Set([...p.things.keys(),...q.things.keys()])){const a=p.things.get(key)||[],b=q.things.get(key)||[];seen.add(key);
   if(!a.length||!b.length){note(key,a.length?'there only in the older version':'there only now',t);continue}if(a.length!==b.length){note(key,'more or fewer sprites',t);continue}
   let far=0,turned=0,shape=0,shade=0,ramp=0,light=0;a.forEach((o,j)=>{const u=b[j];far=Math.max(far,Math.round(Math.hypot(o.x-u.x,o.y-u.y)));if(o.kx!==u.kx||o.ky!==u.ky||o.a!==u.a||o.flip!==u.flip)turned++;if(o.glow!==u.glow)light++;if(o.card)return;
    if(o.pic!==u.pic){const v=apart(picture(old,o.c,o.cel).dots,picture(NOW,u.c,u.cel).dots);shape+=v[0];shade+=v[1]}if(JSON.stringify(old.A.pals[o.pal])!==JSON.stringify(A.pals[u.pal]))ramp++});
   if(far)note(key,'elsewhere on the screen',t,far);if(turned)note(key,'turned, scaled or flipped differently',t);if(light)note(key,'see-through in one version, solid in the other',t);if(shape)note(key,'another outline',t,shape);if(shade)note(key,'other shades inside',t,shade);if(ramp&&!shape&&!shade)note(key,'other colors in its palette',t)}}
 if(old.d.len!==d.len)note('the length',`${old.d.len} frames before, ${d.len} now`,n-2);const changed=new Set(Object.values(said).flatMap(Object.keys)),same=[...seen].filter(k=>!changed.has(k)),odd=meant&&[...changed].filter(k=>!may(k)),differ=gap.filter(Boolean).length,spans=[];gap.forEach((v,i)=>{if(v){const l=spans.at(-1);if(l&&l[1]===F[i].t-1)l[1]++;else spans.push([F[i].t,F[i].t])}});
 console.log(`${id} beside ${span}: ${differ} of ${n} frames look different${differ?` (${spans.map(([a,b])=>a===b?a:a+' to '+b).join(', ')}), by ${Math.max(...gap)} dots at most`:''}${same.length?`\n  the same in every frame: ${same.join(', ')}`:''}`);
 for(const what in said){const l=Object.entries(said[what]).sort((x,y)=>y[1].v-x[1].v);console.log(`  ${what}, frames ${Math.min(...l.map(e=>e[1].from))} to ${Math.max(...l.map(e=>e[1].to))}: ${l.map(([k,e])=>k+(e.v?` (${e.v} dots)`:'')).join(', ')}`)}
 const pick=[];gap.map((v,i)=>[v,i]).sort((x,y)=>y[0]-x[0]).forEach(([v,i])=>{if(v&&pick.length<6&&pick.every(j=>Math.abs(i-j)>n/12))pick.push(i)});pick.sort((x,y)=>x-y);
 if(pick.length){const off=i=>{const rgb=new Uint8Array(N*4);for(let k=0;k<N;k++){const at=[0,1,2].some(c=>P[i].rgb[k*4+c]!==F[i].rgb[k*4+c]);for(let c=0;c<3;c++)rgb[k*4+c]=at?[255,140,0][c]:F[i].rgb[k*4+c]>>2}return {t:F[i].t,rgb}},dots=[];for(const i of pick)for(let k=0;k<N;k++)if([0,1,2].some(c=>P[i].rgb[k*4+c]!==F[i].rgb[k*4+c]))dots.push(k);
  const box=around(dots),Z=Math.max(2,Math.min(6,Math.floor(1880/pick.length/(box[2]-box[0]))));sheetOf([...pick.map(i=>P[i]),...pick.map(i=>F[i]),...pick.map(off)],box,Z,pick.length,id+'-compare.png',new Set);console.log(`the frames that differ most, before, now, and where in orange: ${path.relative(ROOT,path.join(look,id+'-compare.png'))}`)}
 if(meant)console.log(odd.length?`NOT ONLY ${meant.join(', ')}: ${odd.join(', ')} changed too`:`nothing but ${meant.join(', ')} has changed`);process.exit(odd?.length?1:0)}

/* ---- where pieces of one thing meet ---- along a border inside one texture the steps from dot to dot cancel out, at a hard edge they all go the same way. Measured in squares of
   12 dots, for red, green and blue by themselves, and on every field: a see-through piece takes on the field's colors, a solid one doesn't */
if(arg==='seams'&&span==='none'){fs.writeFileSync(BREAKS,`${id}: breaks between the pieces none seen as ${made}. Nothing in this scene is made of more than one picture\n`);console.log('written down: '+path.relative(ROOT,BREAKS));process.exit(0)}
if(arg==='seams'){const names=span||(text(BREAKS).match(/^.*? pieces (\S+)/)||[])[1]||'',[one,two=one]=names.split('/').map(v=>new Set(v.split(',').filter(Boolean).flatMap(n=>n.endsWith('*')?Object.keys(A.cells).filter(c=>c.startsWith(n.slice(0,-1))):[n]))),called=f=>{const l=[];for(const [n,o] of f.things)for(const e of o)if(e.no)l[e.no]=e.c||n;return l};
 const borders=(f,see)=>{for(let k=0;k<N-W;k++)if(f.own[k]&&k%W<W-1)for(const j of [k+1,k+W])if(f.own[j])see(k,j,f.own[k],f.own[j])};
 if(!names||![...one,...two].every(n=>A.cells[n])){const m={};for(const f of F){const l=called(f);borders(f,(k,j,p,q)=>{if(p!==q&&A.cells[l[p]]&&A.cells[l[q]]){const x=[l[p],l[q]].sort().join('+');m[x]=(m[x]||0)+1}})}
  console.log(`Which pictures make up one thing? node kit/walk.js ${id} seams a,b or a,b/c,d\nThese touch most: ${Object.entries(m).sort((a,b)=>b[1]-a[1]).slice(0,16).map(e=>e[0]).join(' ')||'none'}\nAll there are: ${Object.keys(A.cells).join(' ')}`);process.exit(1)}
 const fields=[d.field,...Object.keys(K.BASE.fields).filter(n=>n!==d.field)],places=[],count=[],holes={};let met=0;
 for(const field of fields){d.field=field;let hard=0;met=0;for(const f of film()){const name=called(f),spots={};
  borders(f,(k,j,p,q)=>{const a=name[p],b=name[q],e=spots[(k/W/12|0)*100+(k%W/12|0)]??={in:[0,0,0,0],on:{}},way=p<q?1:-1;let l;if(p===q){if(!one.has(a)&&!two.has(a))return;l=e.in}else if(one.has(a)&&two.has(b)||one.has(b)&&two.has(a))l=e.on[Math.min(p,q)+' '+Math.max(p,q)]??=[0,0,0,0];else return;
   for(let c=0;c<3;c++){const v=f.rgb[k*4+c]-f.rgb[j*4+c];l[c]+=p===q?Math.abs(v):v*way}l[3]++});
  if(field===d.field&&!count.length){const m={};for(let k=0;k<N;k++){const p=f.own[k],a=name[p];if(!p||!one.has(a)&&!two.has(a))continue;for(const step of [1,W])for(let g=2;g<=4;g++){const j=k+g*step;if(j>=N||step===1&&k%W+g>=W)break;const q=f.own[j];if(f.own[k+step]===p)break;if(!q)continue;if(q===p||f.own[k+(g-1)*step])break;const b=name[q];if(one.has(a)&&two.has(b)||one.has(b)&&two.has(a)){const x=[a,b].sort().join(' and ');m[x]=(m[x]||0)+1}break}}
    for(const x in m)if(m[x]>=5)(holes[x]??=[]).push(f.t)}
   for(const at in spots)for(const pq in spots[at].on){const on=spots[at].on[pq],usual=spots[at].in;if(on[3]<7)continue;met++;const e={hard:0};for(let c=0;c<3;c++){const step=Math.abs(on[c])/on[3],u=usual[c]/(usual[3]||1);if(step/(u+4)>e.hard)Object.assign(e,{hard:step/(u+4),step,u})}
   if(e.hard<=2)continue;hard++;Object.assign(e,{field,t:f.t,rgb:f.rgb,pair:[...new Set(pq.split(' ').map(n=>name[n]))].sort().join(' on '),x:at%100*12,y:(at/100|0)*12});
   const g=places.find(g=>g.pair===e.pair&&Math.abs(g.x-e.x)<=12&&Math.abs(g.y-e.y)<=12);if(!g)places.push({...e,when:new Set([f.t])});else{g.when.add(f.t);if(e.hard>g.hard)Object.assign(g,e)}}}
  count.push(`${field} ${hard}`)}
 const top=places.sort((a,b)=>b.hard-a.hard).slice(0,18),old=readList(BREAKS),kin=fs.readdirSync(path.join(SCENES,home)).filter(f=>f.endsWith('-seams.txt')&&f!==id+'-seams.txt').flatMap(f=>readList(path.join(SCENES,home,f))).filter(o=>o.why),spot=w=>[w.split('|')[1]?.split(',')[0].trim(),...(w.match(/around (\d+),(\d+)/)||[]).slice(1).map(Number)];
 if(top.length)sheetOf(top.map(e=>({t:e.t,rgb:e.rgb,corner:[Math.max(0,Math.min(W-36,e.x-12)),Math.max(0,Math.min(H-36,e.y-12))]})),[0,0,36,36],8,6,id+'-seams.png',new Set);
 const lines=top.map(e=>{const what=`frame ${e.t} on ${e.field}`.padEnd(22)+`| ${e.pair}, around ${e.x+6},${e.y+6}: ${Math.round(e.step)} of 255 across it, ${Math.round(e.u)} from dot to dot beside it; frames ${Math.min(...e.when)} to ${Math.max(...e.when)}`;
  const same=old.find(o=>o.what===what.trim()),near=old.find(o=>{const [p,x,y]=spot(o.what);return o.why&&p===e.pair&&Math.abs(x-e.x-6)<=12&&Math.abs(y-e.y-6)<=12})||kin.find(o=>spot(o.what)[0]===e.pair);return `  ${what} | why: ${same?same.why:near?'? '+near.why.replace(/^\?\s*/,''):''}`});
 const sum=`${met} stretches where they meet; hard breaks by field: ${count.join(', ')}; in ${places.length} places${places.length>18?', the 18 hardest below':''}${met?'':'; THE PIECES NEVER TOUCH'}`,gaps=Object.entries(holes).map(([x,l])=>`gap of 1 to 3 dots between ${x} in ${l.length} frames, from ${l[0]} on`);
 fs.writeFileSync(BREAKS,`${id}: breaks between the pieces ${names} seen as ${made}. ${sum}\n${gaps.map(g=>'  '+g.padEnd(22)+' | why: '+(old.find(o=>o.why&&o.what.startsWith(g.split(' in ')[0]))?.why??'')+'\n').join('')}${lines.join('\n')}\n`);
 if(gaps.length)console.log(`${id}: LOOK with close: ${gaps.join('; ')}`);console.log(`${id}: ${sum}${top.length?`\n${lines.map(l=>l.split('| why:')[0]).join('\n')}\nenlarged, in this order, in ${path.relative(ROOT,path.join(look,id+'-seams.png'))}; write why each may stay into ${path.relative(ROOT,BREAKS)}`:''}`);process.exit(0)}

/* ---- from each frame to the next ---- */
const sum=l=>l.reduce((a,o)=>a+o.dots,0),mean=(l,f)=>l.reduce((a,o)=>a+f(o),0)/l.length,turnBy=(a,b)=>Math.abs(((b-a)%360+540)%360-180),area=l=>l.reduce((a,o)=>a+o.w*o.h,0);
const meet=(o,u)=>Math.max(0,Math.min(o.x+o.w/2,u.x+u.w/2)-Math.max(o.x-o.w/2,u.x-u.w/2))*Math.max(0,Math.min(o.y+o.h/2,u.y+u.h/2)-Math.max(o.y-o.h/2,u.y-u.h/2)),meets=(a,b)=>a.reduce((s,o)=>s+b.reduce((r,u)=>r+meet(o,u),0),0);
/* a thing in two frames, moved to where it fits best. look: how many of its dots, 0 to 100, have no dot of a like color in the other frame, one dot to the side allowed;
   paint: the same shape, but how many of the dots both have are of another color (0 when the shape changed too) */
function differs(p,q,a,b){const dotsOf=(f,l)=>l.flatMap(o=>f.at[o.no]),P=dotsOf(p,a),Q=dotsOf(q,b);if(!P.length||!Q.length)return {look:100,paint:0};
 const inP=new Uint8Array(N),inQ=new Uint8Array(N);for(const k of P)inP[k]=1;for(const k of Q)inQ[k]=1;const like=(f,i,g,k)=>Math.abs(f.rgb[i*4]-g.rgb[k*4])+Math.abs(f.rgb[i*4+1]-g.rgb[k*4+1])+Math.abs(f.rgb[i*4+2]-g.rgb[k*4+2])<=72;
 const found=(f,l,g,inG,dx,dy,step,r)=>{let good=0,over=0,n=0;for(let i=0;i<l.length;i+=step){n++;const x=l[i]%W+dx,y=(l[i]/W|0)+dy;let hit=0;out:for(let v=-r;v<=r;v++)for(let u=-r;u<=r;u++){const X=x+u,Y=y+v,k=Y*W+X;if(X>=0&&Y>=0&&X<W&&Y<H&&inG[k]){hit=1;if(like(f,l[i],g,k)){good++;break out}}}over+=hit}return [good/n,over/n]};
 let at=[0,0],top=-1;const thin=Math.max(1,P.length>>9),far=(xs,ys,step,r)=>{for(const y of ys)for(const x of xs){const v=found(p,P,q,inQ,x,y,step,r)[0]-.001*Math.hypot(x,y);if(v>top){top=v;at=[x,y]}}},span=(c,n,s)=>Array.from({length:2*n+1},(_,i)=>c+(i-n)*s);
 far(span(0,8,3),span(0,8,3),thin,1);const [cx,cy]=at;top=-1;far(span(cx,2,1),span(cy,2,1),thin,0);
 const A=found(p,P,q,inQ,at[0],at[1],1,1),B=found(q,Q,p,inP,-at[0],-at[1],1,1),same=Math.min(A[1],B[1]);return {look:Math.round(100*(1-(A[0]+B[0])/2)),paint:same<.9?0:Math.round(100*(1-(A[0]+B[0])/(A[1]+B[1])))}}
const steps=[];
for(let i=1;i<F.length;i++){const p=F[i-1],q=F[i],loud=[],calm={},far={},still=[],go=[],gone=[],came=[],vx=q.vx-p.vx,vy=q.vy-p.vy;
 for(const key of new Set([...p.things.keys(),...q.things.keys()])){const a=p.things.get(key)||[],b=q.things.get(key)||[],lit=[...a,...b].every(o=>o.glow),size=Math.max(sum(a),sum(b));
  if([...a,...b].every(o=>o.rest)&&a.length===b.length)continue;
  if(!a.length||!b.length){if(size>=24){const f=a.length?p:q,l=a.length?a:b;(a.length?gone:came).push([key,l,size>=90&&(!lit||l.reduce((n,o)=>n+f.at[o.no].filter(k=>far3(p,q,k)).length,0)>=90)])}continue}
  if(a.length!==b.length||a.length>6){calm[key]='come and go';if(sum(a)+sum(b)>300&&Math.abs(sum(a)-sum(b))>.6*size)loud.push(`${key}: from ${sum(a)} to ${sum(b)} dots`);
   else if(a.length!==b.length&&a.length<=12&&b.length<=12){const more=a.length>b.length,[l,f]=more?[[...a],p]:[[...b],q],way=more?-1:1;for(const o of more?b:a){const k=l.map((u,i)=>[Math.hypot(u.x-o.x-way*vx,u.y-o.y-way*vy),i]).sort((x,y)=>x[0]-y[0])[0][1];l.splice(k,1)}      // what has no partner in the other frame
    const n=Math.max(...l.map(o=>o.glow?f.at[o.no].filter(k=>far3(p,q,k)).length:o.dots));if(n>=90)loud.push(`${key}: one of ${Math.max(a.length,b.length)} ${more?'gone':'there'} at once (${n} dots)`)}continue}
  if(b.length>1&&b[0].card){const fit=(o,u)=>Math.hypot(u.x-o.x-vx,u.y-o.y-vy)+16*Math.abs(Math.abs(u.kx)-Math.abs(o.kx))+16*Math.abs(Math.abs(u.ky)-Math.abs(o.ky))+turnBy(o.a,u.a)/12;let top=1/0,best;            // cards with one picture: the pairs that fit best all together
   const go=(j,left,l,n)=>{if(n>=top)return;if(!left.length){top=n;best=l;return}left.forEach((u,i)=>go(j+1,left.filter((_,k)=>k!==i),[...l,u],n+fit(a[j],u)))};go(0,b.slice(),[],0);b.splice(0,b.length,...best)}
  const mx=mean(b,o=>o.x)-mean(a,o=>o.x)-vx,my=mean(b,o=>o.y)-mean(a,o=>o.y)-vy,move=Math.hypot(mx,my),grow=Math.max(...b.map((o,j)=>Math.max(Math.abs(Math.abs(o.kx/a[j].kx)-1),Math.abs(Math.abs(o.ky/a[j].ky)-1)))),turn=Math.max(...b.map((o,j)=>turnBy(a[j].a,o.a))),fresh=b.some((o,j)=>o.pic!==a[j].pic);
  if(size>=60)far[key]=move;                                                                            // sparks may jump about
  if(fresh&&size>=60){const v=differs(p,q,a,b);if(v.look>=LOOK&&!lit)loud.push(`${key}: another drawing, ${v.look}% of it differs`);else if(v.paint>=PAINT&&!lit)loud.push(`${key}: same shape, ${v.paint}% of it in other colors`);calm[key]=v.look}else if(move>=1||grow>.02||turn>1)calm[key]='moves';
  if(fresh&&size>=250&&!lit&&move<12&&Math.min(sum(a),sum(b))>.5*size){const ends=(f,l)=>{let x0=W,x1=0,y0=H,y1=0;for(const o of l)for(const k of f.at[o.no]){const x=k%W,y=k/W|0;x0=Math.min(x0,x);x1=Math.max(x1,x);y0=Math.min(y0,y);y1=Math.max(y1,y)}return [y0,y1,x0,x1]},u=ends(p,a),v=ends(q,b),g=v.map((e,i)=>Math.abs(e-u[i]-(i<2?vy:vx))),m=Math.max(...g);if(m>=EDGE)loud.push(`${key}: its ${['top','foot','left edge','right edge'][g.indexOf(m)]} is ${Math.round(m)} dots further ${v[g.indexOf(m)]>u[g.indexOf(m)]?['down','down','right','right'][g.indexOf(m)]:['up','up','left','left'][g.indexOf(m)]}`)}
  if(turn>=40&&size>=90)loud.push(`${key}: turns ${Math.round(turn)} degrees`);if(grow>=.5&&size>=150&&!lit)loud.push(`${key}: ${Math.round(100*grow)}% bigger or smaller`);
  const seen=l=>l.some(o=>o.x>=0&&o.x<W&&o.y>=0&&o.y<H),reach=(at,of)=>Math.max(...b.map(o=>o[at]+o[of]/2))-Math.min(...b.map(o=>o[at]-o[of]/2)),less=Math.min(sum(a),sum(b));
  if(!lit&&size>=90&&less<.1*size&&seen(a)&&seen(b))loud.push(`${key}: ${sum(b)<sum(a)?'out of':'in'} sight at once (${size-less} dots)`);
  if(!lit&&size>=250&&move>1.2*Math.max(reach('x','w'),reach('y','h')))loud.push(`${key}: leaps ${Math.round(move)} dots, more than its own size`);
  if(size>=250&&!lit){if(move>=1.5)go.push([key,b]);else if(!fresh&&grow<.02&&turn<1&&!b[0].card)still.push([key,b])}}
 for(const g of gone){const own=e=>e[0]===g[0].replace(/^card /,'pieces of ')&&e[0]!==g[0],c=came.filter(e=>!e[3]&&(own(e)||e[2]===g[2]||sum(e[1])<2*sum(g[1])&&sum(g[1])<2*sum(e[1]))).map(e=>[meets(g[1],e[1])/Math.min(area(g[1]),area(e[1])),e]).sort((x,y)=>own(y[1])-own(x[1])||y[0]-x[0])[0];                       // one thing goes and another takes its place: is it the same thing?
  if(c&&c[0]>=.4){const v=differs(p,q,g[1],c[1][1]);c[1][3]=1;if((g[2]||c[1][2])&&(v.look>=LOOK||v.paint>=PAINT))loud.push(`${g[0]}: turns into ${c[1][0]}, ${Math.max(v.look,v.paint)}% of it differs`);else calm[g[0]]=v.look}
  else if(g[2])loud.push(`${g[0]}: gone at once (${sum(g[1])} dots)`);else calm[g[0]]='goes'}
 for(const c of came)if(!c[3]){if(c[2])loud.push(`${c[0]}: there at once (${sum(c[1])} dots)`);else calm[c[0]]='comes'}
 for(const [k,b] of q.things){const a=p.things.get(k);if(a&&sum(a)>=60&&sum(b)>=60&&!a.some(o=>o.rest)&&!b.some(o=>o.rest)&&a.every(o=>o.glow===a[0].glow)&&b.every(o=>o.glow!==a[0].glow))loud.push(`${k}: ${a[0].glow?'turns solid':'turns see-through'}`)}
 for(const j in q.cuts)if(q.cuts[j]>=CUT&&!(p.cuts[j]>=CUT)){const [x,y]=j.split('>');loud.push(`${x}: its light wipes out part of ${x===y?'the other '+y:y} (${q.cuts[j]} dots)`)}
 const across=go.flatMap(([k,b])=>still.filter(([,l])=>meets(b,l)>=.25*Math.min(area(b),area(l))).map(([o])=>`${k}: moves across ${o}, which stays as it is`));
 const both=[...q.things.keys()].filter(k=>p.things.has(k)&&!q.things.get(k).some(o=>o.rest)&&!p.things.get(k).some(o=>o.rest)&&sum(q.things.get(k))>=60),z=(f,k,m)=>Math[m](...f.things.get(k).map(o=>o.z)),front=(f,x,y)=>z(f,x,'max')<z(f,y,'min')?1:z(f,x,'min')>z(f,y,'max')?-1:0;
 both.forEach((x,m)=>both.slice(m+1).forEach(y=>{const v=front(q,x,y);if(front(p,x,y)*v===-1&&meets(q.things.get(x),q.things.get(y))>=40)loud.push(v===1?`${x}: comes in front of ${y}`:`${x}: goes behind ${y}`)}));
 let dots=0;for(let k=0;k<N;k++)if(far3(p,q,k))dots++;
 steps.push({t:q.t,loud:dots<12?[]:loud,calm,far,across,dots})}
steps.forEach((e,i)=>{const near=(k,way)=>{for(let j=1;j<=6;j++){const v=steps[i+way*j]?.far[k];if(v>=1)return v}return 0};                                             // a thing drawn anew every third frame moves in steps: compare with its last and its next real step
 for(const k in e.far)if(e.far[k]>=12&&e.far[k]>2.5*Math.max(near(k,-1),near(k,1),1))e.loud.push(`${k}: jumps ${Math.round(e.far[k])} dots, its other steps are ${Math.round(Math.max(near(k,-1),near(k,1)))} at most`);
 for(const x of e.across)if(!steps[i-1]?.across.includes(x)&&steps[i+1]?.across.includes(x))e.loud.push(x)});

/* ---- the field ---- its few colors, dimmed and tinted together, round against each other: for one frame the whole screen can take another color, or its pattern vanish */
const rest=f=>{const m=new Uint8Array(N);for(const l of f.things.values())for(const o of l)if(o.rest)for(let y=-16;y<16;y++)for(let x=-16;x<16;x++){const X=o.x+x,Y=o.y+y;if(X>=0&&Y>=0&&X<W&&Y<H)m[Y*W+X]=1}return m},masks=F.map(rest);
const field=[];for(let i=1;i<F.length;i++){const p=F[i-1],q=F[i],m=new Map;field.push(m);if(p.vx!==q.vx||p.vy!==q.vy)continue;for(let k=0;k<N;k++)if(!p.own[k]&&!q.own[k]&&!masks[i-1][k]&&!masks[i][k]&&k<142*W){const a=(p.rgb[k*4]<<16)+(p.rgb[k*4+1]<<8)+p.rgb[k*4+2],b=(q.rgb[k*4]<<16)+(q.rgb[k*4+1]<<8)+q.rgb[k*4+2];const e=m.get(a+'>'+b);if(e)e[2]++;else m.set(a+'>'+b,[a,b,1])}}
const big=m=>[...m.values()].filter(e=>e[2]>=200),many=l=>l.reduce((a,e)=>a+e[2],0),kinds=(m,side)=>new Set(big(m).map(e=>e[side])).size,ch=(v,c)=>v>>16-8*c&255;
steps.forEach((e,i)=>{const A=big(field[i]),B=steps[i+1]?big(field[i+1]):[];if(many(A)<SEEN||many(B)<SEEN)return;
 const back=A.filter(([a,b])=>B.some(([c,d])=>b===c&&[0,1,2].some(z=>(ch(b,z)-ch(a,z))*(ch(d,z)-ch(c,z))<0)));if(many(back)>.4*many(A))e.loud.push('the field: takes another color for this one frame');
 const n=kinds(field[i],1);if(n<kinds(field[i],0)&&[1,2,3,4].some(j=>field[i+j]&&kinds(field[i+j],1)>n))e.loud.push('the field: part of its pattern vanishes and comes back')});

/* ---- the list ---- a line for every step with something loud in it, and one for every calm stretch of up to 6 frames */
const lines=[],KIND=/there at once|gone at once|out of sight at once|in sight at once|its light wipes out part of|turns into|moves across|turns see-through|turns solid/;let run=null;
const short=l=>{const m={},n=x=>+(x.match(/(\d+) dots/)||[0,0])[1];for(const x of l)(m[(x.match(KIND)||[x])[0]]??=[]).push(x);return Object.entries(m).map(([k,v])=>v.sort((a,b)=>n(b)-n(a)).slice(0,2).join('; ')+(v.length>2?`; and ${v.length-2} more like that`:'')).join('; ')};       // fog made of twenty puffs would fill a page
const close=()=>{if(!run)return;const m={};for(const c of run.calm)for(const k in c)(m[k]??=[]).push(c[k]);
 const say=k=>{const n=m[k].filter(v=>typeof v==='number'),w=['comes','goes','come and go','moves'].find(v=>m[k].includes(v));return k+(n.length?` ${n.length} new drawing${n.length>1?'s':''} (${[...new Set([Math.min(...n),Math.max(...n)])].join('-')}% differs)`:' '+w)};
 lines.push({from:run.from,to:run.to,text:Object.keys(m).map(say).join(', ')||'nothing moves'});run=null};
for(const e of steps){if(e.loud.length){close();lines.push({from:e.t-1,to:e.t,loud:1,text:short(e.loud)+` [${e.dots} dots change]`});continue}if(!run||e.t-run.from>6){close();run={from:e.t-1,to:e.t,calm:[]}}run.to=e.t;run.calm.push(e.calm)}close();
const hot=new Set(steps.flatMap(e=>[...Object.keys(e.calm),...e.loud.map(x=>x.split(':')[0])])),used=new Set;for(const f of F){const nos=new Set;for(const [k,l] of f.things)if(hot.has(k))for(const o of l)if(!o.rest)nos.add(o.no);for(let k=0;k<N;k++)if(f.own[k]&&nos.has(f.own[k]))used.add(k)}
const box=around(used),Z=+arg||(box[2]-box[0]>170?2:3),cols=Math.max(1,Math.floor(1560/((box[2]-box[0])*Z+4))),rows=Math.max(1,Math.floor(1300/((box[3]-box[1])*Z+4))),per=cols*rows,shown=F,loud=new Set(steps.filter(e=>e.loud.length).map(e=>e.t));
for(const f of fs.readdirSync(look))if(new RegExp(`^${id}-walk-\\d+\\.png$`).test(f))fs.unlinkSync(path.join(look,f));
let pages=0;for(let g=0;g<shown.length;g+=per)sheetOf(shown.slice(g,g+per),box,Z,cols,`${id}-walk-${++pages}.png`,loud);
const part=box[2]-box[0]<W||box[3]-box[1]<H?`The pages show dots ${box[0]} to ${box[2]} across and ${box[1]} to ${box[3]} down; nothing of the scene lies outside`:'The pages show the whole screen';
const old=readList(LIST),what=l=>`${l.from}>${l.to}`.padEnd(8)+'| '+l.text,plain=w=>w.replace(/\[.*?\]|\(.*?\)|\d+%|\b\d+ (dots|degrees|new|more)/g,'').replace(/\s+/g,' ').trim(),shares=w=>[...w.matchAll(/(\d+)(?:-(\d+))?%/g)].flatMap(m=>[+m[1],+(m[2]??m[1])]),near=(v,w)=>{const a=shares(v),b=shares(w);return a.every((n,i)=>Math.abs(n-b[i])<=8)},reason=w=>{const e=old.find(e=>e.what===w.trim())||old.find(e=>plain(e.what)===plain(w)&&near(e.what,w))||old.find(e=>plain(e.what)===plain(w));if(e)return e.why&&!near(e.what,w)?'? '+e.why.replace(/^\?\s*/,''):e.why;const ends=v=>v.split('|')[0].trim().split(/(?<=\d)>/).map(Number),[a,b]=ends(w),l=old.filter(e=>{const [c,d]=ends(e.what);return e.why&&c<b&&d>a}).map(e=>e.why.replace(/^\?\s*/,''));return l.length?'? '+[...new Set(l)].join(' / '):''};
fs.writeFileSync(LIST,`${id}: ${d.len} frames, walked as ${made}. "12>13" is the step from frame 12 to frame 13; "!" asks for a second look. ${part}\n`+lines.map(l=>{const w=what(l);return (l.loud?'! ':'  ')+w+' | why: '+reason(w)}).join('\n')+'\n');
console.log(`${id}: ${shown.length} frames on ${pages} pages (${path.relative(ROOT,look)}/${id}-walk-N.png), ${lines.length} lines (${lines.filter(l=>l.loud).length} with "!") in ${path.relative(ROOT,LIST)}`);
