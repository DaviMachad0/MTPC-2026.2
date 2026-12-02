import re, os, subprocess, shutil, json, tempfile, time, statistics
from concurrent.futures import ThreadPoolExecutor
SRC='src'
MOD={'ringbuf.c':1,'crc16.c':2,'frame.c':3,'filter.c':4,'alarm.c':5,'config.c':6,'pipeline.c':7}
TOK=re.compile(r'\+\+|--|\+=|-=|->|<<|>>|<=|>=|==|!=|&&|\|\||<|>|\+|-|0[xX][0-9A-Fa-f]+|\b\d+\b')
SWAP={'<=':'<','>=':'>','==':'!=','!=':'==','&&':'||','||':'&&','<':'<=','>':'>=','+':'-','-':'+','++':'--','--':'++'}
def mutants_of(fname):
    lines=open(f'{SRC}/{fname}').read().split('\n'); out=[]
    for ln,line in enumerate(lines):
        if line.lstrip().startswith('#'): continue
        for m in TOK.finditer(line):
            t=m.group(0)
            if t in ('+=','-=','->','<<','>>'): continue
            if t in SWAP: new=SWAP[t]
            elif t.lower().startswith('0x'): new='0x%X'%(int(t,16)+1)
            else: new=str(int(t)+1)
            nl=line[:m.start()]+new+line[m.end():]
            l2=lines[:]; l2[ln]=nl
            out.append((fname,ln+1,t,new,'\n'.join(l2)))
    return out
allm=[]
for f in MOD: allm+= [(MOD[f],)+x for x in mutants_of(f)]
def run(args):
    idx,(im,fname,ln,old,new,code)=args
    d=tempfile.mkdtemp(); 
    for f in os.listdir(SRC): shutil.copy(f'{SRC}/{f}',d)
    open(f'{d}/{fname}','w').write(code)
    exe=f'{d}/m'
    c=subprocess.run(['gcc','-O0','-w','-o',exe]+[f'{d}/{f}' for f in os.listdir(SRC) if f.endswith('.c')],capture_output=True)
    if c.returncode!=0: shutil.rmtree(d); return dict(id=idx,mod=fname,line=ln,op=f'{old}->{new}',intro=im,status='compile_error')
    def suite(k):
        try: return subprocess.run([exe,str(k)],capture_output=True,timeout=5).returncode!=0
        except subprocess.TimeoutExpired: return True
    det=None
    if suite(8):
        for k in range(im,9):
            if suite(k): det=k; break
    shutil.rmtree(d)
    return dict(id=idx,mod=fname,line=ln,op=f'{old}->{new}',intro=im,status='killed' if det else 'survived',det=det)
t0=time.time()
with ThreadPoolExecutor(os.cpu_count()) as ex: res=list(ex.map(run,enumerate(allm)))
print('mutants generated',len(allm),'time',round(time.time()-t0,1),'s')
json.dump(res,open('results.json','w'),indent=1)
