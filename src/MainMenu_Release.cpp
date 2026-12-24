#include "game/layout.h"
#include "game/file_buf_funcs.h"
#include "game/gauge_funcs.h"
#include "game/layout_funcs.h"
#include "game/layout_set_funcs.h"
#include "game/main_menu_funcs.h"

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

void MainMenu_Release(int *menu)
{
    int i;
    FileBuf_Release((FileBuffer *)((char *)((O *)menu) + 0x480));
    LayoutSet_Release((Layout *)((O *)menu));
    for (i = 2; i >= 0; i--)
        Gauge_Release(&((O *)menu)->s.l[i]);
    Layout_Release((Layout *)&((O *)menu)->s.p[256]);
    Layout_Release((Layout *)&((O *)menu)->s.p[160]);
}
}
