#ifdef __cplusplus
extern "C" {
#endif
int IfModel_LoadAssets(void *);
int IfModel_UpdateStub(void *);
int Mob_UpdateParts(int, int, int, int);
int Mob_Update(void *);
int Pak_PendingCount(int);

void IfModel_Update(void *model)
{
    int temp_a0;

    temp_a0 = (*(int *)((char *)model + 0x50));
    switch (temp_a0) {
    case 0:
        if (Pak_PendingCount(temp_a0) == 0) {
            IfModel_LoadAssets(model);
            (*(int *)((char *)model + 0x50)) = 0xA;
        case 10:
            Mob_Update((*(void **)((char *)model + 0x48)));
            Mob_UpdateParts((*(int *)((char *)((*(void **)((char *)model + 0x48))) + 4)), 0, 0, 0);
            IfModel_UpdateStub(model);
        }
        return;
    }
}

#ifdef __cplusplus
}
#endif
