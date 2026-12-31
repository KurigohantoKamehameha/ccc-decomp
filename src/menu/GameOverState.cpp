#include "game/ref.h"
#include "game/field_state_funcs.h"
#include "game/flow_state_globals.h"
#include "game/game_over_funcs.h"
#include "game/game_over_state_funcs.h"
#include "game/heap_funcs.h"
#include "game/new_size.h"
#include "game/title_state_funcs.h"

extern "C" {
extern int GameOverState_vtable;
}

REF(int) * GameOverState_Ctor(REF(int) * state)
{
    *state = &GameOverState_vtable;
    return state;
}

template <class T> struct R {
    REF(T) p;

    R(T *q) : p(q) {}
};

struct P2 {
    int x;
    static inline void operator delete(void *p);
};

inline void P2::operator delete(void *p)
{
    Heap_FreeOrFail(Heap_Get(3), p);
}

struct T {
    REF(void) vt;

    static void operator delete(void *p) { Heap_FreeOrFail(Heap_Get(3), p); }
};

void GameOverState_Dtor(void *stateArg, int mode)
{
    T *state = (T *)stateArg;
    if (state) {
        state->vt = FlowState_vtable;
        if (mode & 1) {
            R<T> owned(state);
            Heap_FreeOrFail(Heap_Get(3), owned.p);
        }
    }
}

int GameOverState_Open(void)
{
    int gameOver = GameOver_Create();
    if (gameOver == 0) {
        return 0;
    }
    GameOver_Open();
    return 0x1;
}

int GameOverState_UpdateOpen(int unused0, int unused1, int unused2, int unused3)
{
    if (GameOver_UpdateOpen(unused0, unused1, unused2, unused3))
        return 1;
    return 0;
}

void GameOverState_Update(void)
{
}

void GameOverState_Close(int unused0, int unused1, int unused2, int unused3)
{
    GameOver_Close(unused0, unused1, unused2, unused3);
}

int GameOverState_UpdateClose(void)
{
    int isReleased = GameOver_UpdateClose();
    if (isReleased == 0) {
        return 0;
    }
    GameOver_Destroy();
    return 0x1;
}

inline void *operator new(NewSize, void *p)
{
    return p;
}

struct A {
    A() { TitleState_Ctor((REF(int) *)this); }

    int x[1];
};

struct B {
    B(int f) { FieldState_Ctor(this, f); }

    int x[2];
};

template <class T> struct NewNextStateR {
    REF(T) p;

    NewNextStateR() {}

    NewNextStateR(T *q) : p(q) {}
};

void *GameOverState_NewNextState(void)
{
    NewNextStateR<A> ra;
    NewNextStateR<B> rb;
    if (GameOver_GetResult() == 0) {
        B *z = 0;
        rb.p = z;
        void *m =
            Heap_NewTaggedOrFail(Heap_Get(3), 8, 2, 16, "p:/Game2/Fate/Fate//IePSPlib/System/IePSPMemory.h", 0x9E);
        B *res = rb.p;
        if (m)
            res = new (m) B(0);
        return res;
    } else {
        A *z = 0;
        ra.p = z;
        void *m =
            Heap_NewTaggedOrFail(Heap_Get(3), 4, 2, 16, "p:/Game2/Fate/Fate//IePSPlib/System/IePSPMemory.h", 0x9E);
        A *res = ra.p;
        if (m)
            res = new (m) A;
        return res;
    }
}
