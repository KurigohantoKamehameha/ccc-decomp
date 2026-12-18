#include "game/save.h"

typedef struct {
    char data[0x60];
} Layout;

typedef struct {
    char pad00[0x3A0];
    Layout layouts[12];
} Screen;

extern int D_08B65540[1];

Layout *func_0889E5AC(Screen *screen, int kind)
{
    if (!D_08B65540[2]) return 0;
    if (kind == 6) {
        switch (g_Save.f38) {
        case 17: { Layout *base = screen->layouts; return base + 8; }
        case 18: { Layout *base = screen->layouts; return base + 9; }
        case 19: { Layout *base = screen->layouts; return base + 10; }
        case 20: { Layout *base = screen->layouts; return base + 11; }
        }
    } else {
        switch (kind) {
        case 0: { Layout *base = screen->layouts; return base + 0; }
        case 1: { Layout *base = screen->layouts; return base + 1; }
        case 2: { Layout *base = screen->layouts; return base + 2; }
        case 3: { Layout *base = screen->layouts; return base + 3; }
        case 4: { Layout *base = screen->layouts; return base + 4; }
        case 5: { Layout *base = screen->layouts; return base + 5; }
        case 7: { Layout *base = screen->layouts; return base + 6; }
        case 8: { Layout *base = screen->layouts; return base + 7; }
        }
    }
    return 0;
}
