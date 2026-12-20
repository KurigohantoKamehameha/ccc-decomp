#include "game/funcs.h"
#include "game/protos.h"
extern "C" {

struct V4 { float x, y; int z, w; };
struct Sub { int f0; void *f4; };
struct Color { int c; };
struct Inner { V4 pos; char pad[0x20 - 0x10]; int color; };
struct Obj {
    char pad0[0x48];
    Sub *f48;
    int f4C;
    Inner f50;
    char pad1[0xA4 - 0x74];
    int fA4;
};
extern int D_08A294C4;
int func_088A2AE0(Obj *);
int func_088A2B1C(void);
void func_088BA104(Sub *, int, V4 *);
Color func_088BA054(Sub *, int);
void func_088B9680(Inner *);
void func_088E4AC0(void *, int, float, float);
void DayResult_DrawStats(Obj *);
void DayResult_Draw(Obj *o) {
    if (func_088A2AE0(o)) {
        Surface_SetResource(&o->f50, func_088A2B1C());
        V4 v;
        func_088BA104(o->f48, D_08A294C4, &v);
        v.x -= 136.0f;
        o->f50.pos = v;
        Color c = func_088BA054(o->f48, D_08A294C4);
        int cur = o->f50.color;
        o->f50.color = (((c.c >> 24) & 0xFF) << 24) | (((cur >> 16) & 0xFF) << 16) | (((cur >> 8) & 0xFF) << 8) | (cur & 0xFF);
        func_088B9680(&o->f50);
    }
    func_088E4AC0(o->f48->f4, 0, 0.0f, 0.0f);
    if (o->fA4 > 0 && o->fA4 < 2) {
        DayResult_DrawStats(o);
    }
}

}
