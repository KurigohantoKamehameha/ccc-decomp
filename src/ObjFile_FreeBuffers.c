struct O { char p[0x10]; void *f10; char q[0x58 - 0x14]; void *f58; char r[0x64 - 0x5C]; int f64; char s[4]; void (*f6C)(void *); };
void *Heap_Get(int); void Heap_FreeOrFail(void *, void *);
void ObjFile_FreeBuffers(struct O *o){ if (!o) return; if (o->f10) { if (o->f6C) o->f6C(o->f10); else Heap_FreeOrFail(Heap_Get(o->f64), o->f10); } if (o->f58) { if (o->f6C) o->f6C(o->f58); else Heap_FreeOrFail(Heap_Get(o->f64), o->f58); } }
