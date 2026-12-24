#include "game/layout.h"
#include "game/staff_roll.h"
extern "C" {

struct Ent {
    int id, frame, c;
};

extern void *g_StaffRollEffectPack;
extern int g_StaffRollMotionsA[3], g_StaffRollMotionsB[3];
extern Ent g_StaffRollEffects[7];
extern char s_interface_staffroll_staffroll_dat[1], s_interface_staffroll_staffroll_font_dat[1],
    s_interface_staffroll_staffroll_mob[1], s_interface_staffroll_staffroll_01_txb[1],
    s_interface_staffroll_staffroll_02_txb[1], s_interface_staffroll_staffroll_03_txb[1],
    s_effect_field_ef_staffroll_efp[1], StaffRoll_Unload_method[1], StaffRoll_UpdateMain_method[1];
int LayoutRes_Load(void *, int, int);
int TexBank_Load(void *, int, int);
int ResTable_Add(void *, int);
void *File_Load(void *, int, int, int, int, int);
void StaffRoll_SetState(void *, void *, int);
void StaffRoll_SetPhase(void *, int);
void EffectSystem_AddPack(void *, int, int);
int EffectSystem_IsOpen(void);
void EffectSystem_Open(void);
void Layout_Setup(Layout *, int, int, int, int, int);
void Layout_PlayMotion(Layout *, int, int, int);
void *EffectSystem_Create(int, int);
int ScreenFx_StartFade(int, int, int, int);
int ScreenFx_StartFieldFade(int, int, int);

void StaffRoll_LoadAssets(StaffRoll *roll)
{
    switch (roll->state.phase) {
    case 0:
        g_StaffRollEffectPack = 0;
        if (!LayoutRes_Load(s_interface_staffroll_staffroll_dat, 0x446, 1) ||
            !LayoutRes_Load(s_interface_staffroll_staffroll_font_dat, 0x449, 1)) {
            StaffRoll_SetState(((char *)&roll->state), StaffRoll_Unload_method, 0);
            return;
        }
        if (!ResTable_Add(s_interface_staffroll_staffroll_mob, 0x445)) {
            StaffRoll_SetState(((char *)&roll->state), StaffRoll_Unload_method, 0);
            return;
        }
        if (!TexBank_Load(s_interface_staffroll_staffroll_01_txb, 0x196, 0) ||
            !TexBank_Load(s_interface_staffroll_staffroll_02_txb, 0x197, 0) ||
            !TexBank_Load(s_interface_staffroll_staffroll_03_txb, 0x198, 0)) {
            StaffRoll_SetState(((char *)&roll->state), StaffRoll_Unload_method, 0);
            return;
        }
        g_StaffRollEffectPack = File_Load(s_effect_field_ef_staffroll_efp, 0, 0, -1, 0, 0);
        if (g_StaffRollEffectPack)
            EffectSystem_AddPack(g_StaffRollEffectPack, 1, 0);
        if (!EffectSystem_IsOpen())
            EffectSystem_Open();
        StaffRoll_SetPhase(((char *)&roll->state), 1);
        break;
    case 1:
        Layout *l = &roll->layout;
        Layout_Setup(l, 0x446, 0x445, 0x196, 1, 1);
        Layout_PlayMotion(l, roll->page[g_StaffRollMotionsA], 1, 0);
        Layout *m = &roll->layoutB0;
        Layout_Setup(m, 0x449, 0x445, 0x196, 1, 1);
        Layout_PlayMotion(m, roll->page[g_StaffRollMotionsB], 1, 0);
        for (unsigned int i = 0; i < 7; i++) {
            if (roll->frame == g_StaffRollEffects[i].frame && !roll->effectCount[roll->effects]) {
                roll->effectCount[roll->effects] = EffectSystem_Create(g_StaffRollEffects[i].id, 1);
                roll->effectCount++;
            }
        }
        ScreenFx_StartFade(0, 0, 0, 0);
        ScreenFx_StartFieldFade(0, 0, 0);
        StaffRoll_SetState(((char *)&roll->state), StaffRoll_UpdateMain_method, 0);
        break;
    }
}
}
