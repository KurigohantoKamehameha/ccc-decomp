#include "game/funcs.h"
#include "game/vec.h"

struct Camera {
    char pad0[0x330];
    Vec3W near;
    Vec3W far;
};
struct Shop {
    char pad0[0x34];
    unsigned char dead;
    char pad35[0x2B];
    int mob0;
    int mob1;
};
extern "C" Shop *D_08A291F8;
extern "C" Camera *g_Camera;
extern "C" void *g_Sound;
extern "C" int D_08A29208;
extern "C" int D_08A29200;
extern "C" int D_08A29204;
extern "C" void GameCamera_SetMode(Camera *, int, int);
extern "C" void Sound_StopStream(void *);
extern "C" int EffectSystem_IsOpen(void);
extern "C" void EffectSystem_Close(void);
extern "C" void EffectSystem_RemovePack(void);
extern "C" void FileRef_Free(int *);
extern "C" void ResTable_Remove(int);
extern "C" void Mob_Delete(int);
extern "C" void func_0896C324(int);

extern "C" void func_088B4A94(void)
{
    if (!D_08A291F8) return;
    GameCamera_SetMode(g_Camera, 1, 0);
    Vec3W v;
    v.x = 0.0f;
    v.y = 100000.0f;
    v.z = 10.0f;
    g_Camera->far = v;
    v.x = 0.0f;
    v.y = 10000.0f;
    v.z = 0.0f;
    g_Camera->near = v;
    Sound_StopStream(g_Sound);
    if (EffectSystem_IsOpen()) EffectSystem_Close();
    if (D_08A29208) {
        EffectSystem_RemovePack();
        File_Free(D_08A29208);
        D_08A29208 = 0;
    }
    FileRef_Free(&D_08A29200);
    D_08A29200 = 0;
    D_08A29204 = 0;
    LayoutRes_Unload(0x43);
    LayoutRes_Unload(0x42);
    TexBank_Free(0x10E);
    ResTable_Remove(0x1B);
    Mob_Delete(D_08A291F8->mob0);
    Mob_Delete(D_08A291F8->mob1);
    D_08A291F8->dead = 1;
    D_08A291F8 = 0;
    func_0896C324(0);
}
