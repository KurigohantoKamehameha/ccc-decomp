#include "game/funcs.h"
#include "game/layout.h"
void Layout_PlayMotion(Layout *, int, unsigned char, unsigned char);

typedef struct {
    char pad[0x10];
    int step;
} AssetSequence;

typedef struct StateHandler StateHandler;

extern int ResTable_Add(const char *, int);
extern unsigned int g_LayoutHidden;
extern void Layout_Setup(Layout *, int, int, int, int, int);

typedef struct {
    char pad[0x50];
    Layout layout;
    AssetSequence sequence;
} Menu;

extern const char D_089B2BF0[1];
extern const char D_089B2C08[1];
extern const char D_089B2C24[1];
extern const StateHandler Bbc_Unload_method;
extern const StateHandler Advice_UpdateMotion_method;
extern void Advice_SetState(AssetSequence *, const StateHandler *, unsigned char);
extern void Advice_SetPhase(AssetSequence *, int);

void Bbc_LoadAssets(Menu *menu)
{
    switch (menu->sequence.step) {
    case 0: {
        if (!LayoutRes_Load(D_089B2BF0, 0x444, 1)) {
            Advice_SetState(&menu->sequence, &Bbc_Unload_method, 0);
            return;
        }
        if (!ResTable_Add(D_089B2C08, 0x444)) {
            Advice_SetState(&menu->sequence, &Bbc_Unload_method, 0);
            return;
        }
        if (!TexBank_Load(D_089B2C24, 0x194, 0)) {
            Advice_SetState(&menu->sequence, &Bbc_Unload_method, 0);
            return;
        }
        Advice_SetPhase(&menu->sequence, 1);
        break;
    }
    case 1: {
        Layout *layout = &menu->layout;
        Layout_Setup(layout, 0x444, 0x444, 0x194, 1, 1);
        Layout_SetFlags(layout, g_LayoutHidden);
        Advice_SetState(&menu->sequence, &Advice_UpdateMotion_method, 0);
        break;
    }
    }
}
