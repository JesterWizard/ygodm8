/* node kit/why.js <id>     a first draft of the causes in <id>-walk.txt, from scenes/<x>/why.txt. For scenes whose list says the same few things over and over, and for the same scene on other boards.
   why.txt holds one kind of change a line: what the list says (a regular expression), " = ", the cause as it is seen in the picture:
     ^bar\d: turns into thick = the line stands on a card: the light swells and strikes there
     ^pieces of .* there at once = the card itself, broken along the cracks
   Only lines without a reason are filled, and each gets a "?" in front, so the check stays red: look at the frame, put right what isn't so there, take the "?" away.
   It prints what no rule explains. Those changes are the ones to look at first. */
const fs=require('fs'),path=require('path'),S=path.join(__dirname,'..','scenes'),id=process.argv[2],home=fs.readdirSync(S).find(d=>fs.existsSync(path.join(S,d,id+'-walk.txt')));
if(!home){console.log('no list yet: node kit/walk.js '+id);process.exit(1)}
const list=path.join(S,home,id+'-walk.txt'),file=path.join(S,home,'why.txt');if(!fs.existsSync(file)){console.log('write '+path.relative(path.join(S,'..'),file)+' first, see the top of this file');process.exit(1)}
const rules=fs.readFileSync(file,'utf8').split('\n').filter(l=>l.includes(' = ')).map(l=>{const i=l.indexOf(' = ');return {is:new RegExp(l.slice(0,i).trim()),why:l.slice(i+3).trim()}});let filled=0,open=0,left=0;
const out=fs.readFileSync(list,'utf8').split('\n').map(l=>{const [what,why]=l.split('| why:');if(why===undefined||why.trim())return l;const loud=l.startsWith('!'),i=what.indexOf('|'),said=[],bare=[];
 for(const part of what.slice(i+1).replace(/\[\d+ dots change\]/,'').split(loud?/;/:/, (?![^(]*\))/).map(v=>v.trim()).filter(Boolean)){const r=rules.find(r=>r.is.test(part));if(r)said.includes(r.why)||said.push(r.why);else bare.push(part)}
 if(loud&&bare.length){open+=bare.length;console.log(`${what.slice(1,i).trim()}  ${bare.join('; ')}`)}
 if(!said.length){left++;return l}filled++;return what+'| why: ? '+said.join('; ')});
fs.writeFileSync(list,out.join('\n'));console.log(`${id}: ${filled} lines filled in, each with a "?" until you have looked; ${left} still empty; ${open} changes with "!" that no rule explains`);
