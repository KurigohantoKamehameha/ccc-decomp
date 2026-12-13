#include "game/layout.h"

typedef struct {
    void *data;
    unsigned int size;
} AssetBuffer;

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

extern AssetBuffer D_08B65508;
extern void func_088B81F8(Layout *, int);
extern const char D_089B89E8[1];
extern const char D_089B8A08[1];
extern const char D_089B8A28[1];
extern const StateHandler D_089B89C8;
extern const StateHandler D_089B89B8;
extern void func_089A28EC(AssetSequence *, const StateHandler *, unsigned char);
extern void func_089A292C(AssetSequence *, int);

void Progress_LoadAssets(Menu *menu)
{
    switch (menu->sequence.step) {
    case 0: {
        D_08B65508.data = 0;
        D_08B65508.size = 0;
        if (!LayoutRes_Load(D_089B89E8, 0x443, 1)) {
            func_089A28EC(&menu->sequence, &D_089B89C8, 0);
        }
        if (!func_088E5674(D_089B8A08, 0x443)) {
            func_089A28EC(&menu->sequence, &D_089B89C8, 0);
        }
        if (!TexBank_Load(D_089B8A28, 0x192, 0)) {
            func_089A28EC(&menu->sequence, &D_089B89C8, 0);
        }
        func_089A292C(&menu->sequence, 1);
        break;
    }
    case 1: {
        Layout *layout = &menu->layout;
        func_088B67B0(layout, 0x443, 0x443, 0x192, 1, 1);
        Layout_SetFlags(layout, D_08A29338);
        func_088B81F8(layout, 1);
        func_089A28EC(&menu->sequence, &D_089B89B8, 0);
        break;
    }
    }
}
