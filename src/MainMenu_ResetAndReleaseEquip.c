#include "game/funcs.h"
typedef struct { int id; float time; } Request;
typedef struct {
    char pad[0x49C];
    unsigned char ready;
    char gap49D[0x17];
    char job[0x18];
    float time;
    unsigned char done;
} State;
extern State D_08B65000;
extern const char D_089B76B0[1];
extern void MainMenu_SetState(void *, const char *, void *);
extern void MainMenu_SetPhase(void *, void *);
extern void func_0888B3B8(void *);
extern void func_0888B3A0(void *);
extern void func_0888B388(void *);
extern void func_0888B370(void *);
extern void func_0888B334(void *);
extern void MainMenu_SetParam(void *, Request *);
extern void func_0888B300(void *);
extern void func_088A2AB4(void);
extern void MainMenuPacks_Release(void);
void MainMenu_ResetAndReleaseEquip(void)
{
    State *obj = &D_08B65000;
    char *base = (char *)obj;
    char *task = obj->job;
    Request request;
    obj->ready = 0;
    MainMenu_SetState(task, D_089B76B0, 0);
    MainMenu_SetPhase(task, 0);
    func_0888B3B8(base + 0x4B1);
    func_0888B3A0(base + 0x4B0);
    func_0888B388(base + 0x4AC);
    func_0888B370(base + 0x4A4);
    func_0888B334(base + 0x4A0);
    request.time = obj->time;
    request.id = -1;
    MainMenu_SetParam(task, &request);
    obj->done = 0;
    func_0888B300(base + 0x120);
    func_088A2AB4();
    MainMenuPacks_Release();
    Equip_ReleasePack();
}
