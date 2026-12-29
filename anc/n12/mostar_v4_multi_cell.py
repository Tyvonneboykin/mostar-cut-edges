# ===== Mostar index exhaustive run, v4: many Colab runtimes at once, shared Google Drive folder =====
# Open WORKERS notebooks. In each one set WORKER to 0, 1, 2, ... and run. All share one Drive folder.
# Each does its own share first, then helps with whatever is left. Rerun any cell after a disconnect.
WORKERS = 4         # how many notebooks you are running in total
WORKER = 0          # this notebook's number: 0 .. WORKERS-1
N = 12
PARTS = 8000        # fixed split, so a resume works on any runtime size
REPORT_EVERY = 60   # seconds between progress lines
USE_DRIVE = True    # save finished parts to Google Drive (survives a disconnect)

import os, sys, re, time, random, subprocess, shutil, json, itertools
from concurrent.futures import ThreadPoolExecutor, as_completed
def sh(c): return subprocess.run(c, shell=True, check=True, capture_output=True, text=True, executable="/bin/bash").stdout
def say(*a): print(*a, flush=True)

# ---------- 1. Machine ----------
cores = os.cpu_count()
cpu = (sh("grep -m1 'model name' /proc/cpuinfo || true").split(":")[-1]).strip()
mem = sh("free -g | awk '/Mem:/{print $2}'").strip()
say(f"== MACHINE ==  {cores} cores | {cpu} | {mem} GB RAM")

# ---------- 2. Tools ----------
if not (shutil.which("nauty-geng") or shutil.which("geng")):
    say("installing nauty..."); sh("apt-get -qq update && apt-get -qq install -y nauty")
GENG = shutil.which("nauty-geng") or shutil.which("geng")
C = r'''
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
typedef uint32_t set;
static int n; static set adj[32]; static int d[32][32];
static void parse(const char *s){
  n=s[0]-63; memset(adj,0,sizeof adj); const char *p=s+1; int bit=5, c=*p-63;
  for(int j=1;j<n;j++) for(int i=0;i<j;i++){
    if(bit<0){p++; c=*p-63; bit=5;}
    if((c>>bit)&1){adj[i]|=1u<<j; adj[j]|=1u<<i;} bit--; }
}
static int apsp(void){ int conn=1;
  for(int s=0;s<n;s++){ set seen=1u<<s, fr=1u<<s; int dist=0;
    for(int v=0;v<n;v++) d[s][v]=99; d[s][s]=0;
    while(fr){ set nx=0; dist++;
      for(set f=fr;f;f&=f-1) nx|=adj[__builtin_ctz(f)];
      nx&=~seen; seen|=nx; fr=nx;
      for(set f=nx;f;f&=f-1) d[s][__builtin_ctz(f)]=dist; }
    if(__builtin_popcount(seen)!=n) conn=0; }
  return conn; }
static long mo(void){ long t=0;
  for(int u=0;u<n;u++) for(set f=adj[u]&~((2u<<u)-1);f;f&=f-1){ int v=__builtin_ctz(f), a=0, b=0;
    for(int w=0;w<n;w++){ if(d[u][w]<d[v][w]) a++; else if(d[v][w]<d[u][w]) b++; }
    t+= a>b?a-b:b-a; }
  return t; }
static long bound(int n){ long best=0; for(int b=0;b<=n;b++){ long v=(long)b*(b-1)*(n-b); if(v>best) best=v; } return best; }
int main(int argc,char**argv){
  int verbose = argc>1 && !strcmp(argv[1],"-v");
  char line[256], bestg[256]="", over[256]=""; long best=-1,cnt=0,tot=0,disc=0,nover=0;
  while(fgets(line,sizeof line,stdin)){
    line[strcspn(line,"\n")]=0; if(!line[0]) continue; parse(line);
    if(!apsp()){disc++; continue;}
    long m=mo(); tot++;
    if(verbose) printf("%ld %s\n",m,line);
    if(m>bound(n)){ nover++; if(!over[0]) strcpy(over,line); }
    if(m>best){best=m;cnt=1;strcpy(bestg,line);} else if(m==best) cnt++;
  }
  if(!verbose) printf("graphs=%ld maxMo=%ld count=%ld bound=%ld over=%ld overex=%s disconnected=%ld example=%s\n",
                      tot,best,cnt,bound(n),nover,over[0]?over:"-",disc,bestg[0]?bestg:"-");
  return 0; }
'''
open("mostar.c","w").write(C)
sh("gcc -O3 -march=native -Wall -o mostar mostar.c")
say("== TOOLS ==  geng + scorer compiled")

