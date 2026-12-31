#include "game/ref.h"


typedef struct GuCtx
{
    int f0;
    REF(unsigned int) stall;
    REF(unsigned int) current;
    int fC;
    int f10;
    char pad0[128];
    int f94;
    int f98;
    int f9C;
    int fA0;
    int fA4;
    int scissor_enable;
    int sx0;
    int sy0;
    int sx1;
    int sy1;
    int fBC;
    int fC0;
    int fC4;
    int fC8;
    int fCC;
    int fD0;
    int fD4;
    int near_plane;
    int far_plane;
    int depth_offset;
    int fragment_2x;
    int tfx;
    int tcc;
    int proj;
    int mapmode;
    int parent;
} GuCtx;
typedef struct GuState
{
    int inited;
    int f4;
    int display_on;
    int fC;
    int f10;
    unsigned int edram;
    int list0;
    int list1;
    int f20;
    int psm;
    int frame_width;
    int f2C;
    int disp_buffer;
    int depth_buffer;
    int depth_width;
    int f3C;
    int f40;
    unsigned int states;
    REF(struct GuCtx) ctx;
    GuCtx contexts[5];
} GuState;
extern GuState D_08AF2C84;
typedef struct 
{
    REF_FUNCTION(void, cb, (int, void *));
    int f4;
    unsigned short arr[16];
    int idx;
    int ev;
} S;
extern S D_08AF2C54;
void _sceGuResetGlobalVariables(void)
{
    int i;
    int empty = 4;
    GuCtx *c;
    int *parent;
    D_08AF2C84.f4 = 0;
    D_08AF2C84.frame_width = 0x1E0;
    D_08AF2C84.f2C = 0;
    D_08AF2C84.disp_buffer = 0;
    D_08AF2C84.depth_buffer = 0;
    D_08AF2C84.depth_width = 0;
    D_08AF2C84.display_on = 0;
    D_08AF2C84.f10 = 0;
    D_08AF2C84.ctx = 0;
    D_08AF2C84.states = 0;
    D_08AF2C84.psm = 1;
    D_08AF2C84.f40 = 0x110;
    D_08AF2C84.f3C = 0x1E0;
    D_08AF2C84.fC = -1;
    parent = &D_08AF2C84.contexts[0].parent;
    c = D_08AF2C84.contexts;
    for (i = 0; i < 5; i++, c++, parent += sizeof(GuCtx) / 4)
    {
        c->f0 = empty;
        c->f10 = 0;
        c->f94 = 0x64;
        c->f98 = 0;
        c->f9C = 1;
        c->fA0 = 0x1E0;
        c->fA4 = 0x110;
        c->scissor_enable = 0;
        c->sx0 = 0;
        c->sy0 = 0;
        c->sx1 = 0;
        c->sy1 = 0;
        c->near_plane = 0;
        c->far_plane = 1;
        c->depth_offset = 0;
        c->fBC = 0;
        c->fC0 = 0;
        c->fC4 = 0;
        c->fC8 = 0;
        c->fCC = 0;
        c->fD0 = 0;
        c->fD4 = 0xFFFF;
        c->fragment_2x = 0;
        c->tcc = 0;
        c->tfx = 0;
        c->proj = 0;
        c->mapmode = 0;
        *parent = -1;
    }
    D_08AF2C54.cb = 0;
    D_08AF2C54.f4 = 0;
}
