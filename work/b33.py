import runpy
B = runpy.run_path('work/b31.py'); X = B['X']; R = B['R']
B32 = runpy.run_path('work/b32.py')['CANDS']
H2 = 'struct H { unsigned short h0, h2; int a, b; void* fC; };\n' + X + 'int func_08908C34(H*);\n'
body = 'int func_08908DC8(H* h, void* dst){ if (!dst) return 0; if (func_08908C34(h) != 1) return 0; memcpy(dst, h->fC, 0x40); return 1; }'
CANDS = {
 'func_08908DC8': [H2 + X + 'void* memcpy(void*, const void*, int);\n' + X + body,
                   H2 + X + 'void* memcpy(void*, const void*, unsigned long);\n' + X + body,
                   H2 + X + 'void* memcpy(void*, void*, unsigned int);\n' + X + body.replace('memcpy(dst, h->fC', 'memcpy(dst, (void*)h->fC'),
                   H2 + X + 'void* memcpy(void*, const void*, unsigned int);\nstatic unsigned int kSize = 0x40;\n' + X + body.replace('0x40', 'kSize')],
 'func_0890A8A8': [s.replace('struct Tr { int w[8]; int n; int p; Key* keys; int p2[5]; };', 'struct Tr { int w[8]; int n; int p; Key* keys; int p2; };') for s in B32['func_0890A8A8']] + B['CANDS']['func_0890A8A8'],
}
