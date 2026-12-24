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

extern const char s_interface_bbc_bbc_dat[1];
extern const char s_interface_bbc_bbc_mot_mob[1];
extern const char s_interface_bbc_bbc_00_txb[1];
extern const StateHandler Bbc_Unload_method;
extern const StateHandler Advice_UpdateMotion_method;
extern void Advice_SetState(AssetSequence *, const StateHandler *, unsigned char);
extern void Advice_SetPhase(AssetSequence *, int);

void Bbc_LoadAssets(Menu *menu)
{
    switch (menu->sequence.step) {
    case 0: {
        if (!LayoutRes_Load(s_interface_bbc_bbc_dat, 0x444, 1)) {
            Advice_SetState(&menu->sequence, &Bbc_Unload_method, 0);
            return;
        }
        if (!ResTable_Add(s_interface_bbc_bbc_mot_mob, 0x444)) {
            Advice_SetState(&menu->sequence, &Bbc_Unload_method, 0);
            return;
        }
        if (!TexBank_Load(s_interface_bbc_bbc_00_txb, 0x194, 0)) {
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
