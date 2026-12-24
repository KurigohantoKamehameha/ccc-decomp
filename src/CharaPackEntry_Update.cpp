#include "game/chara_pack_entry.h"

extern "C" {
int CharaPack_IsRequestComplete(struct CharaPackInfo *);
void CharaPackEntry_CreateActor(struct CharaPackInfo *);

void CharaPackEntry_Update(struct CharaPackInfo *info)
{
    switch (info->state) {
    case 0:
        break;
    case 1:
        break;
    case 2:
        if (CharaPack_IsRequestComplete(info)) {
            if (!info->fAF)
                CharaPackEntry_CreateActor(info);
            info->state = 3;
        }
        break;
    case 3:
        break;
    case 4:
        break;
    }
}
}
