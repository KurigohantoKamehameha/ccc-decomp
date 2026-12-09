struct E { int k; int a[3]; float f10[0x15]; unsigned char f64; };
struct O { char p[0x1C0]; void *f1C0; };
int func_088D6718(void *, int); struct E *func_088D6790(void *, int); void func_088B9600(float *); void func_088B9680(float *); void func_088B9640(float *);
void func_088D973C(struct O *o){ int i; if (func_088D6718(o->f1C0, 2) > 0) { for (i = 0; i < func_088D6718(o->f1C0, 2); i++) { struct E *e = func_088D6790(o->f1C0, i); if (e && e->k >= 0) { if (e->f64) func_088B9600(e->f10); func_088B9680(e->f10); if (e->f64) func_088B9640(e->f10); } } } }
