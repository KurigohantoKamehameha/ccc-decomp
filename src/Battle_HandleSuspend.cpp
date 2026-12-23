#ifdef __cplusplus
extern "C" {
#endif
extern unsigned char D_08A28478, D_08A28479;
extern int D_08A2847C;
extern void *Battle_Get(void);
extern void Battle_OnResume(void *);
extern void Battle_OnSuspend(void *);
void Battle_HandleSuspend(void)
{
    unsigned char a = D_08A28478, b = D_08A28479;
    D_08A28478 = 0;
    D_08A28479 = 0;
    void *battle = Battle_Get();
    if (battle) {
        if (b)
            Battle_OnResume(battle);
        else if (a || D_08A2847C)
            Battle_OnSuspend(battle);
    }
}
#ifdef __cplusplus
}
#endif
