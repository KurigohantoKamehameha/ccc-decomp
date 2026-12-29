#include "game/character_data.h"
#include "game/chara_data_globals.h"
#include "game/chara_data_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif

void CharaData_FreeAll(void)
{
    DListNode *node;
    for (node = g_CharaDataList.next; node != &g_CharaDataList;) {
        CharacterData *data = (CharacterData *)node->data;
        DListNode *next = data->node.next;
        CharaData_Free(data);
        node = next;
    }
}

#ifdef __cplusplus
}
#endif
