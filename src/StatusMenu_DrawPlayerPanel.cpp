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

struct StatusMenuPanel {
    Part top[2];
    Surface back;
    Part mid[2];
    Part low[2];
    Gauge left;
    Gauge right;
};

void StatusMenu_DrawPlayerPanel(StatusMenuPanel *panel)
{
    for (int i = 0; i < 2; i++)
        panel->top[i].draw();
    Surface_Draw(&panel->back);
    for (int i = 0; i < 2; i++)
        panel->mid[i].draw();
    for (int i = 0; i < 2; i++)
        panel->low[i].draw();
    Gauge_Draw(&panel->left);
    Gauge_Draw(&panel->right);
}
