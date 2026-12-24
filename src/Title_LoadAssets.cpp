#include "game/save.h"
#include "game/game_camera.h"
#include "game/vec_copy.h"
#include "game/effect_system_funcs.h"
#include "game/file_funcs.h"
#include "game/file_ref_funcs.h"
#include "game/frame_funcs.h"
#include "game/game_camera_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/mem_funcs.h"
#include "game/mob_funcs.h"
#include "game/res_table_funcs.h"
#include "game/save_funcs.h"
#include "game/sound_funcs.h"
#include "game/tex_bank_funcs.h"
#include "game/title_funcs.h"
extern "C" GameCamera *g_Camera;
extern "C" {
extern void *g_Title;
extern int g_TitleText, g_TitleTextSize;
extern void *g_TitleEffectPack;
extern void *g_Sound;
extern char s_interface_title_title_main_dat[1], s_interface_title_title_bg_dat[1], s_interface_title_0000_txb[1],
    s_interface_title_0001_mob[1], s_interface_title_msg_bin[1], s_effect_field_ef_title_efp[1];
void EffectSystem_AddPack(void *, int, int);

inline unsigned char Se()
{
    return g_Save.config.bgmVolume;
}

inline unsigned char Bg()
{
    return g_Save.config.voiceVolume;
}

struct Snd {
    void Se(unsigned char v) { Sound_SetBgmLevel((Sound *)this, v); }

    void Bg(unsigned char v) { Sound_SetVoiceLevel((Sound *)this, v); }
};

inline Snd *g_Snd()
{
    return (Snd *)g_Sound;
}

void Title_LoadAssets(void)
{
    Pos3W pos;
    pos.x = 240.0f;
    pos.y = 136.0f;
    pos.z = 0.0f;
    if (!g_Title) {
        LayoutRes_Load(s_interface_title_title_main_dat, 0x43, (void *)1);
        LayoutRes_Load(s_interface_title_title_bg_dat, 0x42, (void *)1);
        TexBank_Load(s_interface_title_0000_txb, 0x10E, 0);
        ResTable_Add(s_interface_title_0001_mob, 0x1B);
        Mob_MoveRootParts(LayoutRes_Get(0x43, 1), (const Vec3A *)&pos);
        Mob_SetFrame(LayoutRes_Get(0x43, 1), 0x10E);
        Mob_SetPriority(LayoutRes_Get(0x43, 1), 6);
        Mob_MoveRootParts(LayoutRes_Get(0x42, 1), (const Vec3A *)&pos);
        Mob_SetFrame(LayoutRes_Get(0x42, 1), 0x10E);
        Mob_SetPriority(LayoutRes_Get(0x42, 1), 0);
        FileRef_Load((int)s_interface_title_msg_bin, (FileRef *)&g_TitleText, (int)&g_TitleTextSize);
        g_TitleEffectPack = File_Load(s_effect_field_ef_title_efp, 0, 0, -1, 0, 0);
        EffectSystem_AddPack(g_TitleEffectPack, 1, 0);
        if (g_Camera) {
            GameCamera_SetMode(g_Camera, 5, 0);
            Pos3W a;
            a.x = 0.0f;
            a.y = 0.0f;
            a.z = 10.0f;
            (*(Pos3W *)&g_Camera->eye) = a;
            a.z = 0.0f;
            (*(Pos3W *)&g_Camera->target) = a;
            GameCamera_SetFov(g_Camera, 0.7853982f);
            Pos3W c(0.0f, 0.0f, 0.0f);
            (*(Pos3W *)&g_Camera->angles) = c;
            GameCamera_SetRoll(g_Camera, 0.0f);
        }
        if (!EffectSystem_IsOpen())
            EffectSystem_Open();
        void *r = 0;
        void *p = Mem_New(0xB0);
        if (p) {
            Title_Ctor((State *)p);
            r = p;
        }
        g_Title = r;
        Title_CreateMobs((Title *)r);
        Save_Reset();
        g_Snd()->Se(g_Save.config.bgmVolume);
        g_Snd()->Bg(g_Save.config.voiceVolume);
        Frame_SetEffectsBeforeUi(1);
    }
}
}
