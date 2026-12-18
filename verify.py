"""Run python3 verify.py to check feasibility. Use --full for minimality."""
import json, pathlib, subprocess, tempfile, sys, math
if not __debug__: raise SystemExit("Verification requires assertions. Disable Python optimization.")
root=pathlib.Path(__file__).resolve().parent
data=json.loads((root/'schedules.json').read_text())
assert set(data)=={str(i) for i in [134,136,138,140,142,144,146,148,164,166,168,170]}
for name, s in data.items():
    n=int(name)
    assert len(s)==(14 if n<=148 else 15)
    assert len(set(s))==len(s) and all(0<=x<n for x in s)
    assert {(x-y)%n for x in s for y in s}==set(range(n))
    counts=[len(set(s)&{(x+t)%n for x in s}) for t in range(n)]
    assert min(counts)>=1
    print(n, len(s), 'active slots, all offsets covered, single meetings',counts.count(1),flush=True)
if '--full' not in sys.argv:
    sys.exit()
def build(name,out,*opts):
    subprocess.run(['g++','-O3','-std=c++17',*opts,str(root/name),'-o',out],check=True)
with tempfile.TemporaryDirectory() as d:
    out=d+'/check'
    for name in ['130',*data]:
        n=int(name)
        k=13 if n==130 else len(data[name])-1
        build('proof.cpp',out,f'-DMODULUS={n}',f'-DSIZE={k}')
        assert 2*(k-1)<n//2
        log=''
        for s in range((k+1)//2,k-1):
            p=subprocess.run([out,str(s)],capture_output=True,text=True)
            log+=p.stdout
            if p.returncode==1 and n==130:
                pts=list(map(int,log.split('COVER FOUND ')[-1].split()))
                assert len(pts)==13 and len({(x-y)%n for x in pts for y in pts})==n
                break
            p.check_returncode()
            if n!=130:
                h=k-s
                if 2*s*h<n//2 or s*(s-1)//2+h*(h-1)//2<n//4: assert p.stdout=="Excluded by counting\n"
                else: assert p.stdout.endswith(f"NO COVER {s}+{h}\n")
        assert log==(root/'runs'/(name+'.txt')).read_text()
        print(n,'reproduced',flush=True)
    build('crosscheck.cpp',out)
    assert subprocess.check_output([out],text=True)==(root/'runs'/'second144.txt').read_text()
    print('Second 144 check reproduced')
    build('Check144.cpp',out)
    assert subprocess.check_output([out],text=True)==(root/'runs'/'lifting144.txt').read_text()
    print('Projection check reproduced')
