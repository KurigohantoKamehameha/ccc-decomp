#include "game/stl.h"
struct __attribute__((aligned(16))) V3 { float x, y, z; V3() {} V3(const V3 &o) : x(o.x), y(o.y), z(o.z) {} };
struct Ev { int key, f4, f8, fC, f10, f14, f18; V3 pos; unsigned char a, b; };
struct S { char p[0x98]; int f98; char q[0x125C - 0x9C]; List<Ev> l; Ev cur; void Del(List<Ev>::iterator &i) { i = l.erase(i); } };
extern "C" int func_08865804(S *s)
{
    if (s->l.size()) {
        List<Ev>::iterator it, old;
        it = s->l.begin();
        while (it != s->l.end()) {
            if ((*it).key == s->f98) {
                s->cur = Ev(*it);
                it = s->l.erase(it);
                return 1;
            } else if ((*it).key < s->f98)
                it = s->l.erase(it);
            else {
                old.node = it.node;
                ++it;
            }
        }
    }
    return 0;
}
