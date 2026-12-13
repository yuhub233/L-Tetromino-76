import sys,ctypes as ct,os,time,threading,datetime
from pathlib import Path
D=Path(__file__).resolve().parent
lib=ct.CDLL(str(D/(os.getenv('DLL','search')+'.dll')))
for name in 'getnodes getsol getfull'.split():getattr(lib,name).restype=ct.c_uint64
def clock():return (datetime.datetime.now(datetime.timezone.utc)+datetime.timedelta(hours=8)).strftime('%H:%M:%S')
def run(w,h,timeout):
    start=time.monotonic();result=[]
    t=threading.Thread(target=lambda: result.append(lib.run(w,h)))
    t.start()
    while True:
        t.join(min(30,max(0,timeout-time.monotonic()+start)))
        if not t.is_alive():break
        if time.monotonic()-start>=timeout:lib.cancel();t.join();break
        print(clock(), w,h,'running',lib.getnodes(),lib.getsol(),flush=True)
    print(clock(), w,h, 'DONE' if result==[1] else 'INCOMPLETE'+str(result),lib.getnodes(),lib.getsol(),lib.getfull(),round(time.monotonic()-start,4),flush=True)
    if lib.getsol():print('first',w,h,''.join(str(lib.getfirst(i)) for i in range(w*h//4)),flush=True)
if __name__=='__main__':
    timeout=float(sys.argv[1]); widths=[int(x) for x in sys.argv[2:]]
    for w in widths:
        for h in range(w,305//w+1):
            if w*h<=304 and w*h%8==0:run(w,h,timeout)
