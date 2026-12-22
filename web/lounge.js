// Four beats per bar. Bass line, keyboard voicing and swung melody.
const score = [
 [[38,45,48,42],[53,60,64,69],[69,72,76,74]],
 [[43,47,50,49],[53,59,64,69],[71,69,65,62]],
 [[36,40,43,47],[52,59,62,67],[64,67,71,74]],
 [[45,49,52,39],[55,61,65,70],[73,70,69,0]],
 [[38,41,45,46],[53,60,64,69],[65,69,72,76]],
 [[43,38,41,42],[53,59,63,68],[75,74,68,65]],
 [[36,43,47,48],[52,57,62,67],[67,64,62,60]],
 [[36,40,43,40],[52,58,62,69],[0,64,67,70]],
 [[41,45,48,52],[57,60,64,67],[72,76,79,81]],
 [[46,41,44,42],[56,62,65,72],[80,77,74,72]],
 [[40,43,47,50],[55,59,62,66],[71,67,66,64]],
 [[45,40,43,39],[55,61,65,70],[65,67,70,73]],
 [[38,45,48,42],[53,60,64,69],[76,74,72,69]],
 [[43,47,50,49],[53,59,64,68],[68,71,74,77]],
 [[36,40,43,47],[52,59,62,67],[76,72,67,0]],
 [[45,43,40,37],[55,61,65,70],[0,64,67,70]]
];
let ctx, bus, hiss, beat=0, when=0;
function note(midi,t,d,v,type='sine'){
 const g=ctx.createGain(),o=ctx.createOscillator();
 o.type=type;o.frequency.value=440*2**((midi-69)/12);
 g.gain.setValueAtTime(0,t);g.gain.linearRampToValueAtTime(v,t+.008);
 g.gain.exponentialRampToValueAtTime(.00001,t+d);
 o.connect(g).connect(bus);o.start(t);o.stop(t+d);
}
function brush(t,d,v,hz){
 const src=ctx.createBufferSource(),filter=ctx.createBiquadFilter(),g=ctx.createGain();
 src.buffer=hiss;filter.type='bandpass';filter.frequency.value=hz;
 g.gain.setValueAtTime(v,t);g.gain.exponentialRampToValueAtTime(.0001,t+d);
 src.connect(filter).connect(g).connect(bus);src.start(t,Math.random()*.4,d);
}
function swing(){
 if(ctx.state!=='running')return;
 when=Math.max(ctx.currentTime,when);
 while(when<ctx.currentTime+.18){
  const k=beat%4,[bass,chord,lead]=score[Math.floor(beat/4)%score.length],t=when;
  note(bass[k],t,.74,.115,'triangle');
  if(k===0||k===2)chord.forEach((n,i)=>note(n,t+i*.013+(k?.42:0),k?.67:1.8,.029));
  if(lead[k]&&(k!==1||beat%8===1)){
   const start=t+(k===1?.42:0);
   note(lead[k],start,1.1,.055);note(lead[k]+12,start,.26,.012);
  }
  brush(t,k%2?.38:.1,k%2?.043:.021,6400);
  if(k%2)brush(t+.42,.13,.026,7900);
  beat++;when+=60/92;
 }
}
function enableAudio(){
 if(!window.AudioContext)return;
 if(!ctx){
  ctx=new AudioContext();bus=ctx.createGain();bus.connect(ctx.destination);
  hiss=ctx.createBuffer(1,ctx.sampleRate,ctx.sampleRate);
  const a=hiss.getChannelData(0);
  for(let i=0;i<a.length;i++)a[i]=2*Math.random()-1;
  setInterval(swing,75);
 }
 ctx.resume().then(swing).catch(()=>{ // Retry on the next user gesture.
 });
}
function effect(kind){
 if(!ctx||ctx.state!=='running')return;
 const t=ctx.currentTime;
 if(kind==='deal'||kind==='fold'){
  brush(t,.24,.29,1800);
  if(kind==='deal')brush(t+.12,.19,.26,2900);
 }else if(kind==='check'){
  for(const delay of [0,.105])note(48,t+delay,.112,.21,'triangle');
 }else{
  const notes=kind==='win'?[67,71,74,79]:kind==='chips'?[86,94,89]:[79];
  notes.forEach((n,i)=>{
   const start=t+i*(kind==='win'?.13:.052);
   note(n,start,kind==='win'?.9:.105,.088);
   if(kind==='chips')brush(start,.065,.24,4200);
  });
 }
}
