const fs=require('fs'),assert=require('assert'),vm=require('vm');
const script=fs.readFileSync('HoursOfHoldem.html','utf8').split('<script>')[1].split('</script>')[0];
const elements={},storage=new Map(),queue=[];
function register(id,value=''){
 elements[id]={value,classList:{toggle(){}},set innerHTML(html){this.html=html;for(const match of html.matchAll(/<[^>]* id="([^"]+)"[^>]*>/g))register(match[1],match[0].match(/value="([^"]*)"/)?.[1])}}
}
for(const id of ['app','sound','wallet'])register(id);
const ctx=vm.createContext({atob,crypto,document:{getElementById:id=>elements[id]},localStorage:{setItem:(k,v)=>storage.set(k,v),getItem:k=>storage.get(k)},window:{setTimeout:cb=>queue.push(cb)},clearTimeout(){}});
vm.runInContext(script,ctx);
const read=expr=>vm.runInContext(expr,ctx);
elements.name.value='River';elements.welcome.onsubmit({preventDefault(){}});assert.equal(storage.get('hours.user'),'River');
elements.newName.value='Ace';elements.identity.onsubmit({preventDefault(){}});assert.equal(storage.get('hours.user'),'Ace');assert.equal(elements.playerName.textContent,'Ace');
for(const mode of ['two','six']){
 elements[mode].onclick();elements.r9.onclick();elements.play.onclick();
 assert.equal(read('size'),mode==='two'?2:6);
 for(let step=0;step<100&&!read('s[10]');step++){
 if(queue.length)queue.shift()();else elements.call.onclick();
 }
 assert(read('s[10]'));assert(elements.app.html.includes('Paid'));
 elements.leave.onclick();assert.equal(+storage.get('hours.wallet'),read('wallet'));
 console.log(mode,'completed',read('wallet'));
}
