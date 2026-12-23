struct T { void *f0; char *arr; int n; int ref; };
struct El { char p[0x1C]; int f1C; char q[4]; };
extern char UvAnimData_Dtor[], CharaModelPak_ArrayDelete[];
void func_08988788(void *, int, int, void *, void *, int); void File_Free(void *); void Mem_Free(void *);
void UvAnimPak_Release(struct T *t){ if (!t) return; if (t->ref == 1) { if (t->arr) { int i; for (i = 0; i < t->n; i++) ((struct El *)t->arr)[i].f1C = 0; func_08988788(t->arr, -1, 0x24, UvAnimData_Dtor, CharaModelPak_ArrayDelete, 0); } if (t->f0) { File_Free(*(void **)t->f0); Mem_Free(t->f0); } Mem_Free(t); } else if (t->ref > 1) t->ref--; }
