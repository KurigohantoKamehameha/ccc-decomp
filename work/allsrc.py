import glob, re
CANDS = {}
for f in sorted(glob.glob('src/*.cpp')):
    s = open(f).read()
    name = re.search(r'src/(\w+)\.cpp', f).group(1)
    CANDS[name] = [s]
