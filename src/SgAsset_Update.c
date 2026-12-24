#include "game/sg.h"

extern int Pak_Request(char *, int, int, int, int);
extern int Pak_PendingCount(void);
extern int TexBank_Load(char *, int, int);
extern void SgAsset_Release(SgAsset *);
void SgAsset_Update(SgAsset *s)
{
    switch (s->f10) {
    case 4:
        break;
    case 1:
        if (!Pak_Request(s->f0, 0, -1, 0, 0)) {
            s->f10 = 0;
            SgAsset_Release(s);
        } else
            s->f10++;
        break;
    case 2:
        if (!Pak_PendingCount())
            s->f10++;
        break;
    case 3:
        if (!TexBank_Load(s->f4, s->f14, 0)) {
            s->f10 = 0;
            SgAsset_Release(s);
        } else {
            s->f18 = 1;
            s->f10++;
        }
        break;
    }
}
