extern "C" int HuntingHud_DrawCounts(int, int, int, int);

extern "C" void HuntingHud_Draw(int a, int b, int c, int d)
{
    HuntingHud_DrawCounts(a, b, c, d);
}
