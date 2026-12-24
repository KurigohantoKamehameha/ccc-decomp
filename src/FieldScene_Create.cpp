#include "game/funcs.h"
struct T;
extern "C" struct T *g_FieldScene;
extern "C" void FieldScene_Ctor(struct T *, unsigned char);
extern "C" void FieldScene_Init(struct T *);
extern "C" void Field_SetSkipNext(unsigned char);

extern "C" bool FieldScene_Create(unsigned char a)
{
    if (!g_FieldScene) {
        struct T *r = 0;
        struct T *p = (struct T *)Mem_New(0x210);
        if (p) {
            FieldScene_Ctor(p, a);
            r = p;
        }
        g_FieldScene = r;
        FieldScene_Init(g_FieldScene);
        Field_SetSkipNext(a);
    }
    return g_FieldScene != 0;
}
