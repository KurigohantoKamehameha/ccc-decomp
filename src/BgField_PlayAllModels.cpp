#include "game/bg_field.h"

#ifdef __cplusplus
extern "C" {
#else
typedef unsigned char bool;
#endif
typedef struct Elem { int flags; char pad0[0xC]; char sub[0x80]; void *f90; char pad1[0x88]; float f11C; char pad2[0xC]; float f12C; char pad3[0xA0]; bool f1D0; char pad4[0x6C0 - 0x1D1]; } Elem;

float Motion_GetLength(void *);
void Model_Update(void *);
static inline void SetLoop(Elem *e, unsigned char v) { e->f1D0 = v; }
static inline void SetPos(Elem *e, float v) { e->f12C = v; }
void BgField_PlayAllModels(BgField *c, bool back) {
    int i; Elem *e = 0;
    for (i = 0; i < 5; i++) {
        e = &((Elem *)c->models)[i];
        if (!e) continue;
        if (!(e->flags & 1)) continue;
        if (e->f90) {
            e->f11C = Motion_GetLength(e->f90) <= 0.0f ? Motion_GetLength(e->f90) : 0.0f;
            if (back) SetPos(e, 0.0f); else SetPos(e, 1.0f);
            Model_Update(e->sub);
        }
        SetLoop(e, back);
    }
}
#ifdef __cplusplus
}
#endif
