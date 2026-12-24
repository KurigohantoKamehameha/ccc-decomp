#include "game/motion.h"
#include "game/motion_funcs.h"
extern "C" {
struct Item {
    char pad00[0x40];
    int a;
    int b;
    int c;
    int d;
};

struct Hdr {
    int f00;
    int count;
    int f08;
    int data;
    int flags;
};

void Motion_Relocate(Motion *o)
{
    int i;
    Item *it;
    Hdr *h = ((Hdr *)o->data);
    if (!(h->flags & 8)) {
        {
            int v = h->data;
            int r = 0;
            if (v)
                r = v + (int)&h->data;
            h->data = r;
        }
        h = ((Hdr *)o->data);
        it = (Item *)h->data;
        for (i = 0; i < h->count; i++, h = ((Hdr *)o->data)) {
            {
                int r = 0;
                int v = it[i].a;
                if (v)
                    r = v + (int)&it[i].a;
                it[i].a = r;
            }
            {
                int r = 0;
                int v = it[i].b;
                if (v)
                    r = v + (int)&it[i].b;
                it[i].b = r;
            }
            {
                int r = 0;
                int v = it[i].c;
                if (v)
                    r = v + (int)&it[i].c;
                it[i].c = r;
            }
            if (((Hdr *)o->data)->flags & 4) {
                {
                    int r = 0;
                    int v = it[i].d;
                    if (v)
                        r = v + (int)&it[i].d;
                    it[i].d = r;
                }
            }
        }
        h->flags |= 8;
    }
}
}
