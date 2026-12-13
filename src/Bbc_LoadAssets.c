#include "game/layout.h"

typedef struct {
    char pad[0x10];
    int step;
} AssetSequence;

typedef struct StateHandler StateHandler;

extern void *LayoutRes_Load(const char *, int, int);
extern int func_088E5674(const char *, int);
extern int TexBank_Load(const char *, int, int);
extern unsigned int D_08A29338;
extern void func_088B67B0(Layout *, int, int, int, int, int);

typedef struct {
    char pad[0x50];
    Layout layout;
    AssetSequence sequence;
} Menu;

extern const char D_089B2BF0[1];
extern const char D_089B2C08[1];
extern const char D_089B2C24[1];
extern const StateHandler D_089B2BD0;
extern const StateHandler D_089B2BC0;
extern void func_089A01D8(AssetSequence *, const StateHandler *, unsigned char);
extern void func_089A0218(AssetSequence *, int);

void Bbc_LoadAssets(Menu *menu)
{
    switch (menu->sequence.step) {
    case 0: {
        if (!LayoutRes_Load(D_089B2BF0, 0x444, 1)) {
            func_089A01D8(&menu->sequence, &D_089B2BD0, 0);
            return;
        }
        if (!func_088E5674(D_089B2C08, 0x444)) {
            func_089A01D8(&menu->sequence, &D_089B2BD0, 0);
            return;
        }
        if (!TexBank_Load(D_089B2C24, 0x194, 0)) {
            func_089A01D8(&menu->sequence, &D_089B2BD0, 0);
            return;
        }
        func_089A0218(&menu->sequence, 1);
        break;
    }
    case 1: {
        Layout *layout = &menu->layout;
        func_088B67B0(layout, 0x444, 0x444, 0x194, 1, 1);
        Layout_SetFlags(layout, D_08A29338);
        func_089A01D8(&menu->sequence, &D_089B2BC0, 0);
        break;
    }
    }
}
