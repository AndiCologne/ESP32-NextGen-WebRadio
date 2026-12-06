#!/usr/bin/env python3
"""Bestückungs- und Verdrahtungsplan für Lochrasterplatine 50 x 70 mm (19 x 27 Löcher).
Prüft die Verdrahtung automatisch gegen die Soll-Netzliste und erzeugt ein SVG.
Aufruf: python3 lochraster.py Lochraster.svg"""
import sys
COLS="ABCDEFGHIJKLMNOPQRS"; NR=27
def H(s): return (COLS.index(s[0]), int(s[1:]))          # 'C5' -> (2,5)
def rng(a,b):                                            # straight run of holes
    (c1,r1),(c2,r2)=H(a),H(b)
    if c1==c2: return [f"{COLS[c1]}{r}" for r in range(min(r1,r2),max(r1,r2)+1)][::(1 if r1<=r2 else -1)]
    assert r1==r2; return [f"{COLS[c]}{r1}" for c in range(min(c1,c2),max(c1,c2)+1)][::(1 if c1<=c2 else -1)]
def path(*pts):
    out=[]
    for a,b in zip(pts,pts[1:]):
        seg=rng(a,b); out+= seg if not out else seg[1:]
    return out

# ---------------- Bauteile: name -> {pin: loch} ----------------
ESP_L=["3V3","EN","VP","VN","G34","G35","G32","G33","G25","G26","G27","G14","G12","GND","G13","SD2","SD3","CMD","5V"]
ESP_R=["GND","G23","G22","TX","RX","G21","GND","G19","G18","G5","G17","G16","G4","G0","G2","G15","SD1","SD0","CLK"]
parts={
 'ESP':{**{f"L{n}":f"C{5+i}" for i,n in enumerate(ESP_L)},**{f"R{n}{i}":f"M{5+i}" for i,n in enumerate(ESP_R)}},
 'X1':{'+5V':'S26','GND':'S27'},                         # Versorgung vom Verstärker (S+) / Sternpunkt
 'X2':{'SCL':'S7','SDA':'S8','GND':'S9','VCC':'S10'},     # Display
 'X3':{'L':'J1','G':'K1','R':'L1'},                       # Audio zum Verstärker
 'X4':{'+':'A10','CLK':'A11','DT':'A12','SW':'A13','GND':'A14'},  # Drehgeber
 'R1':{'a':'D14','b':'H14'}, 'R2':{'a':'D12','b':'H12'},  # 22k
 'R3':{'a':'H15','b':'H19'}, 'R4':{'a':'H11','b':'H7'},   # 4,7k
 'C2':{'a':'I14','b':'K14'}, 'C3':{'a':'I12','b':'K12'},  # 3,3nF
 'C1':{'+':'P25','-':'P27'},                              # 1000uF
}
# ---------------- blanke Drahtbrücken (Unterseite) ----------------
bare={
 '3V3':  path('A10','B10','B5','C5'),
 'CLK':  path('A11','C11'),
 'DT':   path('A12','C12'),
 'SW':   path('A13','B13','B15','C15'),
 'GND-A':path('A14','A27'),
 'GND-B':path('C18','B18','B27'),
 'GND':  path('A27','S27'),
 '+5V':  path('C23','C25','S25'),
 '+5V-X1':path('S26','S25'),
 '+5V-X2':path('S10','S25'),
 'SCL':  path('M7','S7'),
 'SDA':  path('M10','N10','N8','S8'),
 'G25':  path('C13','D13','D12'),
 'G26':  path('C14','D14'),
 'R-1':  path('H12','H11'), 'R-2': path('H12','I12'),
 'L-1':  path('H14','H15'), 'L-2': path('H14','I14'),
 'AGND-7':path('H7','K7'), 'AGND-19':path('H19','K19'), 'AGND':path('K1','K19'),
}
# ---------------- isolierte Drähte ----------------
wires=[('W1','S9','M11','GND Display','#333'),
       ('W2','H14','J1','Audio L','#7b3fbf'),
       ('W3','H12','L1','Audio R','#2a9d3f')]
