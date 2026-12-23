#include "game/field_scene.h"

struct R { unsigned int f0; char p[0xC]; int f10; char q[0xC]; int f20, f24, f28; char r[8]; float f34, f38; char s[0xC]; unsigned int f48; char t[8]; float f54, f58; char u[0xC]; unsigned int f68; char v[0x184 - 0x6C]; int f184, f188, f18C; unsigned int f190; int f194, f198; };
struct Q { char p[0x88]; struct R *f88; };
struct S { char p[0xD4]; struct Q *fD4; };
struct T { char p[0x50]; struct S s; };

struct FieldScene *Field_Get(void); void RenderTask_Clear(struct R *); void RenderTask_BuildMatrix(struct S *, int, struct R *, void *);
void FieldScreen_StartFieldFade(int a, int b, int c){ struct FieldScene *f = Field_Get(); struct S *s; struct R *r; if (!f) return; if (!((struct T *)f->screenTask)) return; s = &((struct T *)f->screenTask)->s; r = s->fD4->f88; RenderTask_Clear(r); r->f20 = 2; r->f24 = 0x1E0; r->f28 = 0x110; r->f34 = 240.0f; r->f38 = 240.0f; r->f54 = 136.0f; r->f58 = 136.0f; r->f48 |= 0x80000000; r->f68 |= 0x80000000; r->f188 = a; r->f18C = b; r->f198 = c; r->f194 = 0; r->f184 = r->f188; r->f10 = 0xF; r->f190 |= 1; r->f0 |= 3; RenderTask_BuildMatrix(s, 0, r, 0); }
