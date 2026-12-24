#include "game/save.h"
#include "game/funcs.h"

typedef struct {
    int active;
    char pad04[0x44];
    int kind;
    char pad4C[0x24];
    int state;
    int f74, f78, character, f80, f84, variant, f8C, f90, spawn, f98;
    char pad9C[8];
    int fA4;
    unsigned char fA8, fA9, fAA, skipPack, usePosition, useRotation, immediate, fAF, fB0, fB1;
} CharacterRequest;

extern int CharaPack_HasCharaId(int);
extern void CharaPack_Request(CharacterRequest *);
extern int CharaPack_IsRequestComplete(CharacterRequest *);
extern void CharaPackEntry_CreateActor(CharacterRequest *);

void CharaPackEntry_Setup(CharacterRequest *request, int arg74, int arg78, int character,
                   int kind, int arg80, int arg84, unsigned char argA8,
                   int argA4, int arg90, int arg98, int variant, int arg8C, int spawn,
                   unsigned char argA9, unsigned char argAA, unsigned char immediate,
                   unsigned char skipPack, unsigned char argB0, unsigned char argB1)
{
    request->f74 = arg74;
    request->f78 = arg78;
    request->character = character;
    request->kind = kind;
    request->f80 = arg80;
    request->f84 = arg84;
    request->fA4 = argA4;
    request->f90 = arg90;
    request->f98 = arg98;
    request->variant = variant;
    request->f8C = arg8C;
    request->spawn = spawn;
    request->fA8 = argA8;
    request->fA9 = argA9;
    request->fAA = argAA;
    request->immediate = immediate;
    request->skipPack = skipPack;
    request->fB0 = argB0;
    request->fB1 = argB1;
    switch (character) {
    case 152:
        request->variant = Var_Get(13);
        break;
    case 0: case 1:
        g_Save.playerOutfit = Var_Get(18);
        request->variant = g_Save.playerOutfit;
        break;
    case 17: case 18: case 19: case 20:
        g_Save.servantCostume = Var_Get(19);
        if (request->character == 20)
            g_Save.servantCostume = g_Save.servantCostume == 1 ? 0 : g_Save.servantCostume;
        g_Save.f3C = g_Save.servantCostume;
        request->variant = g_Save.servantCostume;
        break;
    case 2: request->variant = Var_Get(14); break;
    case 3: request->variant = Var_Get(15); break;
    case 4: request->variant = Var_Get(16); break;
    case 11: request->variant = Var_Get(17); break;
    default: request->variant = -1; break;
    }
    if (!request->immediate) {
        if (!CharaPack_HasCharaId(request->character) && !request->skipPack) {
            CharaPack_Request(request);
            if (CharaPack_IsRequestComplete(request)) CharaPackEntry_CreateActor(request);
            else request->state = 2;
        } else {
            if (Event_Get()) CharaPackEntry_CreateActor(request);
            else request->state = 2;
        }
    } else {
        CharaPackEntry_CreateActor(request);
    }
    request->active = 1;
}
