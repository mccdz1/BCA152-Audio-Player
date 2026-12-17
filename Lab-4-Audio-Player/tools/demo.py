"""Generate local animal portraits and synthetic calls. No network used."""
from pathlib import Path
from math import sin, pi, tau
import random, struct
from PIL import Image, ImageDraw, ImageFont

root = Path(__file__).resolve().parents[1]
src = root/'src'
fontfile = '/System/Library/Fonts/Supplemental/Arial Bold.ttf'
def font(size):
    return ImageFont.truetype(fontfile,size)
names = ['Dog','Donkey','Goose','Sheep']
ink='#122134'
snow='#fff9eb'
mint='#35d4bc'
red='#f54855'
preview=Image.new('RGB',(640,480))

def portrait(n):
    im=Image.new('RGB',(320,240),'#101928')
    d=ImageDraw.Draw(im)
    def oval(x,y,w,h,c):
        d.ellipse((x-w,y-h,x+w,y+h),fill=c)
    bg=['#ffce83','#b4bdff','#94e5dc','#f5bacc'][n]
    d.rounded_rectangle((16,47,303,182),16,bg)
    d.text((33,73),'0%d   /   04'%(n+1),font=font(13),fill=ink)
    d.text((31,92),names[n],font=font(31),fill=ink)
    for i,h in enumerate([3,7,11,5,8,13,10,4,8,4,2]):
        d.rounded_rectangle((34+6*i,148-h,36+6*i,148+h),1,ink)
    x=233
    if n==0:
        for a in [-1,1]: oval(x+a*39,110,18,37,'#813f29')
        oval(x,115,42,46,'#bc6539')
        oval(x,128,23,25,snow)
        oval(x,127,10,7,ink)
        oval(x,141,6,7,'#ed8277')
    if n==1:
        for a in [-1,1]:
            oval(x+a*20,82,11,27,ink)
            oval(x+a*20,82,5,21,'#ec9a88')
        oval(x,120,36,40,'#697895')
        oval(x,143,34,19,snow)
        for a in [-1,1]: oval(x+a*14,141,4,5,ink)
    if n==2:
        oval(x,138,22,39,snow)
        oval(x,103,39,37,snow)
        oval(x,125,28,13,'#fb8324')
        d.arc((211,118,255,128),0,180,ink,2)
    if n==3:
        for k in range(12):
            oval(x+int(35*sin(k*pi/6)),114+int(37*sin(k*pi/6+pi/2)),18,18,snow)
        oval(x,120,34,35,'#614947')
        oval(x,88,27,14,snow)
        oval(x,137,7,4,'#ffa59d')
    for a in [-1,1]:
        oval(x+a*16,106 if n==2 else 112,5,6,ink)
        oval(x+a*16-1,104 if n==2 else 110,1,1,'white')
    return im

with (src/'screens.bin').open('wb') as f:
    for n in range(4):
        for mixer in range(2):
            for playing in range(2):
                im=portrait(n)
                d=ImageDraw.Draw(im)
                def label(x,y,s,c,size=15):
                    d.text((x,y),s,anchor='mm',fill=c,font=font(size))
                label(21,25,'-',red if mixer else snow,23)
                label(295,26,'+',red if mixer else snow,20)
                label(66,208,'PREV',snow if not mixer else '#8694a7')
                label(252,208,'NEXT',snow if not mixer else '#8694a7')
                d.rounded_rectangle((110,192,210,224),15,red if not mixer else '#324058')
                label(160,208,'PAUSE' if playing else 'PLAY',snow)
                if mixer:
                    label(160,39,'VOLUME    /    CENTER TO MUTE',snow,9)
                raw=bytearray()
                for r,g,b in im.getdata():
                    raw.extend(struct.pack('>H',((r>>3)<<11)|((g>>2)<<5)|(b>>3)))
                f.write(raw)
                if not mixer and not playing:
                    for i in range(10):
                        d.rectangle((60+20*i,20,76+20*i,31),mint if i<2 else '#30313b')
                    preview.paste(im,((n%2)*320,(n//2)*240))
preview.save(root/'preview.png')

# Start, length, initial pitch and final pitch for each call.
calls=[[(.1,.32,420,120),(.56,.36,370,110),(1.7,.48,380,100),(2.3,.3,305,120)],
       [(.05,.57,280,670),(.63,.69,280,110),(1.4,.58,340,690),(2,.82,240,90)],
       [(.1,.48,390,310),(.84,.55,440,300),(1.8,.32,410,330),(2.23,.46,430,290)],
       [(.07,1.25,330,230),(1.56,1.29,360,200)]]
rng=random.Random(4)
with (src/'sounds.bin').open('wb') as f:
    for n,notes in enumerate(calls):
        data=[0]*48000
        for start,length,hi,lo in notes:
            phase=0
            for i in range(int(length*16000)):
                t=i/16000
                u=t/length
                v=sin(tau*8*t)
                pitch=hi+(lo-hi)*u+[18,14,6,26][n]*v
                phase+=tau*pitch/16000
                noise=rng.uniform(-1,1)
                z=sin(phase)+.55*sin(2*phase)+.35*sin(3*phase)+.23*sin(5*phase)
                if n==0: z=(z+.7*noise)*(1-u)
                if n==1: z+=.38*sin(phase/2)+.18*noise
                if n==2: z+=.65*sin(4*phase)+.2*noise
                if n==3: z*=.75+.25*v
                data[int(start*16000)+i]=int(3400*z*min(1,u*18,(1-u)*6))
        f.write(struct.pack('<48000h',*data))
(src/'assets.S').touch()
