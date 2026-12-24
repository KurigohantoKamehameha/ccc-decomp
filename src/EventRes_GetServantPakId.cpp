#include "game/save.h"
#include "game/event_res_funcs.h"

extern "C" {
int EventRes_GetServantPakId(EventRes *unused, int base, int n)
{
    int r = -1;
    int k = n;
    if (k >= 6 && k < 9) {
        int ch = g_Save.chosenServantId;
        if (ch == 0x11) {
            if (n == 6)
                r = base + 25;
            else if (n == 7)
                r = base + 30;
            else if (n == 8)
                r = base + 35;
        } else if (ch == 0x12) {
            if (n == 6)
                r = base + 40;
            else if (n == 7)
                r = base + 45;
            else if (n == 8)
                r = base + 50;
        } else if (ch == 0x13) {
            if (n == 6)
                r = base + 55;
            else if (n == 7)
                r = base + 60;
            else if (n == 8)
                r = base + 65;
        } else {
            if (n == 6)
                r = base + 70;
            else if (n == 7)
                r = base + 75;
            else if (n == 8)
                r = base + 80;
        }
    }
    return r;
}
}