# ---------------- Soll-Netzliste ----------------
want={
 '3V3':['ESP.L3V3','X4.+'], 'G32':['ESP.LG32','X4.CLK'], 'G33':['ESP.LG33','X4.DT'], 'G27':['ESP.LG27','X4.SW'],
 'GND':['ESP.LGND','ESP.RGND6','X4.GND','X2.GND','X1.GND','C1.-'],
 '+5V':['ESP.L5V','X2.VCC','X1.+5V','C1.+'],
 'SCL':['ESP.RG222','X2.SCL'], 'SDA':['ESP.RG215','X2.SDA'],
 'G25':['ESP.LG25','R2.a'], 'G26':['ESP.LG26','R1.a'],
 'AUD_R':['R2.b','R4.a','C3.a','X3.R'], 'AUD_L':['R1.b','R3.a','C2.a','X3.L'],
 'AGND':['R4.b','R3.b','C3.b','C2.b','X3.G'],
}
# ---------------- Prüfung ----------------
def check():
    hole_owner={}
    for p,pins in parts.items():
        for pn,h in pins.items():
            assert h not in hole_owner, f"Loch {h} doppelt belegt: {hole_owner[h]} / {p}.{pn}"
            hole_owner[h]=f"{p}.{pn}"
    par={}
    def f(x):
        par.setdefault(x,x)
        while par[x]!=x: par[x]=par[par[x]]; x=par[x]
        return x
    def u(a,b): par[f(a)]=f(b)
    for seq in bare.values():
        for a,b in zip(seq,seq[1:]): u(a,b)
    for _,a,b,_,_ in wires: u(a,b)
    # ESP-interne Verbindung der GND-Pins (C18, M5, M11)
    u('C18','M5'); u('C18','M11')
    pin2hole={f"{p}.{pn}":h for p,pins in parts.items() for pn,h in pins.items()}
    errors=[]
    roots={}
    for net,pins in want.items():
        rs={f(pin2hole[p]) for p in pins}
        if len(rs)!=1: errors.append(f"Netz {net} nicht verbunden: {pins}")
        roots[net]=f(pin2hole[pins[0]])
    rv={}
    for net,r in roots.items():
        if r in rv: errors.append(f"KURZSCHLUSS: {net} und {rv[r]}")
        rv[r]=net
    # kein fremder Bauteilpin darf an einem Netz hängen
    for name,h in pin2hole.items():
        r=f(h)
        if r in rv and name not in want[rv[r]] and not name.startswith('ESP.R') and not name.startswith('ESP.L'):
            errors.append(f"{name} hängt unerwartet an Netz {rv[r]}")
        if name.startswith('ESP') and r in rv and name not in want[rv[r]] and name not in ('ESP.RGND0','ESP.RGND6','ESP.LGND'):
            errors.append(f"ESP-Pin {name} hängt unerwartet an Netz {rv[r]}")
    return errors
errs=check()
if errs:
    print("FEHLER:\n"+"\n".join(errs)); sys.exit(1)
print("Prüfung OK: alle", len(want), "Netze korrekt, keine Kurzschlüsse")
if len(sys.argv)<2: sys.exit(0)

# ---------------- Zeichnen ----------------
P=21; M=34                       # Rasterabstand px, Rand
BW=19*P+2*12; BH=27*P+2*12       # Platine
BT=100                          # Oberkante Platine
OX1=80; OX2=OX1+BW+120
W=OX2+BW+90; Hh=BT+BH+400
o=[]
def a(s): o.append(s)
def T(x,y,t,s=11,anc='middle',w='normal',c='#222'):
    t=str(t).replace('&','&amp;').replace('<','&lt;'); a(f'<text x="{x:.1f}" y="{y:.1f}" font-size="{s}" text-anchor="{anc}" font-weight="{w}" fill="{c}">{t}</text>')
def xy(h,ox,mirror):
    c,r=H(h); c= 18-c if mirror else c
    return ox+12+c*P+P/2, BT+12+(r-1)*P+P/2
