struct T { void *f0; char *arr; int n; int ref; };
struct El { int f0; int f4; };
extern char func_08907780[], func_089A4F00[];
void func_08988788(void *, int, int, void *, void *, int); void File_Free(void *); void Mem_Free(void *);
void func_088F80EC(struct T *t){ if (!t) return; if (t->ref == 1) { if (t->arr) { int i; for (i = 0; i < t->n; i++) ((struct El *)t->arr)[i].f0 = 0; func_08988788(t->arr, -1, 8, func_08907780, func_089A4F00, 0); t->arr = 0; } if (t->f0) { File_Free(*(void **)t->f0); Mem_Free(t->f0); } Mem_Free(t); } else if (t->ref > 1) t->ref--; }
