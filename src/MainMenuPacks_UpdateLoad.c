typedef struct { char a[0x80], t1[0x80], b[0x80], t2[0x80]; int id1, id2, state; } S;
extern int Pak_Request(char *, int, int, int, int);
extern int Pak_PendingCount(void);
extern int TexBank_Load(char *, int, int);
extern void MainMenuPacks_Release(void);
void MainMenuPacks_UpdateLoad(S *s)
{
    switch (s->state) {
    case 1:
        if (!Pak_Request(s->a, 0, -1, 0, 0) || !Pak_Request(s->b, 0, -1, 0, 0)) {
            s->state = 0;
            MainMenuPacks_Release();
        } else
            s->state++;
        break;
    case 2:
        if (!Pak_PendingCount())
            s->state++;
        break;
    case 3:
        if (TexBank_Load(s->t1, s->id1 >> 16, 0) && TexBank_Load(s->t2, s->id2 >> 16, 0))
            s->state++;
        break;
    case 4:
        break;
    }
}
