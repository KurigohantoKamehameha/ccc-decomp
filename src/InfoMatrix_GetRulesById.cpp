extern "C" int InfoMatPop_IdToIndex();
extern "C" int InfoMatrix_GetRules(int);

extern "C" int InfoMatrix_GetRulesById(void)
{
    int r0 = InfoMatPop_IdToIndex();
    int r1 = InfoMatrix_GetRules(r0);
    return r1;
}
