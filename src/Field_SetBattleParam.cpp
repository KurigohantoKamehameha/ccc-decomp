extern "C" void *Field_Get(int, int, int, int);
extern "C" void FieldScene_SetBattleParam(void *, int);

extern "C" void Field_SetBattleParam(int a, int b, int c, int d)
{
    void *p = Field_Get(a, b, c, d);
    if (p)
        FieldScene_SetBattleParam(p, a);
}
