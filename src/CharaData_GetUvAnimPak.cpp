#include "game/character_data.h"

extern "C" {
int UvAnimPak_AddRef(int, int);
int UvAnimPak_Load(int, void *);

int CharaData_GetUvAnimPak(struct CharacterData *data, int *out, int name, unsigned char flag)
{
    int r = 1;
    if (data && !flag && data->uvAnimPak) {
        *out = UvAnimPak_AddRef(data->uvAnimPak, name);
        return r;
    }
    *out = UvAnimPak_Load(name, 0);
    return r;
}
}
