#include "game/chara_id_funcs.h"

extern "C" int g_CharaSoundBanks[30][2];

struct Table {
    int v[30][2];

    Table()
    {
        for (int i = 0; i < 30; i++)
            for (int j = 0; j < 2; j++)
                v[i][j] = g_CharaSoundBanks[i][j];
    }

    int F(int id)
    {
        for (int i = 0; i < 30; i++)
            if (v[i][0] == id)
                return v[i][1];
        return -1;
    }

    int Find(int id)
    {
        int r = -1;
        for (int i = 0; i < 30; i++)
            if (v[i][0] == id) {
                r = v[i][1];
                break;
            }
        return r;
    }

    int Find2(int id)
    {
        int r;
        int i;
        for (i = 0; i < 30; i++)
            if (v[i][0] == id) {
                r = v[i][1];
                goto e;
            }
        r = -1;
    e:
        return r;
    }

    int Find3(int id)
    {
        for (int i = 0; i < 30; i++)
            if (v[i][0] == id) {
                return v[i][1];
            }
        return -1;
    }
};

int CharaId_GetSoundBank(int id)
{
    int r = -1;
    if (id >= 0 && id < 0x2F) {
        static Table t;
        r = t.F(id);
    } else if (id >= 0x39 && id < 0x98)
        r = 0x3E;
    return r;
}
