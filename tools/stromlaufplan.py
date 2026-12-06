import sys
W,H=1240,1100
o=[]
def a(s): o.append(s)
RED='#d62828'; ORG='#e67e00'; BLK='#222'; GRN='#2a9d3f'; PUR='#7b3fbf'; BLU='#1f6fd1'; NEW='#0a8f5a'
def line(pts,c=BLK,w=2,dash=None):
    d=' '.join(f'{x},{y}' for x,y in pts)
    ds=f' stroke-dasharray="{dash}"' if dash else ''
    a(f'<polyline points="{d}" fill="none" stroke="{c}" stroke-width="{w}" stroke-linejoin="round"{ds}/>')
def dot(x,y,c=BLK): a(f'<circle cx="{x}" cy="{y}" r="4" fill="{c}"/>')
def text(x,y,t,size=13,anchor='start',weight='normal',c=BLK,style=''):
    t=t.replace('&','&amp;').replace('<','&lt;')
    a(f'<text x="{x}" y="{y}" font-size="{size}" text-anchor="{anchor}" font-weight="{weight}" fill="{c}" {style}>{t}</text>')
def box(x,y,w,h,title,sub=None,fill='#f7f7f7'):
    a(f'<rect x="{x}" y="{y}" width="{w}" height="{h}" rx="6" fill="{fill}" stroke="{BLK}" stroke-width="2"/>')
    text(x+w/2,y+22,title,15,'middle','bold')
    if sub: text(x+w/2,y+40,sub,12,'middle',c='#555')
def gnd(x,y,c=BLK):
    line([(x,y),(x,y+12)],c)
    for i,wd in enumerate((14,9,4)): line([(x-wd,y+12+i*5),(x+wd,y+12+i*5)],c)
def label(x,y,t,c,side='left'):
    w=len(t)*7.4+14
    if side=='left':
        a(f'<path d="M{x},{y} l-8,-10 h-{w} v20 h{w} z" fill="#fff" stroke="{c}" stroke-width="1.8"/>'); text(x-8-w/2,y+4.5,t,12,'middle','bold',c)
    else:
        a(f'<path d="M{x},{y} l8,-10 h{w} v20 h-{w} z" fill="#fff" stroke="{c}" stroke-width="1.8"/>'); text(x+8+w/2,y+4.5,t,12,'middle','bold',c)
def resV(x,y1,y2,name,val,c=BLK,side='right',lc=None):
    m=(y1+y2)/2; lc=lc or BLK
    line([(x,y1),(x,m-22)],c); line([(x,m+22),(x,y2)],c)
    a(f'<rect x="{x-8}" y="{m-22}" width="16" height="44" fill="#fff" stroke="{c}" stroke-width="2"/>')
    if side=='right': text(x+13,m-2,name,12,c=lc); text(x+13,m+13,val,12,c=lc)
    else: text(x-13,m-2,name,12,'end',c=lc); text(x-13,m+13,val,12,'end',c=lc)
def capV(x,y1,y2,name,val,c=BLK,side='left',polar=False,lc=None):
    m=(y1+y2)/2; lc=lc or c
    line([(x,y1),(x,m-4)],c); line([(x,m+4),(x,y2)],c)
    a(f'<line x1="{x-12}" y1="{m-4}" x2="{x+12}" y2="{m-4}" stroke="{c}" stroke-width="2.6"/>')
    if polar:
        a(f'<path d="M{x-12},{m+7} Q{x},{m+1} {x+12},{m+7}" fill="none" stroke="{c}" stroke-width="2.6"/>'); text(x+17,m-6,'+',11,'middle',c=c)
    else:
        a(f'<line x1="{x-12}" y1="{m+4}" x2="{x+12}" y2="{m+4}" stroke="{c}" stroke-width="2.6"/>')
    if side=='left': text(x-16,m-2,name,12,'end',c=lc); text(x-16,m+13,val,12,'end',c=lc)
    else: text(x+16,m-2,name,12,c=lc); text(x+16,m+13,val,12,c=lc)
