#include "game/chara_data_globals.h"

struct CharacterData;

extern "C" CharacterData *CharaData_Find(int k)
{
    for (DListNode *n = g_CharaDataList.next; n != &g_CharaDataList; n = n->next) {
        int *d = (int *)n->data;
        if (*d == k)
            return (CharacterData *)d;
    }
    return 0;
}
