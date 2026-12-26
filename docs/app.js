(()=>{
'use strict';
const canvas=document.querySelector('#world'),ctx=canvas.getContext('2d'),ui=id=>document.getElementById(id);
const WORLD={w:1900,h:1300},player={x:320,y:360,r:12,speed:205,name:'Mithun',energy:82,happy:76,health:97,cash:2500,food:2,hunger:24,lastShiftDay:0,target:null};
const buildings=[
{id:'home',name:'MITHUN FAMILY HOME',x:115,y:100,w:210,h:145,type:'home',color:'#b77f61',door:{x:220,y:245}},
{id:'home2',name:'SHARMA FAMILY HOME',x:520,y:95,w:205,h:140,type:'home',color:'#c18b6b',door:{x:620,y:235}},
{id:'home3',name:'FERNANDES FAMILY HOME',x:1320,y:105,w:210,h:145,type:'home',color:'#b48c72',door:{x:1420,y:250}},
{id:'market',name:'CORNER MARKET',x:1000,y:105,w:205,h:145,type:'shop',color:'#c8a968',door:{x:1055,y:250}},
{id:'office',name:'CIVIC OFFICE',x:1450,y:790,w:220,h:155,type:'work',color:'#7895a1',door:{x:1505,y:790}},
{id:'cafe',name:'SUNRISE CAFE',x:820,y:780,w:180,h:130,type:'shop',color:'#a77d67',door:{x:870,y:780}},
{id:'school',name:'COMMUNITY SCHOOL',x:160,y:830,w:230,h:150,type:'work',color:'#d0b779',door:{x:275,y:830}},
{id:'park',name:'CENTRAL PARK',x:700,y:390,w:390,h:270,type:'park',color:'#397a50',door:{x:895,y:660}}
];
const roads=[{x:0,y:300,w:1900,h:90},{x:0,y:700,w:1900,h:86},{x:420,y:0,w:90,h:1300},{x:1240,y:0,w:90,h:1300}];
const households=[
{home:'home',surname:'Kumar',members:['Mithun','Lakshmi','Arun'],income:'Middle income'},
{home:'home2',surname:'Sharma',members:['Aarav','Anaya','Dev'],income:'Working family'},
{home:'home3',surname:'Fernandes',members:['Meera','Rohan'],income:'Comfortable'}
];
const citizens=[
{name:'Lakshmi',x:250,y:265,color:'#d5a1bd',job:'Parent · Homemaker',home:'home',dest:'home',family:'Kumar',age:43,mood:'Caring'},
{name:'Arun',x:275,y:265,color:'#d7aa78',job:'Parent · Shop assistant',home:'home',dest:'market',family:'Kumar',age:46,mood:'Focused'},
{name:'Aarav',x:655,y:265,color:'#e4bd78',job:'Student',home:'home2',dest:'school',family:'Sharma',age:17,mood:'Curious'},
{name:'Anaya',x:690,y:265,color:'#d9a1bf',job:'Market owner',home:'home2',dest:'market',family:'Sharma',age:39,mood:'Cheerful'},
{name:'Dev',x:570,y:265,color:'#91b9df',job:'Office worker',home:'home2',dest:'office',family:'Sharma',age:42,mood:'Busy'},
{name:'Meera',x:1460,y:280,color:'#c6a6e8',job:'Teacher',home:'home3',dest:'school',family:'Fernandes',age:35,mood:'Friendly'},
{name:'Rohan',x:1500,y:280,color:'#91b9df',job:'Designer',home:'home3',dest:'office',family:'Fernandes',age:31,mood:'Thoughtful'},
{name:'Kabir',x:1120,y:600,color:'#d9957c',job:'Driver',home:'home2',dest:'park',family:'Sharma',age:28,mood:'Relaxed'}
];
let time=8*60,day=1,keys={},last=performance.now(),camera={x:0,y:0},selected=null,toastTimer=0,saveTimer=0;
const cars=[{x:40,y:342,v:85,color:'#d3bc78',lane:0},{x:850,y:745,v:-68,color:'#7fa9c6',lane:1},{x:800,y:342,v:105,color:'#bb8073',lane:0},{x:1700,y:745,v:-78,color:'#9ebc91',lane:1}];
function notify(t){ui('log').textContent=t;ui('toast').textContent=t;ui('toast').style.opacity=1;clearTimeout(toastTimer);toastTimer=setTimeout(()=>ui('toast').style.opacity=0,2100)}
function nearestPlace(id){return buildings.find(b=>b.id===id)}
function setTarget(x,y,label){player.target={x,y,label};notify(label+' — on the way.')}
function visit(id){let b=nearestPlace(id);if(b)setTarget(b.door.x,b.door.y,'Going to '+b.name)}
function resize(){let r=canvas.getBoundingClientRect(),d=Math.min(devicePixelRatio||1,2);canvas.width=Math.max(1,Math.floor(r.width*d));canvas.height=Math.max(1,Math.floor(r.height*d));ctx.setTransform(d,0,0,d,0,0)}
new ResizeObserver(resize).observe(canvas);resize();
function drawTree(x,y,s=1){ctx.fillStyle='#254b35';ctx.beginPath();ctx.arc(x,y+7*s,14*s,0,7);ctx.fill();ctx.fillStyle='#57915e';ctx.beginPath();ctx.arc(x,y,13*s,0,7);ctx.fill()}
function drawBuilding(b){ctx.fillStyle='#1b3028';ctx.fillRect(b.x+5,b.y+8,b.w,b.h);ctx.fillStyle=b.color;ctx.fillRect(b.x,b.y,b.w,b.h);ctx.fillStyle='#344c4b';for(let i=0;i<3;i++){ctx.fillRect(b.x+18+i*55,b.y+25,32,29);ctx.fillRect(b.x+18+i*55,b.y+b.h-54,32,29)}ctx.fillStyle='#4d382d';ctx.fillRect(b.door.x-12,b.door.y-35,24,35);ctx.fillStyle='#f6e8c9';ctx.font='bold 14px system-ui';ctx.textAlign='center';ctx.fillText(b.name,b.x+b.w/2,b.y-10)}
function drawHuman(p,isPlayer=false){ctx.fillStyle='#14251d88';ctx.beginPath();ctx.ellipse(p.x,p.y+11,12,5,0,0,7);ctx.fill();ctx.fillStyle='#e9c5a1';ctx.beginPath();ctx.arc(p.x,p.y-9,7,0,7);ctx.fill();ctx.fillStyle=p.color||'#91d9ae';ctx.fillRect(p.x-7,p.y-1,14,18);ctx.fillStyle='#e7ece6';ctx.fillRect(p.x-6,p.y+16,5,9);ctx.fillRect(p.x+1,p.y+16,5,9);if(isPlayer){ctx.strokeStyle='#b4f0ca';ctx.lineWidth=2;ctx.beginPath();ctx.arc(p.x,p.y+2,18,0,7);ctx.stroke()}ctx.fillStyle='#fff';ctx.font='11px system-ui';ctx.textAlign='center';ctx.fillText(p.name,p.x,p.y+39)}
function drawCar(car){ctx.fillStyle='#26332f';ctx.fillRect(car.x-23,car.y-10,46,20);ctx.fillStyle=car.color;ctx.fillRect(car.x-20,car.y-9,40,17);ctx.fillStyle='#c9e4e6';ctx.fillRect(car.x-9,car.y-7,15,7);ctx.fillStyle='#1b2421';ctx.fillRect(car.x-14,car.y+7,8,5);ctx.fillRect(car.x+8,car.y+7,8,5)}
function render(){let w=canvas.clientWidth,h=canvas.clientHeight;ctx.clearRect(0,0,w,h);ctx.save();ctx.translate(-camera.x,-camera.y);
ctx.fillStyle='#376347';ctx.fillRect(0,0,WORLD.w,WORLD.h);for(let x=20;x<WORLD.w;x+=65)for(let y=20;y<WORLD.h;y+=65){ctx.fillStyle='#ffffff0b';ctx.fillRect(x,y,2,2)}
ctx.fillStyle='#4a504b';roads.forEach(r=>ctx.fillRect(r.x,r.y,r.w,r.h));ctx.strokeStyle='#d7cf9a';ctx.lineWidth=3;ctx.setLineDash([24,19]);roads.forEach(r=>{ctx.beginPath();if(r.w>r.h){ctx.moveTo(r.x,r.y+r.h/2);ctx.lineTo(r.x+r.w,r.y+r.h/2)}else{ctx.moveTo(r.x+r.w/2,r.y);ctx.lineTo(r.x+r.w/2,r.y+r.h)}ctx.stroke()});ctx.setLineDash([]);
for(let i=0;i<18;i++)drawTree(740+(i%6)*60,430+Math.floor(i/6)*72,.9);
buildings.forEach(drawBuilding);cars.forEach(drawCar);citizens.forEach(p=>drawHuman(p));drawHuman(player,true);
ctx.restore();
let hour=Math.floor(time/60)%24,night=hour<6||hour>=19,fade=night?.40:hour<8||hour>17?.16:0;if(fade){ctx.fillStyle='rgba(8,18,48,'+fade+')';ctx.fillRect(0,0,w,h)}
}
function updateUI(){let hr=Math.floor(time/60)%24,mn=Math.floor(time%60);ui('clock').textContent='DAY '+String(day).padStart(2,'0')+' · '+String(hr).padStart(2,'0')+':'+String(mn).padStart(2,'0');ui('cash').textContent='₹'+player.cash.toLocaleString('en-IN');ui('weather').textContent=hr<6||hr>=19?'🌙':'☀️';['energy','happy','health'].forEach((k,i)=>ui(k).style.width=[player.energy,player.happy,player.health][i]+'%');ui('who').textContent=selected?selected.name:player.name;ui('desc').textContent=selected?selected.job+' · '+selected.mood+' · '+selected.family+' family · Bond '+Math.round(selected.relationship||20):'Resident · Food '+player.food+' · Hunger '+Math.round(player.hunger)+' · '+(player.target?'Travelling':'Neighbourhood') }
function chooseSocial(){let p=citizens.reduce((a,b)=>Math.hypot(a.x-player.x,a.y-player.y)<Math.hypot(b.x-player.x,b.y-player.y)?a:b);setTarget(p.x+25,p.y,'Going to talk with '+p.name);selected=p}
function talk(p){selected=p;p.relationship=Math.min(100,(p.relationship||20)+8);player.happy=Math.min(100,player.happy+6);p.mood='Happy';notify('You talked with '+p.name+'. Friendship +8. Happiness +6.');updateUI()}
function interact(p){selected=p;const d=Math.hypot(p.x-player.x,p.y-player.y);if(d<60)talk(p);else setTarget(p.x+25,p.y,'Going to talk with '+p.name);updateUI()}
canvas.addEventListener('pointerdown',e=>{let r=canvas.getBoundingClientRect(),sx=e.clientX-r.left,sy=e.clientY-r.top,x=sx+camera.x,y=sy+camera.y;let p=citizens.find(q=>Math.hypot(q.x-x,q.y-y)<27);if(p)interact(p);else setTarget(x,y,'Exploring')});
document.querySelectorAll('[data-go]').forEach(b=>b.onclick=()=>visit(b.dataset.go));ui('social').onclick=chooseSocial;ui('meal').onclick=()=>{if(player.food>0){player.food--;player.hunger=Math.max(0,player.hunger-35);player.health=Math.min(100,player.health+1);notify('You ate a meal. Hunger reduced. Meals left: '+player.food)}else notify('You have no food. Visit the market first.');updateUI()};ui('buy').onclick=()=>visit('market');ui('shift').onclick=()=>visit('office');
ui('rest').onclick=()=>{player.energy=Math.min(100,player.energy+27);player.health=Math.min(100,player.health+2);notify('You took a break. Energy restored.');updateUI()};ui('buy').onclick=()=>visit('market');ui('shift').onclick=()=>visit('office');
function save(){let data={player:{x:player.x,y:player.y,energy:player.energy,happy:player.happy,health:player.health,cash:player.cash,food:player.food,hunger:player.hunger,lastShiftDay:player.lastShiftDay},time,day,citizens:citizens.map(p=>({x:p.x,y:p.y,mood:p.mood,relationship:p.relationship}))};localStorage.setItem('virtualWorldSaveV2',JSON.stringify(data));notify('World saved on this device.')}
function load(){let raw=localStorage.getItem('virtualWorldSaveV2');if(!raw){notify('No saved world on this device yet.');return}try{let d=JSON.parse(raw);Object.assign(player,d.player);time=d.time;day=d.day;d.citizens.forEach((p,i)=>{if(citizens[i])Object.assign(citizens[i],p)});player.target=null;notify('Your saved neighbourhood is back.');updateUI()}catch(e){notify('Save could not be loaded.')}}
ui('save').onclick=save;ui('load').onclick=load;
window.addEventListener('keydown',e=>{keys[e.key.toLowerCase()]=true;if(['arrowup','arrowdown','arrowleft','arrowright',' '].includes(e.key.toLowerCase()))e.preventDefault()});window.addEventListener('keyup',e=>keys[e.key.toLowerCase()]=false);
const pad=ui('pad'),stick=ui('stick');let padOn=false;pad.addEventListener('pointerdown',e=>{padOn=true;pad.setPointerCapture(e.pointerId)});pad.addEventListener('pointermove',e=>{if(!padOn)return;let r=pad.getBoundingClientRect(),x=e.clientX-r.left-58,y=e.clientY-r.top-58,d=Math.hypot(x,y),k=Math.min(35,d)/(d||1);stick.style.left=36+x*k+'px';stick.style.top=36+y*k+'px';keys.d=x>12;keys.a=x< -12;keys.s=y>12;keys.w=y< -12});function release(){padOn=false;stick.style.left='36px';stick.style.top='36px';keys.w=keys.a=keys.s=keys.d=false}pad.addEventListener('pointerup',release);pad.addEventListener('pointercancel',release);
function arrive(){const label=player.target?player.target.label:'';player.target=null;if(label.includes('CORNER MARKET')){if(player.cash>=180){player.cash-=180;player.food+=5;notify('Bought 5 meals for ₹180. Food: '+player.food)}else notify('Not enough money to buy groceries.')}else if(label.includes('CIVIC OFFICE')){if(player.lastShiftDay===day)notify('You already worked today.');else{player.cash+=450;player.lastShiftDay=day;player.energy=Math.max(0,player.energy-12);notify('Work shift complete. Salary +₹450.')}}else if(label.includes('talk with ')){const p=citizens.find(c=>label.includes(c.name));if(p)talk(p)}else notify(label+' — arrived.')}
function frame(now){let dt=Math.min(.04,(now-last)/1000);last=now;let dx=(keys.d||keys.arrowright?1:0)-(keys.a||keys.arrowleft?1:0),dy=(keys.s||keys.arrowdown?1:0)-(keys.w||keys.arrowup?1:0);
if(player.target){dx=player.target.x-player.x;dy=player.target.y-player.y;let dist=Math.hypot(dx,dy);if(dist<8){arrive();player.energy=Math.max(0,player.energy-1.5);player.happy=Math.min(100,player.happy+1)}else{dx/=dist;dy/=dist}}
let mag=Math.hypot(dx,dy);if(mag){player.x=Math.max(12,Math.min(WORLD.w-12,player.x+dx/mag*player.speed*dt));player.y=Math.max(12,Math.min(WORLD.h-12,player.y+dy/mag*player.speed*dt));if(!player.target)player.energy=Math.max(0,player.energy-dt*.16)}
time+=dt*2.5;player.hunger=Math.min(100,player.hunger+dt*.10);if(time>=1440){time-=1440;day++;player.lastShiftDay=0}
citizens.forEach((p,i)=>{let dest=nearestPlace(p.dest),hour=Math.floor(time/60)%24;if(dest){let shouldWork=hour>=8&&hour<17&&p.dest!=='park';let homeDoor=nearestPlace(p.home).door;let base=shouldWork?dest.door:homeDoor;let target={x:base.x+(i%3-1)*19,y:base.y+Math.floor(i%3)*5};let d=Math.hypot(target.x-p.x,target.y-p.y);if(d>10){p.x+=(target.x-p.x)/d*dt*22;p.y+=(target.y-p.y)/d*dt*22}else{p.x+=Math.cos(now/1300+i)*dt*4;p.y+=Math.sin(now/1400+i)*dt*4}}else{p.x+=Math.cos(now/1300+i)*dt*12;p.y+=Math.sin(now/1400+i)*dt*12}});
cars.forEach(car=>{car.x+=car.v*dt;if(car.x>WORLD.w+35)car.x=-35;if(car.x< -35)car.x=WORLD.w+35});
let vw=canvas.clientWidth,vh=canvas.clientHeight;camera.x=Math.max(0,Math.min(WORLD.w-vw,player.x-vw/2));camera.y=Math.max(0,Math.min(WORLD.h-vh,player.y-vh/2));
saveTimer+=dt;if(saveTimer>25){saveTimer=0;let d={player:{x:player.x,y:player.y,energy:player.energy,happy:player.happy,health:player.health,cash:player.cash,food:player.food,hunger:player.hunger,lastShiftDay:player.lastShiftDay},time,day,citizens:citizens.map(p=>({x:p.x,y:p.y,mood:p.mood,relationship:p.relationship}))};localStorage.setItem('virtualWorldAutoSave',JSON.stringify(d))}
updateUI();render();requestAnimationFrame(frame)}
const auto=localStorage.getItem('virtualWorldAutoSave');if(auto&&!localStorage.getItem('virtualWorldSaveV2')){try{let d=JSON.parse(auto);Object.assign(player,d.player);time=d.time;day=d.day}catch(e){}}
updateUI();requestAnimationFrame(frame);
})();