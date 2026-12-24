#include "game/funcs.h"
#include "game/actor.h"
extern "C" {

extern const char s_L_hand_pShape[1];
extern const char s_R_hand_pShape[1];
extern const char s_L_hand_gShape[1];
extern const char s_R_hand_gShape[1];
extern const char s_L_hand_aShape[1];
extern const char s_R_hand_aShape[1];
extern const char s_L_hand_bShape[1];
extern const char s_R_hand_bShape[1];


void Actor_SetHands(Actor *actor, int side, int shape, unsigned char hide)
{
    const char *names[8] = {
        s_L_hand_pShape, s_R_hand_pShape, s_L_hand_gShape, s_R_hand_gShape,
        s_L_hand_aShape, s_R_hand_aShape, s_L_hand_bShape, s_R_hand_bShape
    };
    for (int i = 0; i < 4; ++i) {
        Model_ShowMesh((int)(((char *)&actor->resource)), (void *)(names[i * 2 + side]), 0);
    }
    if (!hide) {
        unsigned int doubled = (unsigned int)shape * 2;
        shape = (int)(doubled + (unsigned int)side);
        if (shape >= 0 && (unsigned int)shape < 8) {
            unsigned int rowBytes = (unsigned int)doubled * sizeof(*names);
            unsigned int sideBytes = (unsigned int)side * sizeof(*names);
            const char *const *row = (const char *const *)((unsigned char *)&names + rowBytes);
            const char *const *slot = (const char *const *)(sideBytes + (unsigned int)row);
            Model_ShowMesh((int)(((char *)&actor->resource)), (void *)(*slot), 1);
        }
    }
}

}