# ---------- 3. Self-checks (stop if anything is off) ----------
CONNECTED = {1:1,2:1,3:2,4:6,5:21,6:112,7:853,8:11117,9:261080,10:11716571,11:1006700565,12:164059830476}
def bound(n): return max(b*(b-1)*(n-b) for b in range(n+1))

def mostar_py(g6):                       # independent reimplementation, plain Python
    n=ord(g6[0])-63; bits=[]
    for ch in g6[1:]: v=ord(ch)-63; bits += [(v>>k)&1 for k in range(5,-1,-1)]
    adj=[set() for _ in range(n)]; k=0
    for j in range(1,n):
        for i in range(j):
            if bits[k]: adj[i].add(j); adj[j].add(i)
            k+=1
    D=[]
    for s in range(n):
        dist=[None]*n; dist[s]=0; q=[s]
        for x in q:
            for y in adj[x]:
                if dist[y] is None: dist[y]=dist[x]+1; q.append(y)
        D.append(dist)
    return sum(abs(sum(D[u][w]<D[v][w] for w in range(n)) - sum(D[v][w]<D[u][w] for w in range(n)))
               for u in range(n) for v in adj[u] if u<v)

say("== SELF-CHECK ==")
ok=True
# a) hand-checkable graphs: path P4 = 4, star K1,3 = 6, cycle C4 = 0, complete K4 = 0
for name,g6,want in [("path P4","CR",4),("star K1,3","Cs",6),("cycle C4","Cr",0),("complete K4","C~",0)]:
    got=int(sh(f"echo '{g6}' | ./mostar -v").split()[0]); py=mostar_py(g6)
    good = got==want==py; ok&=good
    say(f"  {'PASS' if good else 'FAIL'}  {name}: C={got} Python={py} expected={want}")
# b) graph counts and C-vs-Python on every graph up to 7 points, sample at 8 and 9
for n in range(3,10):
    out=sh(f"{GENG} -cq {n} | ./mostar -v").split("\n"); out=[l for l in out if l]
    cnt_ok = len(out)==CONNECTED[n]
    sample = out if n<=7 else random.sample(out, 2000)
    bad=[l for l in sample if int(l.split()[0])!=mostar_py(l.split()[1])]
    mx=max(int(l.split()[0]) for l in out)
    good = cnt_ok and not bad and mx<=bound(n); ok&=good
    say(f"  {'PASS' if good else 'FAIL'}  n={n}: {len(out):,} graphs (expect {CONNECTED[n]:,}), "
        f"{len(sample):,} checked against Python, {len(bad)} mismatches, max Mo {mx} (bound {bound(n)})")
if not ok: raise SystemExit("SELF-CHECK FAILED: not running the big job. Send me this output.")
say("  all self-checks passed")

# ---------- 4. The run, with live progress ----------
P = PARTS
OUT = f"out{N}"
if USE_DRIVE:
    try:
        from google.colab import drive
        drive.mount("/content/drive")
        OUT = f"/content/drive/MyDrive/mostar/out{N}"
    except Exception as e:
        say(f"  (Drive not available, saving locally only: {e})")
os.makedirs(OUT, exist_ok=True)
say(f"  saving parts to {OUT}")
def done_parts():
    r={}
    for i in range(P):
        f=f"{OUT}/part_{i}_of_{P}.txt"
        if os.path.exists(f):
            t=open(f).read()
            if t.startswith("graphs="): r[i]=dict(re.findall(r"(\w+)=(\S+)",t))
    return r
results=done_parts()
mine=[i for i in range(P) if i%WORKERS==WORKER and i not in results]
rest=[i for i in range(P) if i%WORKERS!=WORKER and i not in results]
random.Random(WORKER).shuffle(rest)
todo=mine+rest
say(f"== RUN ==  n={N}: {CONNECTED[N]:,} graphs, {P} parts | worker {WORKER} of {WORKERS} on {cores} cores | "
    f"{len(results)} parts already done, {len(mine)} in my share")