a(f'<svg xmlns="http://www.w3.org/2000/svg" width="{W}" height="{Hh}" viewBox="0 0 {W} {Hh}" font-family="Helvetica,Arial,sans-serif"><rect width="{W}" height="{Hh}" fill="#fff"/>')
T(M,30,'ESP32-WebRadio – Lochrasterplatine 50 × 70 mm (19 × 27 Löcher, Raster 2,54 mm)',20,'start','bold')
def board(ox,title,mirror):
    T(ox+BW/2,BT-30,title,14,'middle','bold')
    a(f'<rect x="{ox}" y="{BT}" width="{BW}" height="{BH}" rx="6" fill="#e9d8a6" stroke="#8a7a50" stroke-width="1.5"/>')
    for ci,cn in enumerate(COLS):
        x,_=xy(f"{cn}1",ox,mirror); T(x,BT-6,cn,9,c='#777'); T(x,BT+BH+13,cn,9,c='#777')
    for r in range(1,NR+1):
        _,y=xy(f"A{r}",ox,False); T(ox-40,y+3,r,9,'end',c='#777'); T(ox+BW+40,y+3,r,9,'start',c='#777')
    for cn in COLS:
        for r in range(1,NR+1):
            x,y=xy(f"{cn}{r}",ox,mirror)
            a(f'<circle cx="{x}" cy="{y}" r="5.2" fill="#c9a24a" stroke="#a07c2a" stroke-width="1"/><circle cx="{x}" cy="{y}" r="2" fill="#fff"/>')
board(OX1,'Bestückungsseite (Ansicht von oben)',False)
board(OX2,'Lötseite (Ansicht von unten – spiegelverkehrt!)',True)

# ---- component side drawing ----
def hx(h): return xy(h,OX1,False)
# ESP outline (transparent so parts below are visible)
x1,y1=hx('C5'); x2,y2=hx('M23')
a(f'<rect x="{x1-P*0.75}" y="{y1-P*2.4}" width="{x2-x1+P*1.5}" height="{y2-y1+P*3.2}" rx="4" fill="rgba(31,111,209,.10)" stroke="#1f6fd1" stroke-width="1.5" stroke-dasharray="6,3"/>')
T((x1+x2)/2,y1-P*1.6,'ESP32 DevKit (Antenne)',11,'middle','bold','#1f6fd1')
T((x1+x2)/2,y2+P*0.65,'USB',10,'middle','normal','#1f6fd1')
for col in 'CM':
    xa,ya=hx(f'{col}5'); xb,yb=hx(f'{col}23')
    a(f'<rect x="{xa-6}" y="{ya-8}" width="12" height="{yb-ya+16}" rx="2" fill="#333"/>')
    for i in range(19):
        xx,yy=hx(f'{col}{5+i}'); a(f'<circle cx="{xx}" cy="{yy}" r="2.6" fill="#ddd"/>')
for i,n in enumerate(ESP_L):
    xx,yy=hx(f'C{5+i}'); 
    if n in ('3V3','G32','G33','G25','G26','G27','GND','5V'): T(xx+9,yy+3.5,n,8,'start','bold','#1f6fd1')
for i,n in enumerate(ESP_R):
    xx,yy=hx(f'M{5+i}')
    if n in ('G22','G21','GND') : T(xx-9,yy+3.5,n,8,'end','bold','#1f6fd1')
def res(h1,h2,lab,val):
    (xa,ya),(xb,yb)=hx(h1),hx(h2)
    a(f'<line x1="{xa}" y1="{ya}" x2="{xb}" y2="{yb}" stroke="#777" stroke-width="2"/>')
    mx,my=(xa+xb)/2,(ya+yb)/2; vert=abs(xa-xb)<1
    w,h=(10,40) if vert else (40,10)
    a(f'<rect x="{mx-w/2}" y="{my-h/2}" width="{w}" height="{h}" rx="4" fill="#d9c08c" stroke="#7a5c20" stroke-width="1.3"/>')
    if vert: T(mx+9,my+4,f'{lab} {val}',9.5,'start','bold')
    else: T(mx,my-8,f'{lab} {val}',9.5,'middle','bold')
def cap(h1,h2,lab,val):
    (xa,ya),(xb,yb)=hx(h1),hx(h2)
    a(f'<line x1="{xa}" y1="{ya}" x2="{xb}" y2="{yb}" stroke="#777" stroke-width="2"/>')
    mx,my=(xa+xb)/2,(ya+yb)/2
    a(f'<ellipse cx="{mx}" cy="{my}" rx="11" ry="7" fill="#e8a33d" stroke="#8a5a10" stroke-width="1.3"/>')
    T(mx,my+18,f'{lab} {val}',9.5,'middle','bold','#0a8f5a')
