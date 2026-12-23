#include "game/vec.h"

struct Res {
    int f0;
    void *group;
};
struct Layout {
    Res *res;
};
extern "C" int D_08A29360;
extern "C" Vec3W *func_088B8A24(Layout *, int);
extern "C" void Mob_SetPartOffset(void *, int, const Vec3W *);
extern "C" int func_088B74E4(Layout *, int, int);

extern "C" int func_088B7278(Layout *layout, int id, Vec3W *rect)
{
    Vec3W *r = func_088B8A24(layout, id);
    if (!r) return 0;
    *r = *rect;
    Mob_SetPartOffset(layout->res->group, id, rect);
    func_088B74E4(layout, id, D_08A29360);
    return 1;
}
