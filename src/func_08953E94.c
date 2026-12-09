struct E { int f0; char p[0x20]; };
struct G { struct E *arr; int n; };
extern struct G D_08A2B500;
void func_08953594(struct E *);
void func_08953E94(void){ int i; for (i = 0; i < D_08A2B500.n; i++) { struct E *e = &D_08A2B500.arr[i]; if (e->f0) func_08953594(e); } }
