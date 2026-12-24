extern "C" int FadeRect_Draw(int);
extern "C" int Layout_Draw(int);

extern "C" int Poem_Draw(int p0)
{
    FadeRect_Draw((p0 + 272));
    Layout_Draw((p0 + 80));
    int r2 = Layout_Draw((p0 + 176));
    return r2;
}
