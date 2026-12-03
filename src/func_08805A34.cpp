extern "C" {
typedef struct Rec { unsigned int bits[0xA0][2]; char p[0xC80 - 0x500]; } Rec;
typedef struct Save { char p[0x68]; int chapter; char q[0xF1C - 0x6C]; Rec rec[1]; } Save;
extern Save D_08AF5E18;
extern int func_08805944(void);

int func_08805A34(void)
{
    int v = func_08805944();
    if (v != -1) return v;
    switch (D_08AF5E18.chapter) {
    case 0x18: return 2;
    case 0x20: case 0x21: return 3;
    case 0x37: return 6;
    }
    return 0;
}

}
