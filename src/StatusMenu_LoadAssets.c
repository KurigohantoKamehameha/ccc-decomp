#include "game/funcs.h"
#include "game/protos.h"
typedef struct {
    void *data;
    unsigned int size;
} AssetBuffer;

typedef struct {
    char pad[0xF80];
    AssetBuffer buffer;
    char gap[4];
    char sequence[0x10];
    int step;
} Menu;

extern AssetBuffer D_08B655B8;
extern char D_089BACD0[1];
extern char D_089BACF0[1];
extern char D_089BADF8[1];
extern char D_089BADA4[1];
extern char D_089BADC0[1];
extern char D_089BADDC[1];
extern void StatusMenu_SetState(void *, char *, int);
extern void StatusMenu_SetPhase(void *, int);
extern void CharaAssets_Request(void);

void StatusMenu_LoadAssets(Menu *menu)
{
    int step = menu->step;
    switch (step) {
    case 0:
        D_08B655B8.data = 0;
        D_08B655B8.size = 0;
        CharaAssets_Request();
        if (!LayoutRes_Load(D_089BADA4, 0x407, (void *)1) ||
            !ResTable_Add(D_089BADC0, 0x407) ||
            !TexBank_Load(D_089BADDC, 0x136, 0)) {
            StatusMenu_SetState(menu->sequence, D_089BACF0, 0);
        } else {
            StatusMenu_SetPhase(menu->sequence, 1);
        }
        break;
    case 1:
        if (!FileRef_Load(D_089BADF8, &D_08B655B8.data, &D_08B655B8.size)) {
            StatusMenu_SetState(menu->sequence, D_089BACF0, 0);
        } else {
            FileRef_Set(&menu->buffer, D_08B655B8.data, D_08B655B8.size);
            StatusMenu_SetState(menu->sequence, D_089BACD0, 0);
        }
        break;
    }
}
