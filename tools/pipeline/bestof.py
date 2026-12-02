import json, glob, sys
def best(n):
    b = None
    for f in glob.glob('/opt/game/best_*.json') + glob.glob('/opt/game/gb/*.best') + ['/tmp/gccbest.json', '/tmp/xb.json']:
        try: d = json.load(open(f))
        except Exception: continue
        v = d.get(n)
        if isinstance(v, list) and v and isinstance(v[0], int) and v[0] > 0 and (b is None or v[0] < b[0]): b = v + [f]
    return b
if __name__ == '__main__':
    for n in sys.argv[1:]:
        b = best(n); print('==', n, b[0], b[2], b[3]); s = b[1]; i = s.find(n + '('); print(s[max(0, s.rfind('\n', 0, max(0, i - 60))):])
