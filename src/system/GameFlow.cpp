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

void GameFlow_Update(SceneMgr *sceneMgr)
{
    if (sceneMgr->loadScene) {
        switch (sceneMgr->loadPhase) {
        case 2:
            sceneMgr->loadScene->Update();
            break;
        case 0:
            if (sceneMgr->loadScene->Open()) {
                sceneMgr->loadPhase++;
            }
            break;
        case 1:
            if (sceneMgr->loadScene->UpdateOpen()) {
                sceneMgr->loadPhase = 2;
            }
            break;
        case 3:
            sceneMgr->loadScene->Close();
            sceneMgr->loadPhase++;
            break;
        case 4:
            if (sceneMgr->loadScene->UpdateClose()) {
                if (sceneMgr->loadScene) {
                    delete sceneMgr->loadScene;
                    sceneMgr->loadScene = 0;
                }
                sceneMgr->loadPhase = 0;
            }
            break;
        }
    } else if (sceneMgr->scene) {
        switch (sceneMgr->phase) {
        case 2:
            sceneMgr->scene->Update();
            break;
        case 0:
            if (sceneMgr->scene->Open()) {
                sceneMgr->phase++;
            }
            break;
        case 1:
            if (sceneMgr->scene->UpdateOpen()) {
                if (sceneMgr->onOpened) {
                    sceneMgr->onOpened();
                }
                sceneMgr->phase = 2;
            }
            break;
        case 3:
            if (sceneMgr->onClose) {
                sceneMgr->onClose();
            }
            sceneMgr->scene->Close();
            sceneMgr->phase++;
            break;
        case 4:
            if (sceneMgr->scene->UpdateClose()) {
                Scene *next = sceneMgr->scene->NewNextState();
                if (next) {
                    sceneMgr->phase = 0;
                    if (sceneMgr->scene) {
                        delete sceneMgr->scene;
                        sceneMgr->scene = 0;
                    }
                    sceneMgr->scene = next;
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
