#include "game/character_data.h"

int UvAnimPak_AddRef(int, int); int UvAnimPak_Load(int, void *);
int CharaData_GetUvAnimPak(struct CharacterData *data, int *out, int a, unsigned char flag)
{
    int r = 1;
    if (data && !flag && data->uvAnimPak) {
        *out = UvAnimPak_AddRef(data->uvAnimPak, a);
        return r;
    }
    *out = UvAnimPak_Load(a, 0);
    return r;
}
