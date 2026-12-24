#include "game/chara_data_funcs.h"
#include "game/model_funcs.h"

void CharaData_ReleaseModel(CharacterData *characterData, int a)
{
    Model_Unload((Model *)a);
}