res('D12','H12','R2','22k'); res('D14','H14','R1','22k'); res('H11','H7','R4','4,7k'); res('H15','H19','R3','4,7k')
cap('I12','K12','C3','3,3n'); cap('I14','K14','C2','3,3n')
# C1
(xa,ya),(xb,yb)=hx('P25'),hx('P27'); mx,my=(xa+xb)/2,(ya+yb)/2
a(f'<circle cx="{mx}" cy="{my}" r="{P*1.9}" fill="rgba(40,40,60,.85)" stroke="#111" stroke-width="1.5"/>')
a(f'<path d="M{mx-P*1.9},{my} A{P*1.9},{P*1.9} 0 0 0 {mx+P*1.9},{my}" fill="rgba(200,200,220,.5)"/>')
T(mx,my-P*0.55,'C1',10,'middle','bold','#fff'); T(mx,my+4,'1000µF',8.5,'middle','normal','#fff')
T(xa+P*1.2,ya+4,'+',13,'middle','bold','#fff'); T(xb+P*1.2,yb+4,'−',13,'middle','bold','#111')
for h in ('P25','P27'):
    x,y=hx(h); a(f'<circle cx="{x}" cy="{y}" r="3" fill="#ddd"/>')
def hdr(name,pins,side,title):
    hs=list(pins.values()); xs=[hx(h) for h in hs]
    xa=min(p[0] for p in xs); xb=max(p[0] for p in xs); ya=min(p[1] for p in xs); yb=max(p[1] for p in xs)
    a(f'<rect x="{xa-8}" y="{ya-8}" width="{xb-xa+16}" height="{yb-ya+16}" rx="2" fill="#222"/>')
    for pn,h in pins.items():
        x,y=hx(h); a(f'<rect x="{x-2.5}" y="{y-2.5}" width="5" height="5" fill="#e0c060"/>')
        if side=='l': T(x-11,y+3.5,pn,9,'end','bold')
        elif side=='r': T(x+11,y+3.5,pn,9,'start','bold')
        elif side=='t': T(x,y-12,pn,9,'middle','bold')
    if side=='l': T(xa-8,ya-14,title,10,'end','bold','#d62828')
    elif side=='r': T(xb+8,ya-14,title,10,'start','bold','#d62828')
    elif side=='t': T(xb+14,ya+4,title,10,'start','bold','#d62828')
hdr('X4',parts['X4'],'r','X4 Drehgeber') if False else None
# X4 labels on the left are outside the board -> place right of pins but inside
def hdr2(name,pins,lab_side,title,title_pos):
    hs=list(pins.values()); xs=[hx(h) for h in hs]
    xa=min(p[0] for p in xs); xb=max(p[0] for p in xs); ya=min(p[1] for p in xs); yb=max(p[1] for p in xs)
    a(f'<rect x="{xa-8}" y="{ya-8}" width="{xb-xa+16}" height="{yb-ya+16}" rx="2" fill="#222"/>')
    for pn,h in pins.items():
        x,y=hx(h); a(f'<rect x="{x-2.5}" y="{y-2.5}" width="5" height="5" fill="#e0c060"/>')
        if lab_side=='l': T(x-11,y+3.5,pn,9,'end','bold')
        elif lab_side=='r': T(x+11,y+3.5,pn,9,'start','bold')
        else: T(x,y+19,pn,9,'middle','bold')
    T(title_pos[0],title_pos[1],title,10,'middle','bold','#d62828')
xa,ya=hx('A10'); hdr2('X4',parts['X4'],'l','X4 Drehgeber',(xa-4,ya-18))
xa,ya=hx('S7');  hdr2('X2',parts['X2'],'r','X2 Display',(xa+4,ya-18))
xa,ya=hx('S26'); hdr2('X1',parts['X1'],'r','X1 Strom',(xa+40,ya-16))
xa,ya=hx('J1');  hdr2('X3',parts['X3'],'b','X3 Audio',(xa-46,ya+4))

# ---- solder side drawing ----
def sx(h): return xy(h,OX2,True)
for name,seq in bare.items():
    pts=' '.join(f'{sx(h)[0]},{sx(h)[1]}' for h in seq)
    col='#4a8' if name.startswith(('AGND',)) else ('#c33' if name.startswith('+5V') else ('#555' if name.startswith('GND') else '#9a9a9a'))
    a(f'<polyline points="{pts}" fill="none" stroke="{col}" stroke-width="5" stroke-linecap="round" stroke-linejoin="round" opacity=".9"/>')
for name,pins in parts.items():
    for pn,h in pins.items():
        x,y=sx(h); a(f'<circle cx="{x}" cy="{y}" r="4.4" fill="#bbb" stroke="#555" stroke-width="1.4"/>')
