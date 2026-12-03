extern "C" {
typedef struct Save { unsigned long long time; char p8[0x40 - 8]; int diff; char p44[0x70 - 0x44]; int money; } Save;
extern Save g_Save;
extern const unsigned long long D_089A7A90;
extern const unsigned long long D_089A7A98;

void PlayTime_Tick(void)
{
    g_Save.time += D_089A7A90;
    if (g_Save.time > D_089A7A98) g_Save.time = D_089A7A98;
}

}
