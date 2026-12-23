typedef struct { char p[0x80]; char path[0x80]; int pak, state; } S;
extern int Pak_Request(S *, int, int, int, int);
extern int Pak_PendingCount(void);
extern int TexBank_Load(char *, int, int);
extern void SgPack_Release(void);
void SgPack_UpdateLoad(S *s)
{
    switch (s->state) {
    case 4:
        break;
    case 1:
        if (!Pak_Request(s, 0, -1, 0, 0)) {
            s->state = 0;
            SgPack_Release();
        } else
            s->state++;
        break;
    case 2:
        if (!Pak_PendingCount())
            s->state++;
        break;
    case 3:
        if (TexBank_Load(s->path, s->pak >> 16, 0))
            s->state++;
        break;
    }
}
