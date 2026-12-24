#include "game/actor_funcs.h"

extern "C" {
extern const char s_L_hand_pShape[1];
extern const char s_R_hand_pShape[1];
extern const char s_L_hand_gShape[1];
extern const char s_R_hand_gShape[1];
extern const char s_L_hand_aShape[1];
extern const char s_R_hand_aShape[1];
extern const char s_L_hand_bShape[1];
extern const char s_R_hand_bShape[1];
void Model_ShowMesh(Model *, const char *, int);

void Actor_SetHands(Actor *actor, int side, int shape, unsigned char hide)
{
    const char *names[8] = {
        s_L_hand_pShape, s_R_hand_pShape, s_L_hand_gShape, s_R_hand_gShape,
        s_L_hand_aShape, s_R_hand_aShape, s_L_hand_bShape, s_R_hand_bShape
    };
    for (int i = 0; i < 4; ++i)
        Model_ShowMesh(&actor->model, names[i * 2 + side], 0);
    if (!hide) {
        int index = shape * 2 + side;
        if (index >= 0 && (unsigned int)index < 8)
            Model_ShowMesh(&actor->model, names[shape * 2 + side], 1);
    }
}
}
