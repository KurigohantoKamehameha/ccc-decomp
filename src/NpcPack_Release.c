typedef struct {
    char pad[8];
    int choice, phase;
} Save;
extern Save g_Save;
extern char D_089AEFAC[1], D_089AEFC8[1], D_089AEFE4[1], D_089AF000[1], D_089AF01C[1],
    D_089AF038[1], D_089AF054[1], D_089AF070[1];
extern void Pak_ReleaseByName(char *), Pak_Release(char *);
void NpcPack_Release(void)
{
    Save *s = &g_Save;
    char *p = 0;
    switch (s->phase) {
    case 0:
        if (!s->choice)
            p = D_089AEFAC;
        else if (s->choice == 1)
            p = D_089AEFC8;
        break;
    case 1:
        if (!s->choice)
            p = D_089AEFE4;
        else if (s->choice == 1)
            p = D_089AF000;
        break;
    case 2:
        if (!s->choice)
            p = D_089AF01C;
        else if (s->choice == 1)
            p = D_089AF038;
        break;
    case 3:
        if (!s->choice)
            p = D_089AF054;
        else if (s->choice == 1)
            p = D_089AF070;
        break;
    }
    if (p) {
        Pak_ReleaseByName(p);
        Pak_Release(p);
    }
}
