struct S { int f0; int f4; };
void MovieFlags_Lock(struct S *); void MovieFlags_Unlock(struct S *);
int MovieFlags_Get(struct S *o, int *out){ int r = 0; MovieFlags_Lock(o); *out = o->f4; MovieFlags_Unlock(o); return r; }
