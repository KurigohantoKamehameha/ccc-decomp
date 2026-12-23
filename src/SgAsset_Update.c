typedef struct { char *pak, *tex; int f8, fC, state, id; unsigned char loaded; } S;
extern int Pak_Request(char *, int, int, int, int);
extern int Pak_PendingCount(void);
extern int TexBank_Load(char *, int, int);
extern void SgAsset_Release(S *);
void SgAsset_Update(S *s)
{
    switch (s->state) {
    case 4:
        break;
    case 1:
        if (!Pak_Request(s->pak, 0, -1, 0, 0)) {
            s->state = 0;
            SgAsset_Release(s);
        } else
            s->state++;
        break;
    case 2:
        if (!Pak_PendingCount())
            s->state++;
        break;
    case 3:
        if (!TexBank_Load(s->tex, s->id, 0)) {
            s->state = 0;
            SgAsset_Release(s);
        } else {
            s->loaded = 1;
            s->state++;
        }
        break;
    }
}
