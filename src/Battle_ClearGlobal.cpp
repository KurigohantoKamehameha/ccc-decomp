#ifdef __cplusplus
extern "C" {
#endif
void Battle_ClearGlobalStub(void);
extern int g_Battle;

void Battle_ClearGlobal(void)
{
    g_Battle = 0;
    Battle_ClearGlobalStub();
}

#ifdef __cplusplus
}
#endif
