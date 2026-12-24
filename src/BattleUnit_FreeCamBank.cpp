#ifdef __cplusplus
extern "C" {
#endif
void CamBank_Delete(void *);
extern void *g_Camera;

void BattleUnit_FreeCamBank(void *arg0)
{
    (*(int *)((char *)g_Camera + 0x55C)) = 0;
    CamBank_Delete((*(void **)((char *)arg0 + 0x12EC)));
}

#ifdef __cplusplus
}
#endif
