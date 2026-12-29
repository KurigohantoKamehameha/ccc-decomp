#include "game/model_funcs.h"
#include "game/character_data.h"
#include "game/chara_data_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif

int CharaData_GetModel(CharacterData *data, Model *model, int path, int tagged)
{
    unsigned char tag = tagged;
    if (data) {
        Model_InitFrom(model, (Model *)data->resource, 8, tag);
        return 1;
    }
    Model_Load((unsigned int *)model, path, 0, tag);
    return 1;
}

#ifdef __cplusplus
}
#endif
