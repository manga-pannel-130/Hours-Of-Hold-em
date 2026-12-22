from pathlib import Path
import subprocess,math,random
from PIL import Image
random.seed(23)
ink='#371f13';gold='#efb94e';cream='#fff0c5';red='#bd4024'
def save(name,w,h,s):
 p=Path('svg',name+'.svg'); q=Path('png',name+'.png')
 for f in p,q:f.parent.mkdir(exist_ok=True,parents=True)
 p.write_text(f'<svg xmlns="http://www.w3.org/2000/svg" width="{w}" height="{h}" viewBox="0 0 {w} {h}" stroke-linejoin="round" stroke-linecap="round">{s}</svg>')
 subprocess.run(['rsvg-convert',p,'-o',q],check=True)
def path(d,c,st='none',n=0):return f'<path d="{d}" fill="{c}" stroke="{st}" stroke-width="{n}"/>'
def group(x,y,s,k=1,a=0):return f'<g transform="translate({x} {y}) rotate({a}) scale({k})">{s}</g>'
def oval(x,y,w,h,c,st='none',n=0):return f'<ellipse cx="{x}" cy="{y}" rx="{w}" ry="{h}" fill="{c}" stroke="{st}" stroke-width="{n}"/>'
def rect(x,y,w,h,r,c,st,n):return f'<rect x="{x}" y="{y}" width="{w}" height="{h}" rx="{r}" fill="{c}" stroke="{st}" stroke-width="{n}"/>'
def label(x,y,t,n,c):return f'<text x="{x}" y="{y}" text-anchor="middle" font-family="Liberation Serif" font-weight="bold" font-size="{n}" fill="{c}">{t}</text>'
D='M0 -48 L38 0 0 48 -38 0Z'
H='M0 43 C-12 27 -48 6 -46 -20 Q-40 -61 0 -31 Q38 -61 46 -20 C51 3 14 28 0 43Z'
S='M0 -47 C-9 -35 -48 -14 -45 8 Q-40 43 -6 22 L-17 44 H17 L6 22 Q39 44 45 8 C48 -13 12 -34 0 -47Z'
C='M-7 24 A23 23 0 1 1 -19 -12 A24 24 0 1 1 19 -12 A23 23 0 1 1 7 24 L18 45 H-18Z'
def ring(y,w,h,c,st='none',n=0):
 pts=[]
 for i in range(240):
  a=i*math.pi/120; r=1+.004*math.sin(7*a)+.002*math.cos(13*a)
  pts.append(f'{800+w*r*math.cos(a):.1f} {y+h*r*math.sin(a):.1f}')
 return path('M'+' '.join(pts)+'Z',c,st,n)
t=''
for x,y,a in [(201,480,9),(1399,480,-9),(420,646,6),(1180,646,-6)]:
 leg=path('M-66 0 H66 L42 154 Q70 184 44 204 L51 256 Q0 284 -51 256 L-44 204 Q-70 180 -42 154Z','#683708',ink,11)
 leg+=path('M-32 62 L-24 147 M-30 224 L-31 244','none','#a25a17',12)+oval(0,178,50,18,gold,ink,7)
 t+=group(x,y,leg,1,a)
for args in [(462,767,356,'#603006',ink,13),(438,770,355,'#ad5b15',ink,8),(415,772,361,'#673505',ink,12),(391,773,361,'#914a10',ink,11),(390,751,342,'none','#c97923',9),(390,688,291,'#492404',ink,9),(395,677,280,'#385405',gold,7),(408,665,264,'#507504'),(404,602,218,'none','#b4af45',4)]:t+=ring(*args)
for i in range(32):
 a=i*math.pi/16
 t+=group(round(800+720*math.cos(a)),round(390+317*math.sin(a)),path(D,gold,ink,6),.39,90+i*11.25)
for i in range(850):
 x=random.randrange(-650,651);y=random.randrange(-250,251)
 if (x/650)**2+(y/250)**2<.97:t+=path(f'M{800+x} {406+y}l4 -1','none',random.choice(['#62830f','#466909']),2)
save('table',1600,940,t)
def base(c):return rect(4,4,232,328,21,c,ink,8)
b=base(gold)+rect(14,14,212,308,14,'#46680c',ink,5)
for y in range(48,300,40):
 for x in range(40,201,40):b+=group(x,y,path(D,'none','#91a139',5),.42)
b+=oval(120,168,80,101,ink,gold,5)+oval(120,168,68,88,'#80400d',gold,3)
for a in (0,180):b+=group(120,168,group(0,-37,path(S,cream),.73),1,a)
b+=group(120,168,path(D,gold),.28)
save('back',240,336,b)
patterns=['','c','tb','tcb','LT RT LB RB','LT RT c LB RB','LT RT LM RM LB RB','LT RT LM RM LB RB u','LT RT LM RM LB RB u d','LT RT LA RA LZ RZ LB RB c','LT RT LA RA LZ RZ LB RB u d']
for suit,d,color in [('Spade',S,ink),('Diamond',D,red),('Club',C,ink),('Heart',H,red)]:
 pip=path(d,color)
 for v in range(2,15):
  rank={11:'J',12:'Q',13:'K',14:'A'}.get(v,str(v))
  corner=label(35,56,rank,42 if v==10 else 54,color)+group(35,82,pip,.36)
  s=base(cream)+rect(13,13,214,310,14,'none','#dcad58',2)+corner+group(240,336,corner,1,180)
  if v<=10:
   for pos in (list(patterns[v]) if v<4 else patterns[v].split()):
    x={'L':82,'R':158}.get(pos[0],120)
    y=dict(t=71,b=265,c=168,T=71,B=265,M=168,A=136,Z=200,u=103 if v==10 else 120,d=233 if v==10 else 216)[pos[-1]]
    s+=group(x,y,pip,.44 if v>=7 else .51,180 if y>168 else 0)
  else:
   s+=oval(120,168,67,102,'#f7d98b','#a16a24',4)+oval(120,168,58,92,cream,gold,3)
   if v==14:s+=group(120,168,pip,1.21)+group(120,170,path(D,gold),.35)
   else:
    crown={11:'M-45 0 Q-66 -63 11 -45 L45 -28 L21 0Z',12:'M-37 0 L-47 -43 L-20 -24 L0 -59 L20 -24 L47 -43 L37 0Z',13:'M-40 0 L-46 -57 L-23 -34 L0 -66 L23 -34 L46 -57 L40 0Z'}[v]
    s+=group(120,146,path(crown,gold if v!=11 else '#577506',ink,5)+rect(-39,-8,78,16,6,gold,ink,5)+group(0,-22,pip,.25))
    s+=group(120,202,pip,.86)
  save(f'{suit}_{v}',240,336,s)
def load(n):return Image.open('png/'+n+'.png').convert('RGBA')
preview=Image.new('RGBA',(1600,1370),'#f4dfb5')
preview.alpha_composite(load('table'))
for i,n in enumerate(['Spade_14','Heart_13','Diamond_12','Club_11','Heart_10','back']):
 card=load(n);preview.alpha_composite(card,(35+i*258,978))
 if i<5:preview.alpha_composite(card.resize((144,202),Image.Resampling.LANCZOS),(398+i*165,305))
preview.save('preview.png')
