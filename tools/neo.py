import sys,struct,zlib
def png(path,w,h,rows):
    raw=b''.join(b'\0'+bytes(r) for r in rows)
    def ch(t,d): return struct.pack('>I',len(d))+t+d+struct.pack('>I',zlib.crc32(t+d))
    open(path,'wb').write(b'\x89PNG\r\n\x1a\n'+ch(b'IHDR',struct.pack('>IIBBBBB',w,h,8,2,0,0,0))+ch(b'IDAT',zlib.compress(raw))+ch(b'IEND',b''))
for f in sys.argv[2:]:
    d=open(f,'rb').read(); res=struct.unpack_from('>H',d,2)[0]
    pal=[struct.unpack_from('>H',d,4+2*i)[0] for i in range(16)]
    pal=[((c>>8&7)*36,(c>>4&7)*36,(c&7)*36) for c in pal]
    px=d[128:128+32000]; planes,w,h={0:(4,320,200),1:(2,640,200),2:(1,640,400)}[res]
    rows=[]
    for y in range(h):
        r=[]
        for x in range(w):
            g=(y*w+x)//16; base=g*planes*2; bit=15-(x%16); idx=0
            for p in range(planes):
                v=struct.unpack_from('>H',px,base+p*2)[0]; idx|=((v>>bit)&1)<<p
            c=pal[idx]; r+=c
            if res==1: pass
        rows.append(r)
        if res==1: rows.append(r)  # double height for aspect
    png(sys.argv[1]+'/'+f.split('/')[-1]+'.png',w,h*(2 if res==1 else 1),rows)
    print(f,'res',res,'extra bytes after 32128:',len(d)-32128, d[32128:32128+64].hex())
