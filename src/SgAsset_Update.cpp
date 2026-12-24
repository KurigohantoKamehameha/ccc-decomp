#include "game/sg.h"

extern "C" {
extern int Pak_Request(char *, int, int, int, int);
extern int Pak_PendingCount(void);
extern int TexBank_Load(char *, int, int);
extern void SgAsset_Release(SgAsset *);

void SgAsset_Update(SgAsset *asset)
{
    switch (asset->step) {
    case 4:
        break;
    case 1:
        if (!Pak_Request((char *)asset->pakName, 0, -1, 0, 0)) {
            asset->step = 0;
            SgAsset_Release(asset);
        } else
            asset->step++;
        break;
    case 2:
        if (!Pak_PendingCount())
            asset->step++;
        break;
    case 3:
        if (!TexBank_Load((char *)asset->txbName, asset->bank, 0)) {
            asset->step = 0;
            SgAsset_Release(asset);
        } else {
            asset->loaded = 1;
            asset->step++;
        }
        break;
    }
}
}
