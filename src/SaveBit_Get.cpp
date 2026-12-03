extern "C" {
typedef struct Rec { unsigned int flat[0xA0 * 2]; char p[0xC80 - 0x500]; } Rec;
typedef struct Save { char p[0xF1C]; Rec rec[1]; } Save;
extern Save g_Save;
extern int g_Vars[];
inline int *VarPtr(int i) { return &g_Vars[i]; }

int SaveBit_Get(int a, int b, int c)
{
    Rec *r = &g_Save.rec[a];
    int w = b / 32;
    int s;
    if (w < 0 || w >= 2 || c < 0 || c >= 0xA0) return 0;
    s = b % 32;
    return r->flat[c * 2 + w] & (1 << s);
}

}
