extern "C" int HuntingHud_DrawCounts(int, int, int, int);

extern "C" int HuntingHud_Draw(int a, int b, int c, int d)
{
    return HuntingHud_DrawCounts(a, b, c, d);
}
