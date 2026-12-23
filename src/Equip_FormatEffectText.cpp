extern "C" {
struct Item { char p[0x34]; int cha; char q[0xC]; int number; };
extern char D_08A2E3A0[0x100];
extern char D_08A2E4A0[8];
extern char D_08A2E4A8[8];
extern const char D_089BB8FC[1], D_089BB904[1], D_089BB90C[1];
extern short *D_08A293DC;
void *memset(void *, int, unsigned int);
int sprintf(char *, const char *, ...);
int Number_CountDigits(int);
void func_0898CFF8(char *, const short *, unsigned int);
const char *ChaData_Text3(int);
const char *ChaData_Text4(int);
void Equip_FormatEffectText(Item *it, char **number, const char **a, const char **b)
{
    if (it) {
        int n = it->number;
        memset(D_08A2E3A0, 0, 0x100);
        memset(D_08A2E4A0, 0, 8);
        memset(D_08A2E4A8, 0, 8);
        if (Number_CountDigits(n) == 2) {
            sprintf(D_08A2E4A0, D_089BB8FC, n);
            D_08A2E4A0[0] -= '0';
            D_08A2E4A0[1] -= '0';
            const short *d0 = &D_08A293DC[D_08A2E4A0[0]];
            const short *d1 = &D_08A293DC[D_08A2E4A0[1]];
            func_0898CFF8(D_08A2E4A8, d0, 2);
            func_0898CFF8(D_08A2E4A8 + 2, d1, 2);
        } else {
            sprintf(D_08A2E4A0, D_089BB904, n);
            D_08A2E4A0[0] -= '0';
            D_08A2E4A0[1] -= '0';
            D_08A2E4A0[2] -= '0';
            const short *d0 = &D_08A293DC[D_08A2E4A0[0]];
            const short *d1 = &D_08A293DC[D_08A2E4A0[1]];
            const short *d2 = &D_08A293DC[D_08A2E4A0[2]];
            func_0898CFF8(D_08A2E4A8, d0, 2);
            func_0898CFF8(D_08A2E4A8 + 2, d1, 2);
            func_0898CFF8(D_08A2E4A8 + 4, d2, 2);
        }
        sprintf(D_08A2E3A0, D_089BB90C, D_08A2E4A8);
        *number = D_08A2E3A0;
        *a = ChaData_Text3(it->cha);
        *b = ChaData_Text4(it->cha);
    }
}
}
