/* node kit/leftover.js   what still differs from the finished board in the last frames of every scene (above the text bar): dots and the box they lie in.
   A few dots in a small box on the very last frame = something that pops out instead of leaving. */
const K=require('./load.js');const o=new Uint8Array(K.W*K.H*4),BAR=142;
for(const id of process.argv.length>2?process.argv.slice(2):Object.keys(K.SCENES)){const L=K.SCENES[id].len;K.render(K.play(id,L+4+K.LEAD),o);const end=o.slice();const line=[];
 for(let q=L-8;q<L;q++){K.render(K.play(id,q+K.LEAD),o);let n=0,x0=999,x1=-1,y0=999,y1=-1;for(let y=0;y<BAR;y++)for(let x=0;x<K.W;x++){const k=(y*K.W+x)*4;if(Math.abs(o[k]-end[k])+Math.abs(o[k+1]-end[k+1])+Math.abs(o[k+2]-end[k+2])>60){n++;if(x<x0)x0=x;if(x>x1)x1=x;if(y<y0)y0=y;if(y>y1)y1=y}}
  line.push(q+':'+(n?`${n}[${x0}-${x1},${y0}-${y1}]`:0))}
 console.log(id.padEnd(12)+' len '+L+'  '+line.join('  '))}
