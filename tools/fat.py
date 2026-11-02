import sys,struct,os
d=open(sys.argv[1],'rb').read(); out=sys.argv[2]
bps,spc,res,nf,nroot,tot,md,spf=struct.unpack_from('<HBHBHHBH',d,11)
print('bps',bps,'spc',spc,'res',res,'nfat',nf,'root',nroot,'tot',tot,'spf',spf,'imgsize',len(d))
fat=d[res*bps:(res+spf)*bps]
def nxt(c):
    o=c*3//2; v=fat[o]|fat[o+1]<<8
    return v>>4 if c&1 else v&0xfff
rootoff=(res+nf*spf)*bps; dataoff=rootoff+nroot*32
def chain(c):
    r=[]
    while 2<=c<0xff0: r.append(c); c=nxt(c)
    return r
def rd(c,size=None):
    b=b''.join(d[dataoff+(x-2)*spc*bps:dataoff+(x-1)*spc*bps] for x in chain(c))
    return b if size is None else b[:size]
def walk(buf,path):
    for i in range(0,len(buf),32):
        e=buf[i:i+32]
        if e[0]==0: break
        if e[0]==0xe5: print('  deleted:',e[:11]); continue
        name=e[:8].decode('latin1').strip(); ext=e[8:11].decode('latin1').strip()
        attr=e[11]; tm,dt,cl,sz=struct.unpack_from('<HHHI',e,22)
        n=name+('.'+ext if ext else '')
        if n in('.','..'): continue
        date=f"{1980+(dt>>9)}-{(dt>>5)&15:02}-{dt&31:02} {tm>>11:02}:{(tm>>5)&63:02}"
        p=os.path.join(path,n)
        print(f"{p:40} attr={attr:02x} cl={cl:4} size={sz:7} {date}")
        if attr&8: continue
        if attr&0x10:
            os.makedirs(os.path.join(out,p),exist_ok=True); walk(rd(cl),p)
        else:
            open(os.path.join(out,p),'wb').write(rd(cl,sz))
walk(d[rootoff:dataoff],'')
