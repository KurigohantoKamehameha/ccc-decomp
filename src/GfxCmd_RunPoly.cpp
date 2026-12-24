#include "game/gfx_cmds.h"

extern "C" {
int Gfx_UseTexture(int);
int Gfx_BindTexture(int, int, int);
int sceGuDisable(int);
int sceGuDrawArray(...);
int sceGuEnable(int);
int sceGuTexFilter(int, int);
int sceGuTexFunc(int, int);

int GfxCmd_RunPoly(GfxPolyCmd *gfxPolyCmd)
{
    int temp_a0;
    int temp_a0_2;
    int temp_v0;

    temp_v0 = Gfx_UseTexture(gfxPolyCmd->texture);
    Gfx_BindTexture(temp_v0, gfxPolyCmd->blend, gfxPolyCmd->texture);
    if (temp_v0 == 0) {
        sceGuDisable(9);
    }
    temp_a0 = gfxPolyCmd->texture;
    if (temp_a0 == 0x10000) {
        sceGuTexFunc(0, 0);
    } else if (temp_a0 == 0x10003) {
        sceGuTexFilter(1, 1);
        sceGuTexFunc(0, 0);
    }
    sceGuDrawArray(4, 0x80019F, 4, 0, gfxPolyCmd->vertices);
    temp_a0_2 = gfxPolyCmd->texture;
    if (temp_a0_2 == 0x10000) {
        sceGuTexFunc(0, 1);
    } else if (temp_a0_2 == 0x10003) {
        sceGuTexFilter(0, 0);
        sceGuTexFunc(0, 1);
    }
    if (temp_v0 == 0) {
        sceGuEnable(9);
    }
    return 1;
}
}
