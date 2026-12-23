struct E { int k; int a[3]; float f10[0x15]; unsigned char f64; };
struct O { char p[0x1C0]; void *f1C0; };
int EventRes_GetCount(void *, int); struct E *EventRes_GetPicture(void *, int); void func_088B9600(float *); void func_088B9680(float *); void func_088B9640(float *);
void Event_DrawPictures(struct O *o){ int i; if (EventRes_GetCount(o->f1C0, 2) > 0) { for (i = 0; i < EventRes_GetCount(o->f1C0, 2); i++) { struct E *e = EventRes_GetPicture(o->f1C0, i); if (e && e->k >= 0) { if (e->f64) func_088B9600(e->f10); func_088B9680(e->f10); if (e->f64) func_088B9640(e->f10); } } } }
