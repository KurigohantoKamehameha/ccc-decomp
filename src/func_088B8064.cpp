#include "game/vec.h"

namespace {


struct Group;
struct Surface {
    void *resource;
    Group *group;
};
struct Layout {
    Surface *surface;
};

}

extern "C" Vec2A *func_08998730(Vec2A *, const Vec2A *, float);
extern "C" void Mob_SetPartScale(Group *, int, const Vec2A *);

static inline Vec2A ScaleOffset(const Vec2A &source, float factor)
{
    Vec2A offset;
    func_08998730(&offset, &source, factor);
    return offset;
}

extern "C" void func_088B8064(Layout *layout, int part, const Vec2A *position)
{
    if (layout->surface) {
        Group *group = layout->surface->group;
        Vec2A scaled = ScaleOffset(*position, 100.0f);
        Mob_SetPartScale(group, part, &scaled);
    }
}
