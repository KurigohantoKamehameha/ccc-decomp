#include "game/save.h"
#include "game/game_camera.h"
extern "C" GameCamera *g_Camera;
struct __attribute__((aligned(16))) V { float x, y, z; int w; V() {} V(float a, float b, float c) : x(a), y(b), z(c) {} };
extern "C" {
extern void *g_Title; extern int g_TitleText, g_TitleTextSize; extern void *g_TitleEffectPack; extern void *g_Sound;
extern char s_interface_title_title_main_dat[1], s_interface_title_title_bg_dat[1], s_interface_title_0000_txb[1], s_interface_title_0001_mob[1], s_interface_title_msg_bin[1], s_effect_field_ef_title_efp[1];
int LayoutRes_Load(void *, int, int); int TexBank_Load(void *, int, int); int ResTable_Add(void *, int); void *LayoutRes_Get(int, int);
void Mob_MoveRootParts(void *, V *); void Mob_SetFrame(void *, int); void Mob_SetPriority(void *, int); void FileRef_Load(void *, void *, void *);
void *File_Load(void *, int, int, int, int, int); void EffectSystem_AddPack(void *, int, int); void GameCamera_SetMode(GameCamera *, int, int); void GameCamera_SetFov(GameCamera *, float); void GameCamera_SetRoll(GameCamera *, float);
int EffectSystem_IsOpen(void); void EffectSystem_Open(void); void *Mem_New(unsigned); void Title_Ctor(void *); void Title_CreateMobs(void *); void Save_Reset(void);
void Sound_SetBgmLevel(void *, unsigned char); void Sound_SetVoiceLevel(void *, unsigned char); void func_0896C324(int);
inline unsigned char Se() { return g_Save.config.bgmVolume; }
inline unsigned char Bg() { return g_Save.config.voiceVolume; }
struct Snd { void Se(unsigned char v) { Sound_SetBgmLevel(this, v); } void Bg(unsigned char v) { Sound_SetVoiceLevel(this, v); } };
inline Snd *g_Snd() { return (Snd *)g_Sound; }
void Title_LoadAssets(void)
{
    V pos;
    pos.x = 240.0f;
    pos.y = 136.0f;
    pos.z = 0.0f;
    if (!g_Title) {
        LayoutRes_Load(s_interface_title_title_main_dat, 0x43, 1);
        LayoutRes_Load(s_interface_title_title_bg_dat, 0x42, 1);
        TexBank_Load(s_interface_title_0000_txb, 0x10E, 0);
        ResTable_Add(s_interface_title_0001_mob, 0x1B);
        Mob_MoveRootParts(LayoutRes_Get(0x43, 1), &pos);
        Mob_SetFrame(LayoutRes_Get(0x43, 1), 0x10E);
        Mob_SetPriority(LayoutRes_Get(0x43, 1), 6);
        Mob_MoveRootParts(LayoutRes_Get(0x42, 1), &pos);
        Mob_SetFrame(LayoutRes_Get(0x42, 1), 0x10E);
        Mob_SetPriority(LayoutRes_Get(0x42, 1), 0);
        FileRef_Load(s_interface_title_msg_bin, &g_TitleText, &g_TitleTextSize);
        g_TitleEffectPack = File_Load(s_effect_field_ef_title_efp, 0, 0, -1, 0, 0);
        EffectSystem_AddPack(g_TitleEffectPack, 1, 0);
        if (g_Camera) {
            GameCamera_SetMode(g_Camera, 5, 0);
            V a;
            a.x = 0.0f;
            a.y = 0.0f;
            a.z = 10.0f;
            (*(V *)&g_Camera->eye) = a;
            a.z = 0.0f;
            (*(V *)&g_Camera->target) = a;
            GameCamera_SetFov(g_Camera, 0.7853982f);
            V c(0.0f, 0.0f, 0.0f);
            (*(V *)&g_Camera->angles) = c;
            GameCamera_SetRoll(g_Camera, 0.0f);
        }
        if (!EffectSystem_IsOpen())
            EffectSystem_Open();
        void *r = 0;
        void *p = Mem_New(0xB0);
        if (p) {
            Title_Ctor(p);
            r = p;
        }
        g_Title = r;
        Title_CreateMobs(r);
        Save_Reset();
        g_Snd()->Se(g_Save.config.bgmVolume);
        g_Snd()->Bg(g_Save.config.voiceVolume);
        func_0896C324(1);
    }
}
}
