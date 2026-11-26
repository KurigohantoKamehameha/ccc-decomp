import glob, re
CANDS = {}
for f in sorted(glob.glob('src/*.cpp')):
    name = re.search(r'src/(\w+)\.cpp', f).group(1)
    CANDS[name] = ['//FLAGS:-O2 -Xc=cp -Xsched=1\n' + open(f).read()]
