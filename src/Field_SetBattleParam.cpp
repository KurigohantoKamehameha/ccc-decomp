struct BattleParam;
extern "C" void *Field_Get(int, int, int, int);
extern "C" void FieldScene_SetBattleParam(void *, int);

extern "C" void Field_SetBattleParam(BattleParam *battleParam, int b, int c, int d)
{
    void *p = Field_Get((int)battleParam, b, c, d);
    if (p)
        FieldScene_SetBattleParam(p, (int)battleParam);
}
