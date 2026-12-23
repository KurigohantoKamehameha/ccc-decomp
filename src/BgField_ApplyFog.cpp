#include "game/bg_field.h"

extern "C" {
typedef struct Cmd { int op; int a; float x; float y; } Cmd;

extern int *D_08B64DE0;
void RenderQueue_Select(int);
void RenderQueue_Flush(void);
inline void Put(BgField *o)
{
    float x = o->fogNear;
    float y = o->fogFar;
    int a = o->fogColor;
    Cmd *c = (Cmd *)*D_08B64DE0;
    c->op = 4;
    c->a = a;
    c->x = x;
    c->y = y;
    *D_08B64DE0 += 0x10;
    *(int *)*D_08B64DE0 = 0;
}
void BgField_ApplyFog(BgField *o)
{
    RenderQueue_Select(1);
    Put(o);
    RenderQueue_Select(0);
    Put(o);
    RenderQueue_Flush();
}

}
