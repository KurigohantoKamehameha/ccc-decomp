typedef struct S { int f0; int pad[3]; int f10; int f14; } S;
void func_08859198(int, int, int, int, float, float, float, float);
void func_08859150(S *s)
{
    if (s->f0 >= 0) func_08859198(s->f10, s->f14, 0, 0xD, 0.0f, 0.0f, 480.0f, 272.0f);
}
