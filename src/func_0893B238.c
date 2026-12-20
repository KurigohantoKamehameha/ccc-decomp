#include "game/funcs.h"
#include "game/protos.h"
typedef struct __attribute__((aligned(16))) M { float m[16]; } M;
typedef struct __attribute__((aligned(16))) V2 { float x, y; } V2;
typedef struct Cam { float scale; char p4[0xC]; V2 pos; } Cam;
typedef struct B { unsigned int flags; char p4[0x34]; float f38; char p3C[0x1C]; float f58; char p5C[0x1C]; float f78; } B;
extern Cam *D_08A297A0;
extern M D_08B69B80;
static __inline V2 V2_Sub(float ax, float ay, float bx, float by) { V2 r; r.x = ax - bx; r.y = ay - by; return r; }
void func_0893B238(M *m, B *b)
{
    if (b->flags & 0x20) {
        V2 d, e;
        Cam *c = D_08A297A0;
        float x = m->m[12];
        e = V2_Sub(x, m->m[13], c->pos.x, c->pos.y);
        d = e;
        m->m[12] = d.x;
        m->m[13] = d.y;
        if (D_08A297A0->scale != 1.0f) Vfpu_Mat4Mul(m, &D_08B69B80, m);
        b->f38 = m->m[12];
        b->f58 = m->m[13];
        b->f78 = m->m[14];
    }
}
