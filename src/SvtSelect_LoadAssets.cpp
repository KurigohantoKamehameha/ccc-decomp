#include "game/funcs.h"
#include "game/protos.h"
#include "game/svt_select.h"

extern "C" {
typedef struct AssetBuffer
{
    void *data;
    unsigned int size;
} AssetBuffer;

extern AssetBuffer g_SvtSelectText;
extern char SvtSelect_UpdateOpen_method[1];
extern char SvtSelect_Unload_method[1];
extern char s_interface_svtselect_msg_bin[1];
extern char s_interface_svtselect_svt_select_dat[1];
extern char s_interface_svtselect_svt_select_mob[1];
extern char s_interface_svtselect_svt_select_txb[1];
extern void SvtSelect_SetState(void *, char *, int);
extern void SvtSelect_SetPhase(void *, int);
extern int LayoutRes_CenterScripts(int);

void SvtSelect_LoadAssets(SvtSelect *menu)
{
    int step = menu->state.phase;
    switch (step) {
    case 0:
        g_SvtSelectText.data = 0;
        g_SvtSelectText.size = 0;
        if (!LayoutRes_Load(s_interface_svtselect_svt_select_dat, 0x402, (void *)1) ||
            !ResTable_Add(s_interface_svtselect_svt_select_mob, 0x400) ||
            !TexBank_Load(s_interface_svtselect_svt_select_txb, 0x296, 0)) {
            SvtSelect_SetState(((char *)&menu->state), SvtSelect_Unload_method, 0);
        } else {
            if (!LayoutRes_CenterScripts(0x402)) {
                SvtSelect_SetState(((char *)&menu->state), SvtSelect_Unload_method, 0);
                return;
            }
            SvtSelect_SetPhase(((char *)&menu->state), 1);
        }
        break;
    case 1:
        if (!FileRef_Load((int)s_interface_svtselect_msg_bin, &g_SvtSelectText.data, (int)&g_SvtSelectText.size)) {
            SvtSelect_SetState(((char *)&menu->state), SvtSelect_Unload_method, 0);
        } else {
            FileRef_Set(((AssetBuffer *)&menu->text), (int)g_SvtSelectText.data, g_SvtSelectText.size);
            SvtSelect_SetState(((char *)&menu->state), SvtSelect_UpdateOpen_method, 0);
        }
        break;
    }
}
}
