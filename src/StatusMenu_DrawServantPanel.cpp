#include "game/panel_surface.h"
#include "game/gauge_funcs.h"
#include "game/status_menu_funcs.h"
#include "game/surface_funcs.h"

struct Widget {
    char pad[0x44];
    virtual ~Widget();
    virtual void draw();
};

struct Part : Widget {
    int f48;
    int f4C;
};

struct Gauge {
    char pad[0x40];
};

struct Board {
    Part a[5];
    Part b[5];
    Part c[5];
    Part d[5];
    Part e[2];
    Surface back;
    Gauge left;
    Gauge right;
};

void StatusMenu_DrawServantPanel(Board *board)
{
    for (int i = 0; i < 5; i++) {
        board->a[i].draw();
        board->b[i].draw();
        board->c[i].draw();
        board->d[i].draw();
    }
    for (int i = 0; i < 2; i++)
        board->e[i].draw();
    Surface_Draw(&board->back);
    Gauge_Draw(&board->left);
    Gauge_Draw(&board->right);
}
