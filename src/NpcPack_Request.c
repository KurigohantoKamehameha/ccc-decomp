typedef struct {
    char pad[8];
    int choice, phase;
} Save;
extern Save g_Save;
extern char D_089AF08C[1], D_089AF0A4[1], D_089AF0BC[1], D_089AF0D4[1];
extern char D_089AF0EC[1], D_089AF104[1], D_089AF11C[1], D_089AF134[1];
extern void NpcPack_Release(void), func_08817A90(void);
extern int Pak_Request(const char *, int, int, void *, void *);
int NpcPack_Request(int phase)
{
    Save *save = &g_Save;
    if (save->phase == phase)
        return 0;
    func_08817A90();
    NpcPack_Release();
    char *path = 0;
    switch (phase) {
    case 0:
        if (!save->choice)
            path = D_089AF08C;
        else if (save->choice == 1)
            path = D_089AF0A4;
        break;
    case 1:
        if (!save->choice)
            path = D_089AF0BC;
        else if (save->choice == 1)
            path = D_089AF0D4;
        break;
    case 2:
        if (!save->choice)
            path = D_089AF0EC;
        else if (save->choice == 1)
            path = D_089AF104;
        break;
    case 3:
        if (!save->choice)
            path = D_089AF11C;
        else if (save->choice == 1)
            path = D_089AF134;
        break;
    }
    if (path) {
        Pak_Request(path, 0, -1, 0, 0);
        return 1;
    }
    return 0;
}
