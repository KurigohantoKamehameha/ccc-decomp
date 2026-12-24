#include "game/funcs.h"
#include "game/vec.h"
#include "game/title_screen.h"
#include "game/game_camera.h"
extern "C" GameCamera *g_Camera;

extern "C" Title *g_Title;
extern "C" void *g_Sound;
extern "C" int g_TitleEffectPack;
extern "C" int g_TitleText;
extern "C" int g_TitleTextSize;
extern "C" void GameCamera_SetMode(GameCamera *, int, int);
extern "C" void Sound_StopStream(void *);
extern "C" int EffectSystem_IsOpen(void);
extern "C" void EffectSystem_Close(void);
extern "C" void EffectSystem_RemovePack(void);
extern "C" void FileRef_Free(int *);
extern "C" void ResTable_Remove(int);
extern "C" void Mob_Delete(Mob *);
extern "C" void Frame_SetEffectsBeforeUi(int);

extern "C" void Title_Close(void)
{
    if (!g_Title)
        return;
    GameCamera_SetMode(g_Camera, 1, 0);
    Vec3W v;
    v.x = 0.0f;
    v.y = 100000.0f;
    v.z = 10.0f;
    (*(Vec3W *)&g_Camera->eye) = v;
    v.x = 0.0f;
    v.y = 10000.0f;
    v.z = 0.0f;
    (*(Vec3W *)&g_Camera->target) = v;
    Sound_StopStream(g_Sound);
    if (EffectSystem_IsOpen())
        EffectSystem_Close();
    if (g_TitleEffectPack) {
        EffectSystem_RemovePack();
        File_Free(g_TitleEffectPack);
        g_TitleEffectPack = 0;
    }
    FileRef_Free(&g_TitleText);
    g_TitleText = 0;
    g_TitleTextSize = 0;
    LayoutRes_Unload(0x43);
    LayoutRes_Unload(0x42);
    TexBank_Free(0x10E);
    ResTable_Remove(0x1B);
    Mob_Delete(g_Title->mob);
    Mob_Delete(g_Title->menuMob);
    g_Title->done = 1;
    g_Title = 0;
    Frame_SetEffectsBeforeUi(0);
}
