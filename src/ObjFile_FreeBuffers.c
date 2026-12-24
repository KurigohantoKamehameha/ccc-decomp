struct O { char p[0x10]; void *data; char q[0x58 - 0x14]; void *packRefs; char r[0x64 - 0x5C]; int heap; char s[4]; void (*freeFn)(void *); };
void *Heap_Get(int); void Heap_FreeOrFail(void *, void *);
void ObjFile_FreeBuffers(struct O *o){ if (!o) return; if (o->data) { if (o->freeFn) o->freeFn(o->data); else Heap_FreeOrFail(Heap_Get(o->heap), o->data); } if (o->packRefs) { if (o->freeFn) o->freeFn(o->packRefs); else Heap_FreeOrFail(Heap_Get(o->heap), o->packRefs); } }
