#include "game/ref.h"
#include "game/addr.h"
#include "game/load_wait_state_funcs.h"
#include "game/new_size.h"
#include "game/unsized.h"
#include "game/dispatch.h"
#include "game/game_flow.h"
#include "game/game_flow_funcs.h"
#include "game/game_flow_globals.h"
#include "game/heap_funcs.h"
#include "game/mem_funcs.h"
#include "game/screen_state.h"
#include "game/title_state_funcs.h"

extern "C" {
extern char D_08A2B520[UNSIZED];
extern void __record_needed_destruction(void *);
}

void GameFlow_StartLoadWait(void)
{
    GameFlow_SetLoadState((GameFlow *)GameFlow_Get(), (int (*)(void))LoadWaitState_New);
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

void GameFlow_SetOnClose(GameFlow *gameFlow, Addr callback)
{
    gameFlow->onClose = callback;
}

void GameFlow_SetOnOpened(GameFlow *gameFlow, Addr callback)
{
    gameFlow->onOpened = callback;
}

void GameFlow_RequestNext(GameFlow *gameFlow)
{
    if (gameFlow->phase == SCENE_CLOSE) {
        return;
    }
    if (gameFlow->phase == SCENE_CLOSING) {
        return;
    }
    gameFlow->phase = SCENE_CLOSE;
}

void GameFlow_SetLoadState(GameFlow *gameFlow, int (*fn)(void))
{
    if (gameFlow->loadScene == 0 && fn)
        gameFlow->loadScene = fn();
}

void GameFlow_CloseLoadState(GameFlow *gameFlow)
{
    if (gameFlow->loadPhase == SCENE_CLOSE) {
        return;
    }
    if (gameFlow->loadPhase == SCENE_CLOSING) {
        return;
    }
    gameFlow->loadPhase = SCENE_CLOSE;
}

GameFlow *GameFlow_Ctor(GameFlow *gameFlow)
{
    gameFlow->scene = 0;
    gameFlow->phase = SCENE_OPEN;
    gameFlow->onClose = 0;
    gameFlow->onOpened = 0;
    gameFlow->loadScene = 0;
    gameFlow->loadPhase = SCENE_OPEN;
    return gameFlow;
}

void GameFlow_Dtor(void *gameFlow, int flag)
{
    if (gameFlow && (flag & 1))
        Mem_Free(gameFlow);
}

struct Scene {
    VTABLE
    VIRTUAL_DTOR(Scene);
    VIRTUAL(2, int, Open, (), (void *), (self));
    VIRTUAL(3, int, UpdateOpen, (), (void *), (self));
    VIRTUAL(4, void, Update, (), (void *), (self));
    VIRTUAL(5, void, Close, (), (void *), (self));
    VIRTUAL(6, int, UpdateClose, (), (void *), (self));
    VIRTUAL(7, Scene *, NewNextState, (), (void *), (self));
};

struct SceneMgr {
    REF(Scene) scene;
    int phase;
    REF_FUNCTION(void, onClose, (void));
    REF_FUNCTION(void, onOpened, (void));
    REF(Scene) loadScene;
    int loadPhase;
};

void GameFlow_Update(SceneMgr *sceneMgr)
{
    if (sceneMgr->loadScene) {
        switch (sceneMgr->loadPhase) {
        case SCENE_RUNNING:
            sceneMgr->loadScene->Update();
            break;
        case SCENE_OPEN:
            if (sceneMgr->loadScene->Open()) {
                sceneMgr->loadPhase++;
            }
            break;
        case SCENE_OPENING:
            if (sceneMgr->loadScene->UpdateOpen()) {
                sceneMgr->loadPhase = SCENE_RUNNING;
            }
            break;
        case SCENE_CLOSE:
            sceneMgr->loadScene->Close();
            sceneMgr->loadPhase++;
            break;
        case SCENE_CLOSING:
            if (sceneMgr->loadScene->UpdateClose()) {
                if (sceneMgr->loadScene) {
                    delete sceneMgr->loadScene;
                    sceneMgr->loadScene = 0;
                }
                sceneMgr->loadPhase = SCENE_OPEN;
            }
            break;
        }
    } else if (sceneMgr->scene) {
        switch (sceneMgr->phase) {
        case SCENE_RUNNING:
            sceneMgr->scene->Update();
            break;
        case SCENE_OPEN:
            if (sceneMgr->scene->Open()) {
                sceneMgr->phase++;
            }
            break;
        case SCENE_OPENING:
            if (sceneMgr->scene->UpdateOpen()) {
                if (sceneMgr->onOpened) {
                    sceneMgr->onOpened();
                }
                sceneMgr->phase = SCENE_RUNNING;
            }
            break;
        case SCENE_CLOSE:
            if (sceneMgr->onClose) {
                sceneMgr->onClose();
            }
            sceneMgr->scene->Close();
            sceneMgr->phase++;
            break;
        case SCENE_CLOSING:
            if (sceneMgr->scene->UpdateClose()) {
                Scene *next = sceneMgr->scene->NewNextState();
                if (next) {
                    sceneMgr->phase = SCENE_OPEN;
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

inline void *operator new(NewSize, void *p)
{
    return p;
}

struct A {
    A() { TitleState_Ctor((REF(int) *)this); }

    int x[4];
};

struct R {
    REF(A) p;

    R(A *q) : p(q) {}
};

void *GameFlow_New(void)
{
    A *z = 0;
    R r(z);
    void *mem = Heap_NewTaggedOrFail(Heap_Get(HEAP_GAME), 4, 2, 16, HEAP_FILE, 0x9E);
    A *state = r.p;
    if (mem)
        state = new (mem) A;
    return state;
}

void GameFlow_InitOnCloseStub(void)
{
}

void GameFlow_InitOnOpenedStub(void)
{
}

void GameFlow_Init(void)
{
    GameFlow_SetState((int (*)(void))GameFlow_New);
    GameFlow_SetOnClose((GameFlow *)GameFlow_Get(), (Addr)GameFlow_InitOnCloseStub);
    GameFlow_SetOnOpened((GameFlow *)GameFlow_Get(), (Addr)GameFlow_InitOnOpenedStub);
}
