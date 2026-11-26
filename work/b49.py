import runpy
C = runpy.run_path('work/b47.py')['CANDS']
FL = ['-O%d -Xc=cp -Xsched=%d' % (o, s) for o in (0, 1, 2, 3, 4, 5) for s in (0, 1, 2, 3)] + ['-O2 -Xc=cp -G0', '-O2 -Xc=cp -G8', '-O1 -Xc=cp', '-O3 -Xc=cp']
CANDS = {f: ['//FLAGS:%s\n' % fl + C[f][0] for fl in FL] for f in ['func_08912B18', 'func_08911574', 'func_089115C0', 'func_08912388', 'func_08911308']}
