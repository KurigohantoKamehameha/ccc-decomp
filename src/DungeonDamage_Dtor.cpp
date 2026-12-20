struct T { char pad[0x44]; void *vt; };
extern "C" char D_08A2CC80[1];
extern "C" void List_Release(struct T *, int);
extern "C" void Mem_Free(void *);
extern "C" void DungeonDamage_Dtor(struct T *t, int f){ if (t) { t->vt = D_08A2CC80; List_Release(t, 0); if (f & 1) Mem_Free(t); } }
