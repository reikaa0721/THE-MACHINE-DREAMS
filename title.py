from PIL import Image,ImageDraw,ImageFont
a=Image.new("L",(1280,720))
for y,s,n in [(334,'机 器 的 梦',55),(410,'T H E    M A C H I N E    D R E A M S',17)]:
 ImageDraw.Draw(a).text((640,y),s,255,ImageFont.truetype('/usr/share/fonts/opentype/noto/NotoSerifCJK-Bold.ttc',n,index=2),anchor='mm')
open('title.raw','wb').write(a.tobytes())