for wn,h1,h2,lab,col in wires:
    (xa,ya),(xb,yb)=sx(h1),sx(h2)
    mx,my=(xa+xb)/2+18,(ya+yb)/2
    a(f'<path d="M{xa},{ya} Q{mx},{my} {xb},{yb}" fill="none" stroke="{col}" stroke-width="3" stroke-dasharray="7,4" stroke-linecap="round"/>')
    a(f'<circle cx="{xa}" cy="{ya}" r="4" fill="{col}"/><circle cx="{xb}" cy="{yb}" r="4" fill="{col}"/>')
    T(mx-6,my-4,wn,10,'middle','bold',col)
# labels on solder side for orientation
for h,t in (('S7','X2'),('A10','X4'),('J1','X3'),('S26','X1')):
    x,y=sx(h); T(x,y-11,t,9,'middle','bold','#d62828')
x,y=sx('C5'); T(x,y-11,'ESP 3V3',8,'middle','bold','#1f6fd1')
x,y=sx('M5'); T(x,y-11,'ESP GND',8,'middle','bold','#1f6fd1')

# ---- legend / lists ----
LY=BT+BH+50
T(M,LY,'Stückliste',14,'start','bold')
bom=['ESP32 DevKit (38 Pins) auf 2 × Buchsenleiste 19-polig (C5–C23, M5–M23)',
     'R1, R2: 22 kΩ   ·   R3, R4: 4,7 kΩ   (¼ W, liegend, unter dem ESP)',
     'C2, C3: 3,3 nF Keramik (RM 5 mm, flach umbiegen)   ·   C1: 1000 µF / 10 V Elko',
     'X1: Stiftleiste 2-pol. · X2: 4-pol. · X3: 3-pol. · X4: 5-pol.',
     'Der 10k-Widerstand der Originalschaltung entfällt (Taster an GPIO27)']
for i,t in enumerate(bom): T(M,LY+22+i*18,'• '+t,11.5,'start')
LX=OX2-10
T(LX,LY,'Verdrahtung (Lötseite)',14,'start','bold')
leg=[('#9a9a9a','blanker Draht / Lötbrücke (Signal)'),('#c33','blank: +5V'),('#555','blank: GND'),('#4a8','blank: Audio-Masse AGND'),
     ('#7b3fbf','W2 isoliert: H14 → X3 L'),('#2a9d3f','W3 isoliert: H12 → X3 R'),('#333','W1 isoliert: X2 GND (S9) → ESP GND (M11)')]
for i,(c,t) in enumerate(leg):
    y=LY+22+i*18
    if t.startswith('W'): a(f'<line x1="{LX}" y1="{y-4}" x2="{LX+26}" y2="{y-4}" stroke="{c}" stroke-width="3" stroke-dasharray="7,4"/>')
    else: a(f'<line x1="{LX}" y1="{y-4}" x2="{LX+26}" y2="{y-4}" stroke="{c}" stroke-width="5" stroke-linecap="round"/>')
    T(LX+34,y,t,11.5,'start')
NY=LY+160
T(M,NY,'Steckerbelegung',14,'start','bold')
pl=['X1  +5V geschaltet (Verstärker S+) · GND (Sternpunkt Step-Up VOUT−)',
    'X2  SCL · SDA · GND · VCC  →  Display-Adapter (Kabel: SCL→SCL, SDA→SDA, GND→GND, VCC→VCC)',
    'X3  L · G · R  →  Verstärker-Eingang L · G · R (Kabel verdrillen)',
    'X4  + · CLK · DT · SW · GND  →  Drehgeber KY-040 (gleichnamige Pins verbinden)']
for i,t in enumerate(pl): T(M,NY+22+i*18,t,11.5,'start')
T(M,NY+22+4*18+10,'Wichtig: Reihenabstand der ESP-Stiftleisten nachmessen – der Plan gilt für 25,4 mm (10 Raster). Bauteile unter dem ESP flach montieren (max. 6 mm Höhe).',11,'start','bold','#d62828')
T(M,NY+22+5*18+12,'Diesen Plan erzeugt tools/lochraster.py – das Skript prüft alle Verbindungen automatisch gegen den Stromlaufplan.',10.5,'start','normal','#555')
a('</svg>')
open(sys.argv[1],'w').write('\n'.join(o))
print("geschrieben:",sys.argv[1])
