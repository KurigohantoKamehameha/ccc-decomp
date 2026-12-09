struct Hp { int f0, f4, f8; unsigned char bC, bD; char p[2]; int f10; int f14; void *vt; Hp(); ~Hp(); };
struct H { unsigned int f0; int n; int a[4]; char *f18; int *f1C; };
extern "C" H *File_Load(void *, int, void *, int, void *, int);
extern "C" H *func_08918CF4(void *name){ Hp hp; H *h = File_Load(name, 0, 0, -1, 0, 0); if (!h) return 0; if (!(h->f0 & 1)) { int i; h->f18 = h->f18 ? h->f18 + (int)&h->f18 : 0; h->f1C = h->f1C ? (int *)((char *)h->f1C + (int)&h->f1C) : 0; for (i = 0; i < h->n; i++) { h->f1C[i] = h->f1C[i] ? h->f1C[i] + (int)&h->f1C[i] : 0; } h->f0 |= 1; } return h; }