def pin(x,y,name,side,c=BLK):
    if side=='l': text(x+8,y+4.5,name,12.5,'start',c=c)
    else: text(x-8,y+4.5,name,12.5,'end',c=c)

a(f'<svg xmlns="http://www.w3.org/2000/svg" width="{W}" height="{H}" viewBox="0 0 {W} {H}" font-family="Helvetica, Arial, sans-serif">')
a(f'<rect width="{W}" height="{H}" fill="#fff"/>')
text(30,42,'ESP32-WebRadio – Stromlaufplan',24,'start','bold')
text(30,66,'Stand 06.12.2026 · mit Entstörmaßnahmen · Software: ESPwebRadio (ESP32 DevKit / WROOM-32, interner DAC)',13,c='#555')

# ---------------- ESP32 ----------------
EX,EY,EW,EH=600,130,190,450
box(EX,EY,EW,EH,'ESP32 DevKit','WROOM-32',fill='#eef3fb')
for n,y,t in (('5V',180,'5V'),('GND',220,'GND'),('GPIO26',300,'GPIO26  (DAC L)'),('GPIO25',340,'GPIO25  (DAC R)')): pin(EX,y,t,'l')
for n,y in (('3V3',180),('SDA  GPIO21',240),('SCL  GPIO22',280),('CLK  GPIO32',380),('DT  GPIO33',420),('SW  GPIO27',460),('GND',530)):
    pin(EX+EW,y,n,'r',NEW if 'GPIO27' in n else BLK)

line([(EX,180),(520,180)],RED); label(520,180,'+5V geschaltet',RED)
dot(560,180,RED); capV(560,180,222,'C1','1000 µF',BLK,'left',True)
gnd(560,222)
line([(EX,220),(585,220)]); gnd(585,220)

# ---------------- Audio: divider + low pass, audio ground rail ----------------
RAIL=585
# L channel
line([(EX,300),(380,300),(380,330)],PUR)
resV(380,330,420,'R1','22 kΩ',PUR,'left')
line([(380,420),(380,450)],PUR); dot(380,450,PUR)
resV(380,450,RAIL,'R3','4,7 kΩ',PUR,'left')
line([(380,450),(290,450)],PUR); dot(290,450,PUR)
capV(290,450,RAIL,'C2','3,3 nF',NEW,'left')
line([(290,450),(200,450),(200,660)],PUR)
# R channel
line([(EX,340),(470,340),(470,360)],GRN)
resV(470,360,420,'R2','22 kΩ',GRN,'right')
line([(470,420),(470,450)],GRN); dot(470,450,GRN)
resV(470,450,RAIL,'R4','4,7 kΩ',GRN,'left')
line([(470,450),(520,450)],GRN); dot(520,450,GRN)
capV(520,450,RAIL,'C3','3,3 nF',NEW,'right')
line([(520,450),(588,450),(588,615),(280,615),(280,660)],GRN)
# audio ground rail -> amp G
line([(240,RAIL),(520,RAIL)],NEW,3)
for x in (290,380,470,520): dot(x,RAIL,NEW)
line([(240,RAIL),(240,660)],NEW,3); dot(240,RAIL,NEW)
text(250,RAIL+18,'Audio-Masse (AGND) – nur an G',12,c=NEW,weight='bold')

# ---------------- Amplifier ----------------
AX,AY,AW,AH=150,660,230,120
box(AX,AY,AW,AH,'Verstärker PAM8403','Poti + Schalter')
for x,n in ((200,'L'),(240,'G'),(280,'R')): text(x+(-8 if n!='G' else 9),AY-6,n,12,'middle','bold',NEW if n=='G' else BLK)
pin(AX,700,'+5V','l'); pin(AX,750,'−','l')
pin(AX+AW,720,'S+ (Schalter)','r')
line([(AX+AW,720),(420,720)],RED); label(420,720,'+5V geschaltet',RED,'right')
for x,n in ((175,'L+'),(205,'L−'),(320,'R−'),(350,'R+')): text(x,AY+AH-8,n,11,'middle')
for x in (175,205,320,350): line([(x,AY+AH),(x,850)],BLU)
for cx,nm in ((190,'Lautsprecher L'),(335,'Lautsprecher R')):
    a(f'<rect x="{cx-30}" y="850" width="60" height="36" rx="4" fill="#fff" stroke="{BLK}" stroke-width="2"/>')
    a(f'<path d="M{cx-20},886 l-12,26 h74 l-12,-26" fill="#fff" stroke="{BLK}" stroke-width="2"/>')
    text(cx,873,'4–8 Ω',11,'middle'); text(cx,932,nm,12,'middle')