def run(i):
    f=f"{OUT}/part_{i}_of_{P}.txt"
    if os.path.exists(f):                       # another notebook already did it
        t=open(f).read()
        if t.startswith("graphs="): return i, dict(re.findall(r"(\w+)=(\S+)",t)), False
    tmp=f"/content/tmp_{i}.txt" if os.path.isdir("/content") else f"{f}.tmp"
    for attempt in range(3):
        try:
            sh(f"set -o pipefail; {GENG} -cq {N} {i}/{P} 2>/dev/null | ./mostar > {tmp}")
            t=open(tmp).read()
            if t.startswith("graphs="):
                shutil.move(tmp, f); return i, dict(re.findall(r"(\w+)=(\S+)",t)), True
        except Exception as e:
            err=e
    raise RuntimeError(f"part {i} failed 3 times")
start=time.time(); mygraphs=0; last=0; alerts=[]; g_prev=None
with ThreadPoolExecutor(cores) as ex:
    futs=[ex.submit(run,i) for i in todo]
    for fu in as_completed(futs):
        try: i,r,mine_did=fu.result()
        except Exception as e:
            alerts.append(("fail",str(e))); say(f"  !!! ALERT {e} (run the cell again to retry it)"); continue
        results[i]=r
        if mine_did: mygraphs+=int(r["graphs"])
        if int(r["over"])>0 or int(r["disconnected"])>0:
            alerts.append((i,r)); say(f"  !!! ALERT part {i}: {r}")
        now=time.time()
        if now-last>=REPORT_EVERY or len(results)==P:
            el=now-start
            allr=done_parts(); allr.update(results)          # everything in Drive, all notebooks
            g=sum(int(x["graphs"]) for x in allr.values()); left=CONNECTED[N]-g
            if g_prev is not None and now>last: tot_rate=(g-g_prev)/(now-last)
            else: tot_rate=0
            g_prev=g; last=now
            best=max(int(x["maxMo"]) for x in allr.values())
            eta=left/tot_rate if tot_rate>0 else float("inf")
            fin=time.strftime("%H:%M UTC", time.gmtime(now+eta)) if tot_rate>0 else "?"
            say(f"  {time.strftime('%H:%M:%S')} | ALL: {len(allr)}/{P} parts, {100*g/CONNECTED[N]:.2f}% | "
                f"all notebooks {tot_rate/1e6:.1f}M/s, this one {mygraphs/el/1e6:.1f}M/s | "
                f"best Mo {best} (bound {bound(N)}) | ETA {eta/3600:.1f} h (done ~{fin}) | alerts {len(alerts)}")
el=time.time()-start
results=done_parts()
if len(results)<P:
    raise SystemExit(f"This notebook is done; {P-len(results)} parts are still running in other notebooks or failed. "
                     "Run any one cell again later to finish them and print the final result.")

# ---------- 5. Final report ----------
g=sum(int(x["graphs"]) for x in results.values())
best=max(int(x["maxMo"]) for x in results.values())
cnt=sum(int(x["count"]) for x in results.values() if int(x["maxMo"])==best)
ex=next(x["example"] for x in results.values() if int(x["maxMo"])==best)
rate=mygraphs/el if el>0 else 0
summary=dict(n=N,graphs=g,expected=CONNECTED[N],count_ok=g==CONNECTED[N],max_mostar=best,
             bound=bound(N),graphs_at_max=cnt,example=ex,conjecture_holds=best<=bound(N) and not alerts,
             minutes=round(el/60,2),rate_M_per_s=round(rate/1e6,2),cores=cores,cpu=cpu)
say("== RESULT ==")
say(f"  graphs scored: {g:,}  (expected {CONNECTED[N]:,})  {'MATCH' if g==CONNECTED[N] else 'MISMATCH'}")
say(f"  max Mostar: {best}  bound: {bound(N)}  ->  {'conjecture HOLDS' if summary['conjecture_holds'] else 'CHECK ALERTS'}")
say(f"  {cnt} graph(s) hit the max, e.g. {ex}")
say(f"  this notebook: {el/60:.1f} min at {rate/1e6:.1f}M graphs/s on {cores} cores")
if N<12: say(f"  projected 12-point run: {CONNECTED[12]/rate/60:.0f} min on 1 box, {CONNECTED[12]/rate/300:.0f} min on 5")
say("RESULT_JSON " + json.dumps(summary))
json.dump(summary, open(f"{OUT}/../result_n{N}.json","w"), indent=1)
say("Done. Result saved next to the parts folder. Now pick Runtime > Disconnect and delete runtime.")
