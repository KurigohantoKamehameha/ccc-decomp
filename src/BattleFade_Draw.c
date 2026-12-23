typedef struct S { int f0; int pad[3]; int f10; int f14; } S;
void BattleHud_FillRect(int, int, int, int, float, float, float, float);
void BattleFade_Draw(S *s)
{
    if (s->f0 >= 0) BattleHud_FillRect(s->f10, s->f14, 0, 0xD, 0.0f, 0.0f, 480.0f, 272.0f);
}
