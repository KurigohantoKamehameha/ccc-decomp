extern "C" {
typedef struct Save { unsigned long long time; char p8[0x40 - 8]; int diff; char p44[0x70 - 0x44]; int money; } Save;
extern Save g_Save;
extern int Var_AddClamp(int, int, int, int);

void Money_Add(int n)
{
    int m = g_Save.money + n;
    g_Save.money = m;
    g_Save.money = m > 9999999 ? 9999999 : (m >= 0 ? m : 0);
    if (n > 0) Var_AddClamp(0x2F, n, 0, 999999999);
}

}
