const fs=require("fs"), assert=require("assert");
const {api:e,state:s}=eval(fs.readFileSync("runtime.js","utf8")+';loadEngine(fs.readFileSync("engine.wasm"))');
let totals=Array(10).fill(0);
for(let a=0;a<48;a++)for(let b=a+1;b<49;b++)for(let c=b+1;c<50;c++)for(let d=c+1;d<51;d++)for(let f=d+1;f<52;f++)totals[e.testScore(a,b,c,d,f)>>20]++;
console.log(totals);assert.deepEqual(totals,[1302540,1098240,123552,54912,10200,5108,3744,624,36,4]);
for(let n of [2,6])for(let t=1;t<=150;t++){
 e.start(n,1,2,100,t%10+1,t*555);
 for(let h=0;h<12;h++){
 let p=i=>s.slice(19+i*12,31+i*12);
 let seats=Array.from({length:n},(_,i)=>i);
 assert.equal(new Set(seats.map(i=>p(i)[10])).size,n);
 let steps=0;while(!s[10]){
 assert(++steps<300);let r=Math.random();
 assert(t<4&&s[5]?e.bot():e.act(r<.15?-1:r<.75?0:r<.93?e.minimum():e.maximum()));
 }
 assert.equal(seats.reduce((v,i)=>v+p(i)[0],0),100*n);
 if(!e.deal())break;
 }
}
console.log("Game tests passed");
// 3 live players. Short stack wins main, middle wins side, excess returned.
e.start(6,1,2,100,3,39);
function setup(chips){
 s[9]=2;s[5]=0;s[7]=5;s[8]=s[12]=0;
 chips.forEach((v,i)=>s.set([v,0,0,+(v===0),-1,12-i,25-i,0,0,0,i,0],19+12*i));
 s.set([0,15,31,47,7],14);
}
setup([30,60,100,0,0,0]);e.act(30);e.act(60);e.act(0);
assert(s[10]);assert.deepEqual([s[19],s[31],s[43]],[90,60,40]);
setup([100,100,100,25,0,0]);s[10]=0;
e.act(20);e.act(0);e.act(0);e.act(25);
assert.equal(s[5],0);assert.equal(e.maximum(),0);assert.equal(e.act(45),0);
e.act(0);e.act(0);e.act(0);assert(s[10]);
e.start(2,1,2,100,5,1);assert.equal(s[5],0);assert.equal(e.minimum(),4);
e.act(0);e.act(0);assert.equal(s[5],1);assert.equal(s[7],3);
s.set([8,9,10,11,12],14);while(!s[10])e.act(0);assert.equal(s[19],100);assert.equal(s[31],100);
console.log("Side pot, short raise, action order and split passed");
