extern "C" {
typedef struct Rec { unsigned int flat[0xA0 * 2]; char p[0xC80 - 0x500]; } Rec;
typedef struct Save { char p[0xF1C]; Rec rec[1]; } Save;
typedef struct G2 { int a; unsigned int f; char p8[0x1C - 8]; int area; } G2;
extern Save g_Save;

void SaveBit_Set(int a, int b, int c)
{
    Rec *r;
    int w, s;
    if (a == -1) return;
    r = &g_Save.rec[a];
    w = b / 32;
    if (w < 0 || w >= 2 || c < 0 || c >= 0xA0) return;
    s = b % 32;
    r->flat[c * 2 + w] |= 1 << s;
}

}
