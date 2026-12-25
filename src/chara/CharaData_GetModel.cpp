#include "game/chara_data_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
int Model_Load(int, int, int, int);
int Model_InitFrom(int, int, int, int);

int CharaData_GetModel(Actor *actor, Model *model, int arg2, int arg3)
{
    int temp_a3;

    temp_a3 = arg3 & 0xFF;
    if (((int)actor) != 0) {
        Model_InitFrom((int)model, ((int)actor) + 0x20, 8, temp_a3);
        return 1;
    }
    Model_Load((int)model, arg2, 0, temp_a3);
    return 1;
}

#ifdef __cplusplus
}
#endif
