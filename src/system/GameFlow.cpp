#include "game/game_flow.h"
#include "game/game_flow_funcs.h"
#include "game/game_flow_globals.h"
#include "game/heap_funcs.h"
#include "game/mem_funcs.h"
#include "game/screen_state.h"
#include "game/title_state_funcs.h"

extern "C" {
extern char D_08A2B520[1];
extern void __record_needed_destruction(void *);
extern char D_08A21124[1];
}

int GameFlow_SetState(int (*fn)(void))
{
    if (fn)
        (*(int *)&g_GameFlow) = fn();
    return 1;
}

void GameFlow_UpdateCurrent(void)
{
    GameFlow_Update((SceneMgr *)((char *)&g_GameFlow));
}

void *GameFlow_Get(void)
{
    return ((char *)&g_GameFlow);
}

void GameFlow_SetOnClose(GameFlow *gameFlow, int x)
{
    gameFlow->onClose = x;
}

void GameFlow_SetOnOpened(GameFlow *gameFlow, int x)
{
    gameFlow->onOpened = x;
}

void GameFlow_RequestNext(GameFlow *gameFlow)
{
    if (gameFlow->phase == 0x3) {
        return;
    }
    if (gameFlow->phase == 0x4) {
        return;
    }
    gameFlow->phase = 0x3;
    return;
}

void GameFlow_SetLoadState(ScreenState *screenState, int (*fn)(void))
{
    if (screenState->phase == 0 && fn)
        screenState->phase = fn();
}

void GameFlow_CloseLoadState(GameFlow *gameFlow)
{
    if (gameFlow->loadPhase == 0x3) {
        return;
    }
    if (gameFlow->loadPhase == 0x4) {
        return;
    }
    gameFlow->loadPhase = 0x3;
    return;
}

GameFlow *GameFlow_Ctor(GameFlow *gameFlow)
{
    gameFlow->scene = 0;
    gameFlow->phase = 0;
    gameFlow->onClose = 0;
    gameFlow->onOpened = 0;
    gameFlow->loadScene = 0;
    gameFlow->loadPhase = 0;
    return gameFlow;
}

void GameFlow_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}

struct Scene {
    virtual ~Scene();
    virtual int Open();
    virtual int UpdateOpen();
    virtual void Update();
    virtual void Close();
    virtual int UpdateClose();
    virtual Scene *NewNextState();
};

struct SceneMgr {
    Scene *scene;
    int phase;
    void (*onClose)(void);
    void (*onOpened)(void);
    Scene *loadScene;
    int loadPhase;
};

void GameFlow_Update(SceneMgr *s)
{
    if (s->loadScene) {
        switch (s->loadPhase) {
        case 2:
            s->loadScene->Update();
            break;
        case 0:
            if (s->loadScene->Open()) {
                s->loadPhase++;
            }
            break;
        case 1:
            if (s->loadScene->UpdateOpen()) {
                s->loadPhase = 2;
            }
            break;
        case 3:
            s->loadScene->Close();
            s->loadPhase++;
            break;
        case 4:
            if (s->loadScene->UpdateClose()) {
                if (s->loadScene) {
                    delete s->loadScene;
                    s->loadScene = 0;
                }
                s->loadPhase = 0;
            }
            break;
        }
    } else if (s->scene) {
        switch (s->phase) {
        case 2:
            s->scene->Update();
            break;
        case 0:
            if (s->scene->Open()) {
                s->phase++;
            }
            break;
        case 1:
            if (s->scene->UpdateOpen()) {
                if (s->onOpened) {
                    s->onOpened();
                }
                s->phase = 2;
            }
            break;
        case 3:
            if (s->onClose) {
                s->onClose();
            }
            s->scene->Close();
            s->phase++;
            break;
        case 4:
            if (s->scene->UpdateClose()) {
                Scene *next = s->scene->NewNextState();
                if (next) {
                    s->phase = 0;
                    if (s->scene) {
                        delete s->scene;
                        s->scene = 0;
                    }
                    s->scene = next;
                }
            }
            break;
        }
    }
}

void GameFlow_InitGlobal(void)
{
    GameFlow_Ctor((GameFlow *)((char *)&g_GameFlow));
    __record_needed_destruction(D_08A2B520);
}

inline void *operator new(unsigned int, void *p)
{
    return p;
}

struct A {
    A() { TitleState_Ctor((int **)this); }

    int x[4];
};

struct R {
    A *p;

    R(A *q) : p(q) {}
};

void *GameFlow_New(void)
{
    A *z = 0;
    R r(z);
    void *m = Heap_NewTaggedOrFail(Heap_Get(3), 4, 2, 16, D_08A21124, 0x9E);
    A *res = r.p;
    if (m)
        res = new (m) A;
    return res;
}

void GameFlow_InitOnCloseStub(void)
{
}

void GameFlow_InitOnOpenedStub(void)
{
}
