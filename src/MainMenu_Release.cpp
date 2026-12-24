#include "game/layout.h"

extern "C" {
struct L {
    char p[0x40];
};

struct Sub {
    char p[0x340];
    struct L l[3];
};

struct O {
    char p[0x80];
    struct Sub s;
};

void FileBuf_Release(void *);
void LayoutSet_Release(struct O *);
void Gauge_Release(struct L *);
void Layout_Release(Layout *);

void MainMenu_Release(int *menu)
{
    int i;
    FileBuf_Release((char *)((O *)menu) + 0x480);
    LayoutSet_Release((O *)menu);
    for (i = 2; i >= 0; i--)
        Gauge_Release(&((O *)menu)->s.l[i]);
    Layout_Release((Layout *)&((O *)menu)->s.p[256]);
    Layout_Release((Layout *)&((O *)menu)->s.p[160]);
}
}
