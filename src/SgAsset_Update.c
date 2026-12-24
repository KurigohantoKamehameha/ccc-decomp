#include "game/sg.h"

extern int Pak_Request(char *, int, int, int, int);
extern int Pak_PendingCount(void);
extern int TexBank_Load(char *, int, int);
extern void SgAsset_Release(SgAsset *);
void SgAsset_Update(SgAsset *s)
{
    switch (s->step) {
    case 4:
        break;
    case 1:
        if (!Pak_Request(s->pakName, 0, -1, 0, 0)) {
            s->step = 0;
            SgAsset_Release(s);
        } else
            s->step++;
        break;
    case 2:
        if (!Pak_PendingCount())
            s->step++;
        break;
    case 3:
        if (!TexBank_Load(s->txbName, s->bank, 0)) {
            s->step = 0;
            SgAsset_Release(s);
        } else {
            s->loaded = 1;
            s->step++;
        }
        break;
    }
}
