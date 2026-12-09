struct Slot { int id; void *o; float f; int x; };
extern struct Slot D_08B6CB00[1];
int func_0895A574(void);
void func_0895A634(void *p){ int i; struct Slot *s = D_08B6CB00; for (i = 0; i < 36; i++, s++) { if (s->o == p) break; if (!s->o) { s->o = p; s->id = func_0895A574(); break; } } }
