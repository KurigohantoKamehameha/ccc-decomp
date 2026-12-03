extern "C" {
typedef struct Save { unsigned long long time; char p8[0x40 - 8]; int diff; char p44[0x70 - 0x44]; int money; } Save;
extern Save g_Save;

void Difficulty_GetRates(int *a, int *b)
{
    int x = 4, y = 2;
    switch (g_Save.diff) {
    case 0: x = 8; y = 4; break;
    case 1: x = 4; y = 2; break;
    case 2: x = 2; y = 1; break;
    case 3: x = 0; y = 0; break;
    }
    if (a) *a = x;
    if (b) *b = y;
}

}
