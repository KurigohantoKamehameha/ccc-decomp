#ifdef __cplusplus
extern "C" {
#endif
extern unsigned char D_08A28478, D_08A28479;
extern int D_08A2847C;
extern void *Battle_Get(void);
extern void func_0884C938(void *);
extern void func_0884C8A4(void *);
void func_0883FCB0(void)
{
    unsigned char a = D_08A28478, b = D_08A28479;
    D_08A28478 = 0;
    D_08A28479 = 0;
    void *battle = Battle_Get();
    if (battle) {
        if (b)
            func_0884C938(battle);
        else if (a || D_08A2847C)
            func_0884C8A4(battle);
    }
}
#ifdef __cplusplus
}
#endif
