struct CharacterData;
struct N {
    int *data;
    struct N *next;
};
extern "C" struct N g_CharaDataList;

extern "C" CharacterData *CharaData_Find(int k)
{
    for (struct N *n = g_CharaDataList.next; n != &g_CharaDataList; n = n->next) {
        int *d = n->data;
        if (*d == k)
            return (CharacterData *)d;
    }
    return 0;
}
