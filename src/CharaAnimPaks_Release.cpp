#include "game/chara_anim_paks.h"

extern "C" void CharaAnimPaks_Delete(void *);

struct E {
    int a, b, c;
    ~E();

    void operator delete[](void *p) { CharaAnimPaks_Delete(p); }
};

inline E *Data(CharaAnimPaks *s)
{
    if (((E *)s->anims))
        return ((E *)s->anims);
    return 0;
}

extern "C" void CharaAnimPaks_Release(CharaAnimPaks *paks)
{
    if (((E *)paks->anims)) {
        delete[] Data(paks);
        paks->anims = 0;
    }
    paks->count = 0;
    paks->file = 0;
}
