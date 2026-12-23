struct T { unsigned f; char pad[0x140]; unsigned char a; };
struct S { int x; struct T *t; };
extern "C" void EffectModel_SetAlpha(struct S *s, float v){ if (s) { struct T *t = s->t; t->f |= 0x40; t->a = (int)(v * 255.0f); } }