# amp decoupling C6/C7 between +5V (y=700) and GND bus (y=750)
line([(60,700),(AX,700)],RED)
dot(95,700,RED); dot(125,700,RED)
capV(95,700,750,'','',NEW); capV(125,700,750,'','',NEW,polar=True)
line([(95,750),(AX,750)]); dot(95,750); dot(125,750)
gnd(110,750)
text(95,690,'C6',11,'middle',c=NEW); text(125,690,'C7',11,'middle',c=NEW)
text(36,792,'C6 100 nF',11,'start',c=NEW); text(36,807,'C7 220 µF',11,'start',c=NEW)

# ---------------- Power supply ----------------
box(30,130,140,62,'Akku','LiPo 3,7 V / 2000 mAh')
box(30,250,140,80,'Laderegler','TP4056')
box(30,390,140,90,'Step-Up','MT3608 → 5,2 V')
text(36,312,'B+',11); text(164,312,'B−',11,'end')
line([(60,192),(60,250)],RED); line([(140,192),(140,250)],BLK)
text(64,226,'+',12,c=RED); text(144,226,'−',12)
line([(60,330),(60,390)],RED); line([(140,330),(140,390)],BLK)
text(64,366,'VIN+',11,c=RED); text(144,366,'VIN−',11)
text(100,468,'Poti: 5,2 V einstellen',11,'middle',c='#555')
line([(60,480),(60,700)],RED); text(64,560,'VOUT+',11,c=RED)
line([(140,480),(140,520)]); text(144,505,'VOUT−',11); gnd(140,520)
text(160,540,'Sternpunkt',11,'start',c=NEW,weight='bold')

# ---------------- LCD with decoupling + ferrite ----------------
LX,LY,LW,LH=930,180,250,150
box(LX,LY,LW,LH,'LCD 16×2','mit I²C-Adapter (PCF8574, 0x27)')
pin(LX,240,'SDA','l'); pin(LX,260,'VCC','l'); pin(LX,280,'SCL','l'); pin(LX,316,'GND','l')
line([(EX+EW,240),(LX,240)],PUR); line([(EX+EW,280),(LX,280)],GRN)
line([(LX,316),(910,316),(910,320)]); gnd(910,320)
text(LX+LW/2,LY+LH+16,'Kontrast: blaues Poti auf der Rückseite',11,'middle',c='#555')
# +5V -> FB1 -> node -> LCD VCC ; C4/C5 at node
label(850,110,'+5V geschaltet',RED)
line([(850,110),(866,110)],RED)
a(f'<rect x="866" y="102" width="30" height="16" rx="3" fill="{NEW}" stroke="{NEW}"/>')
text(881,96,'FB1',11,'middle',c=NEW); text(881,138,'Ferrit (opt.)',10,'middle',c=NEW)
line([(896,110),(1120,110)],RED); dot(915,110,RED)
line([(915,110),(915,260),(LX,260)],RED)
dot(1040,110,RED); dot(1080,110,RED)
capV(1040,110,150,'','',NEW); capV(1080,110,150,'','',NEW,polar=True)
line([(1040,150),(1080,150)]); gnd(1060,150)
text(1104,128,'C4 100 nF',11,c=NEW); text(1104,143,'C5 47 µF',11,c=NEW)
line([(1080,110),(1120,110)],RED)
text(1150,100,'direkt an der',10,'middle',c=NEW); text(1150,112,'LCD-Platine',10,'middle',c=NEW)

