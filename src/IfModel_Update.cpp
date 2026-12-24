#ifdef __cplusplus
extern "C" {
#endif
int IfModel_LoadAssets(void *);
int func_0887BCB0(void *);
int Mob_UpdateParts(int, int, int, int);
int Mob_Update(void *);
int Pak_PendingCount(int);

void IfModel_Update(void *arg0)
{
    int temp_a0;

    temp_a0 = (*(int *)((char *)arg0 + 0x50));
    switch (temp_a0) {
    case 0:
        if (Pak_PendingCount(temp_a0) == 0) {
            IfModel_LoadAssets(arg0);
            (*(int *)((char *)arg0 + 0x50)) = 0xA;
        case 10:
            Mob_Update((*(void **)((char *)arg0 + 0x48)));
            Mob_UpdateParts((*(int *)((char *)((*(void **)((char *)arg0 + 0x48))) + 4)), 0, 0, 0);
            func_0887BCB0(arg0);
        }
        return;
    }
}

#ifdef __cplusplus
}
#endif
