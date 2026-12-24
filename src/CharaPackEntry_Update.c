#include "game/chara_pack_entry.h"

int CharaPack_IsRequestComplete(struct CharaPackInfo *); void CharaPackEntry_CreateActor(struct CharaPackInfo *);
void CharaPackEntry_Update(struct CharaPackInfo *e){ switch (e->state) { case 0: break; case 1: break; case 2: if (CharaPack_IsRequestComplete(e)) { if (!e->fAF) CharaPackEntry_CreateActor(e); e->state = 3; } break; case 3: break; case 4: break; } }