# ---------------- Rotary encoder ----------------
RX,RY,RW,RH=930,365,250,205
box(RX,RY,RW,RH,'Drehgeber KY-040','mit Taster')
pin(RX,410,'CLK','l'); pin(RX,440,'DT','l'); pin(RX,470,'SW','l',NEW); pin(RX,505,'+','l'); pin(RX,540,'GND','l')
line([(EX+EW,380),(860,380),(860,410),(RX,410)],ORG)
line([(EX+EW,420),(850,420),(850,440),(RX,440)],BLU)
line([(EX+EW,460),(840,460),(840,470),(RX,470)],NEW,2.5)
line([(RX,505),(890,505)],ORG); label(890,505,'3V3',ORG)
line([(EX+EW,180),(805,180)],ORG); label(805,180,'3V3',ORG,'right')
line([(RX,540),(905,540),(905,548)]); gnd(905,548)
line([(EX+EW,530),(815,530),(815,540)]); gnd(815,540)

# ---------------- Notes ----------------
NX,NY,NW,NH=600,620,600,460
a(f'<rect x="{NX}" y="{NY}" width="{NW}" height="{NH}" rx="8" fill="#fafafa" stroke="#bbb"/>')
text(NX+18,NY+30,'Pinbelegung',16,'start','bold')
rows=[('LCD SDA / SCL','GPIO21 / GPIO22','VCC an +5V geschaltet'),
      ('Drehgeber CLK / DT','GPIO32 / GPIO33','Pull-ups auf dem Modul'),
      ('Drehgeber SW','GPIO27','interner Pull-up, kein 10k nötig'),
      ('Audio links / rechts','GPIO26 / GPIO25','Teiler 22k / 4,7k + 3,3 nF'),
      ('Versorgung ESP32','Pin 5V','über Poti-Schalter des Verstärkers')]
y=NY+56
for r in rows:
    c=NEW if r[1]=='GPIO27' else BLK
    text(NX+18,y,r[0],13,c=c); text(NX+190,y,r[1],13,weight='bold',c=c); text(NX+330,y,r[2],12,c=c if c==NEW else '#555'); y+=23
y+=14
text(NX+18,y,'Entstörung',16,'start','bold'); y+=24
notes=[('C2/C3 (3,3 nF Keramik): Tiefpass ≈ 12 kHz. Filtert Störspitzen und das',NEW),
       ('   hochfrequente DAC-Rauschen. Dumpfer? 2,2 nF · mehr Rauschen? 4,7 nF',NEW),
       ('Teiler-Masse (R3, R4, C2, C3) als eigene Audio-Masse nur an Verstärker-G.',NEW),
       ('C4/C5 direkt an der LCD-Platine, C6/C7 direkt am Verstärker anlöten.',NEW),
       ('Alle ⏚-Symbole sternförmig an einem Punkt verbinden (Step-Up VOUT−).',NEW),
       ('Audioleitungen L/R/G verdrillen, Abstand zu SDA/SCL und Display-5V.',NEW),
       ('Längere Audiokabel abgeschirmt, Schirm nur einseitig an G.',NEW)]
for t,c in notes:
    if not t.startswith('   '): text(NX+18,y,'•',13,c=c)
    text(NX+32,y,t.strip() if not t.startswith('   ') else t[3:],12.5,c=c); y+=21
y+=12
text(NX+18,y,'Allgemein',16,'start','bold'); y+=24
for t in ('Step-Up-Ausgang vor dem Anschließen auf 5,2 V einstellen. Polung beachten!',
          'Lautsprecher nie im eingeschalteten Zustand an- oder abstecken.'):
    text(NX+18,y,'•',13); text(NX+32,y,t,12.5); y+=21
y+=10
for i,(c,t) in enumerate(((RED,'+5V'),(ORG,'3,3V'),(BLK,'GND'),(NEW,'neu / Entstörung'))):
    x=NX+18+i*125; line([(x,y),(x+28,y)],c,3); text(x+36,y+4,t,12)
a('</svg>')
open(sys.argv[1],'w').write('\n'.join(o))
