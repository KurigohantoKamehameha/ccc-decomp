extern "C" {
struct E {
    int used;
    char p[0xBC];
};

extern E *g_CharaPackEntries;
void CharaPackEntry_Setup(E *, int, int, int, int, int, int, unsigned char, int, int, int, int, int, int, unsigned char,
    unsigned char, unsigned char, unsigned char, unsigned char, unsigned char);

void CharaPack_Spawn(int a, int b, int character, int kind, int f, int g, unsigned char h, int i, int j, int k,
    int variant, int m, int spawn, unsigned char o, unsigned char p, unsigned char immediate, unsigned char skipPack,
    unsigned char s, unsigned char t)
{
    for (int x = 0; x < 50; x++) {
        E *e = &g_CharaPackEntries[x];
        if (e->used == 0) {
            CharaPackEntry_Setup(
                e, a, b, character, kind, f, g, h, i, j, k, variant, m, spawn, o, p, immediate, skipPack, s, t);
            break;
        }
    }
}
}
