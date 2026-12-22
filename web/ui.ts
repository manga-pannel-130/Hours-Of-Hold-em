declare const engine:{api:Record<string,(...args:number[])=>number>,state:Int32Array},chip:string;
const {api:e,state:s}=engine;
const el=(id:string)=>document.getElementById(id)!;
const input=(id:string)=>el(id) as HTMLInputElement;
const app=el('app'),names=['Milo','Daisy','Duke','Cleo','Felix','Jade','Baron','Raven','Ace','Victoria'];
const stakes=[['Rookie',1,2],['Casual',2,5],['Standard',5,10],['High stakes',25,50],['Elite',100,200]] as const;
const ranks=['High card','One pair','Two pair','Three of a kind','Straight','Flush','Full house','Four of a kind','Straight flush','Royal flush'];
function read(key:string,def:string){try{return localStorage.getItem('hours.'+key)??def}catch{return def}}
function save(key:string,value:string){try{localStorage.setItem('hours.'+key,value)}catch{}}
let username=read('user','Guest').replace(/[^a-z0-9 _-]/gi,'').slice(0,14)||'Guest';
let wallet=Number(read('wallet','1000')),size=2,level=1,table=0,practice=false,buy=200;
declare function effect(kind:string):void;
declare function enableAudio():void;
declare const ctx:AudioContext|undefined;
let sound=read('sound','on')==='on';
function soundLabel(){el('sound').textContent=sound?'Sound on':'Sound off'}
soundLabel();
el('sound').onclick=()=>{
 sound=!sound;save('sound',sound?'on':'off');soundLabel();
 if(sound)enableAudio();else ctx?.suspend();
};
function welcome(){
 app.innerHTML=`<form id="welcome" class="panel">
 <div class="owl" role="img" aria-label="Ollie the owl tipping his hat"></div>
 <div><small>♦ &nbsp; Hours Of Hold’em &nbsp; ♦</small>
 <h2>Welcome in!</h2>
 <p>I’m Ollie, your host. What should I call you?</p>
 <input id="name" aria-label="Your name" required maxlength="14" placeholder="Your name" autocomplete="nickname" value="${username==='Guest'?'':username}">
 <button class="primary" type="submit">Enter the lounge</button></div></form>`;
 el('welcome').onsubmit=event=>{
  event.preventDefault();
  username=input('name').value.replace(/[^a-z0-9 _-]/gi,'').trim();
  if(!username){input('name').placeholder='Use letters or numbers';input('name').value='';return}
  save('user',username);
  if(sound)enableAudio();
  lobby();
 };
}
const money=(n:number)=>'$'+n.toLocaleString('en-US');
const portrait=(i:number)=>'<div class="portrait" style="--delay:-'+i*.37+'s;--angle:'+(i%2?-1:1)*(3+i%5)+'deg;--x:'+i%5*25+'%;--y:'+(i>=5?100:0)+'%"></div>';
function lobby(){
 el('wallet').textContent='Balance '+money(wallet);
 app.innerHTML=`<div id="home"><small>Private lounge &nbsp; ◆ &nbsp; No-limit hold’em</small><div class="row"><h2>Choose your table</h2><a href="https://github.com/manga-pannel-130/Hours-Of-Hold-em/issues/new" target="_blank" rel="noopener noreferrer" style="color:var(--gold);font-size:13px">Give feedback ↗</a></div>
 <section><div class="panel"><div class="row"><h3 id="pick"></h3><div class="row"><button id="two">Heads-up</button><button id="six">Six players</button></div></div>
 <div class="grid">${names.map((n,i)=>`<button class="profile" id="r${i}">${portrait(i)}${n}<small>Lv ${i+1}</small></button>`).join('')}</div><p id="hint"></p>
 </div><div class="form panel">
 <form id="identity"><strong id="playerName">${username}</strong>
 <input hidden aria-label="New name" id="newName" maxlength="14">
 <button type="button" id="rename">Edit name</button><button hidden id="saveName">Save</button></form>
 <label for="stakes">Blinds</label><select id="stakes">${stakes.map(([name,a,b],i)=>`<option value="${i}">${name} · $${a} / $${b}</option>`).join('')}</select>
 <div class="row"><label for="buy">Buy-in</label><b id="range"></b></div><input type="number" id="buy">
 <div class="row"><button id="cash">Guest balance</button><button id="free">Practice</button></div>
 <small id="notice"></small><button id="play" class="primary">Take a seat</button></div></section></div>`;
 const field=input('newName');
 function editing(on:boolean){
  el('playerName').hidden=on;
  field.hidden=el('saveName').hidden=!on;
  el('rename').textContent=on?'Cancel':'Edit name';
  if(on){field.value=username;field.focus();field.select()}
 }
 el('rename').onclick=()=>editing(field.hidden);
 el('identity').onsubmit=event=>{
  event.preventDefault();
  const name=field.value.replace(/[^a-z0-9 _-]/gi,'').trim();
  if(!name){field.select();return}
  username=name;save('user',name);el('playerName').textContent=name;editing(false);
 };
 field.onkeydown=event=>{if(event.key==='Escape')editing(false)};
 input('stakes').value=String(table);
 function update(reset=false){
 const bb=stakes[table][2],lo=bb*20,hi=Math.min(table===4?10000000:bb*100,practice?Math.max(20000,bb*100):wallet);
 if(reset)buy=Math.min(hi,bb*100);
 input('buy').min=String(lo);input('buy').max=String(hi);
 if(document.activeElement!==input('buy'))input('buy').value=String(buy);
 el('range').textContent=lo<=hi?money(lo)+' – '+money(hi):'Minimum '+money(lo);
 el('notice').textContent=practice?'Practice only · balance unchanged':hi<lo?'Insufficient balance · try practice':'Balance saved on this device';
 input('play').disabled=!Number.isInteger(buy)||buy<lo||buy>hi;
 for(let i=0;i<10;i++)el('r'+i).classList.toggle('on',level===i+1);
 for(let [id,on] of [['two',size===2],['six',size===6],['cash',!practice],['free',practice]] as const)el(id).classList.toggle('on',on);
 el('pick').textContent=size===2?'Your opponent':'Table difficulty';
 el('hint').textContent=size===2?names[level-1]+' · Level '+level+' · '+['Beginner','Casual','Cautious','Selective','Aggressive','Calculated','Patient','Unpredictable','Analytical','Expert'][level-1]:'Five random opponents, all at level '+level+'. The portraits select difficulty.';
 }
 names.forEach((_,i)=>el('r'+i).onclick=()=>{level=i+1;update()});
 el('two').onclick=()=>{size=2;update()};el('six').onclick=()=>{size=6;update()};
 el('cash').onclick=()=>{practice=false;update(true)};el('free').onclick=()=>{practice=true;update(true)};
 input('stakes').onchange=()=>{table=+input('stakes').value;update(true)};
 input('buy').oninput=()=>{buy=+input('buy').value;update()};
 el('play').onclick=()=>{

 if(!e.start(size,stakes[table][1],stakes[table][2],buy,level,crypto.getRandomValues(new Uint32Array(1))[0]))return;
 if(!practice)wallet-=buy;
 el('wallet').textContent=practice?'Practice':'Reserve '+money(wallet);
 render(-1);
 };
 update(true)
}
const seat=(i:number)=>s.subarray(19+i*12,31+i*12);
const nameOf=(i:number)=>i?names[seat(i)[10]]:username;
function card(id:number,glow=false,fresh=false){
 const suit=Math.floor(id/13),rank='23456789TJQKA'[id%13];
 return `<div class="card ${id<0?'back':suit===1||suit===3?'red':''} ${glow?'win':''} ${fresh?'fresh':''}">${id<0?'♠':'<i>'+(rank==='T'?'10':rank)+'</i>'+'♠♦♣♥'[suit]}</div>`;
}
let timer:number;
function render(old:number){
 clearTimeout(timer);
 const end=!!s[10],show=!!s[11],actor=s[5],indices=Array.from({length:size},(_,i)=>i);
 const won=indices.filter(i=>seat(i)[7]>0),winMask=won.reduce((m,i)=>m|seat(i)[9],0);
 if(!practice)save('wallet',String(wallet+seat(0)[0]));
 if(old<s[7]){effect('deal')}
 if(end&&seat(0)[7]) effect('win');
 function hole(i:number){
 const p=seat(i),visible=i===0||show&&!p[3];
 if(!p[2]&&p[3])return '';
 return '<div class="cards '+(i?'mini':'')+'">'+[0,1].map(j=>card(visible?p[5+j]:-1,!!(p[7]&&(p[9]&(1<<j))),old<0||!!(i&&show))).join('')+'</div>';
 }
 const status=end?won.map(i=>nameOf(i)+' +'+money(seat(i)[7])).join(' · '):actor===0?'Your turn':nameOf(actor)+' is thinking';
 const pos=size===2?[[50,13]]:[[15,65],[18,26],[50,13],[82,26],[85,65]];
 const cls=(i:number)=>seat(i)[3]?'fold':seat(i)[7]?'won':actor===i?'active':'';
 const entries=indices.map(i=>{
 const p=seat(i);
 const info=p[3]?p[2]||p[0]?'Folded':'Out':show?ranks[p[8]>>20]:end?'Won by fold':!p[0]?'All in':(['','Fold','Check','Call','Bet'][p[11]]||'')+(p[1]?' '+money(p[1]):'');
 return `<div class="entry ${cls(i)}">${i?portrait(p[10]):'<div class="me">♠</div>'}<div><div class="line">${nameOf(i)}${i===s[4]?' Ⓓ':''}<b>${money(p[0])}</b></div><span>${info}${p[7]?' · +'+money(p[7]):''}</span></div></div>`;
 }).join('');
 app.innerHTML=`<main><div id="desk"><div><div class="surface">
 <div class="felt"></div>
 ${pos.map(([x,y],k)=>`<div style="left:${x}%;top:${y}%" class="pos seat ${cls(k+1)}">${portrait(seat(k+1)[10])}<small>${nameOf(k+1)}</small>${hole(k+1)}</div>`).join('')}
 <div class="pos pot"><img alt="" src="${chip}">${end?'Paid':'Pot'} ${money(s[12])}</div>
 <div class="pos board cards">${Array.from({length:s[7]},(_,j)=>card(s[14+j],!!(winMask&(4<<j)),j>=old)).join('')}</div>
 <div class="pos status ${end?'result':''}" role="status">${won.length>1?'Payouts shown by player':status}</div>
 <div class="pos hand ${cls(0)}">${hole(0)}</div></div>
 <div class="actions" id="actions"></div></div>
 <aside class="panel"><div class="line"><small>Hand ${s[6]}</small><b>${end?'Result':s[7]===0?'Pre-flop':s[7]===3?'Flop':s[7]===4?'Turn':'River'}</b></div><hr><div id="players">${entries}</div><hr><div class="line"><span>${money(s[1])} / ${money(s[2])}</span><small>Level ${level}</small></div></aside></div>
 <footer><span>${stakes[table][0]} · ${size===2?'Heads-up':'Six players'}</span><span>Leave between hands</span></footer></main>`;
 const bar=el('actions');
 if(end){
 const again=seat(0)[0]&&indices.slice(1).some(i=>seat(i)[0]);
 bar.innerHTML='<button id="leave">Leave table</button>'+(again?'<button id="next" class="primary">Next hand</button>':seat(0)[0]?'Table won':'Out of chips');
 el('leave').onclick=()=>{if(!practice)wallet+=seat(0)[0];lobby()};
 if(again)el('next').onclick=()=>{if(e.deal())render(-1)};
 }else if(actor){
 bar.textContent=status+'…';timer=window.setTimeout(()=>{const old=s[7];e.bot();effect(seat(actor)[3]?'fold':seat(actor)[11]===2?'check':'chips');render(old)},580);
 }else{
 const call=Math.min(s[8]-seat(0)[1],seat(0)[0]),lo=e.minimum(),hi=e.maximum();
 bar.innerHTML='<button id="fold" class="danger">Fold</button><button id="call">'+(call?'Call '+money(call):'Check')+'</button>'+(hi?`<input aria-label="Raise slider" type="range" min="${lo}" max="${hi}" value="${lo}" id="slide"><input aria-label="Bet total" type="number" min="${lo}" max="${hi}" value="${lo}" id="amount"><button id="raise" class="primary">${s[8]?'Raise to':'Bet'}</button><button id="all">All in</button>`:'');
 function act(target:number){const old=s[7];if(e.act(target)){effect(target<0?'fold':target||call?'chips':'check');render(old)}}
 el('fold').onclick=()=>act(-1);el('call').onclick=()=>act(0);
 if(hi){input('slide').oninput=()=>{input('amount').value=input('slide').value;input('raise').disabled=false};
 input('amount').oninput=()=>{const v=+input('amount').value;input('slide').value=String(v);input('raise').disabled=!(Number.isInteger(v)&&v>=lo&&v<=hi)};
 el('raise').onclick=()=>act(+input('amount').value);el('all').onclick=()=>act(hi)}
 }
}
welcome();
if(sound)enableAudio();
if(window.ResizeObserver){
 const fit=()=>{
  const page=app.firstElementChild as HTMLElement;
  page.style.zoom='1';
  page.style.zoom=String(Math.min(1,app.clientHeight/page.offsetHeight,app.clientWidth/page.scrollWidth));
 };
 new ResizeObserver(fit).observe(app);
 new MutationObserver(fit).observe(app,{childList:true,subtree:true});
 document.addEventListener('pointerdown',event=>{
  if(sound&&event.target!==el('sound')){
   if(!ctx||ctx.state!=='running')enableAudio();
   if((event.target as Element).closest('button'))effect('click');
  }
 });
}
