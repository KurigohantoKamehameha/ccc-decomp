extern "C" {
struct E { int used; char p[0xBC]; };
extern E *g_CharaPackEntries;
void CharaPackEntry_Setup(E *, int, int, int, int, int, int, unsigned char, int, int, int, int, int, int, unsigned char, unsigned char, unsigned char, unsigned char, unsigned char, unsigned char);
void CharaPack_Spawn(int a, int b, int c, int d, int f, int g, unsigned char h, int i, int j, int k, int l, int m, int n, unsigned char o, unsigned char p, unsigned char q, unsigned char r, unsigned char s, unsigned char t)
{
    for (int x = 0; x < 50; x++) {
        E *e = &g_CharaPackEntries[x];
        if (e->used == 0) {
            CharaPackEntry_Setup(e, a, b, c, d, f, g, h, i, j, k, l, m, n, o, p, q, r, s, t);
            break;
        }
    }
}
}
