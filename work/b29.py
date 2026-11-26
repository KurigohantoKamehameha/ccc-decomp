import runpy
B = runpy.run_path('work/b27.py'); C = B['CANDS']
B8 = runpy.run_path('work/b28.py')['CANDS']
FL = ['-O%d -Xc=cp -Xsched=%d' % (o, s) for o in (1, 2, 3, 4, 5) for s in (0, 1, 2, 3)]
CANDS = {f: ['//FLAGS:%s\n' % fl + C[f][0] for fl in FL] for f in ['func_0890776C', 'func_089078BC', 'func_08907858', 'func_089017EC', 'func_08907780']}
