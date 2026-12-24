#include "game/funcs.h"
#include "game/protos.h"
typedef struct {
    void *data;
    unsigned int size;
} AssetBuffer;

typedef struct {
    char pad[0xB0];
    char sequence[0x10];
    int step;
    char gap[8];
    AssetBuffer buffer;
} Menu;

extern AssetBuffer g_SvtSelectText;
extern char SvtSelect_UpdateOpen_method[1];
extern char SvtSelect_Unload_method[1];
extern char D_089BA2D8[1];
extern char D_089BA26C[1];
extern char D_089BA290[1];
extern char D_089BA2B4[1];
extern void SvtSelect_SetState(void *, char *, int);
extern void SvtSelect_SetPhase(void *, int);
extern int LayoutRes_CenterScripts(int);

void SvtSelect_LoadAssets(Menu *menu)
{
    int step = menu->step;
    switch (step) {
    case 0:
        g_SvtSelectText.data = 0;
        g_SvtSelectText.size = 0;
        if (!LayoutRes_Load(D_089BA26C, 0x402, (void *)1) ||
            !ResTable_Add(D_089BA290, 0x400) ||
            !TexBank_Load(D_089BA2B4, 0x296, 0)) {
            SvtSelect_SetState(menu->sequence, SvtSelect_Unload_method, 0);
        } else {
            if (!LayoutRes_CenterScripts(0x402)) {
                SvtSelect_SetState(menu->sequence, SvtSelect_Unload_method, 0);
                return;
            }
            SvtSelect_SetPhase(menu->sequence, 1);
        }
        break;
    case 1:
        if (!FileRef_Load(D_089BA2D8, &g_SvtSelectText.data, &g_SvtSelectText.size)) {
            SvtSelect_SetState(menu->sequence, SvtSelect_Unload_method, 0);
        } else {
            FileRef_Set(&menu->buffer, g_SvtSelectText.data, g_SvtSelectText.size);
            SvtSelect_SetState(menu->sequence, SvtSelect_UpdateOpen_method, 0);
        }
        break;
    }
}
