#include "game/event_res.h"

extern "C" {
extern void *g_Sound;
int SoundBank_FindByName(int);
int Sound_LoadBank(void *, int);

void EventRes_AddSoundBank(EventRes *o, int id, int tag)
{
    int i;
    char *q;
    int b;
    if (o->soundBankCount < 20) {
        i = 0;
        q = (char *)o;
        do {
            i++;
            if (((EventRes *)q)->soundBanks[0].handle < 0) {
                b = SoundBank_FindByName(id);
                if (b < 0)
                    return;
                if (!Sound_LoadBank(g_Sound, b))
                    return;
                i = o->soundBankCount;
                ((EventRes *)q)->soundBanks[0].handle = b;
                ((EventRes *)q)->soundBanks[0].id = tag;
                o->soundBankCount = i + 1;
                break;
            }
            q += 8;
        } while (i < 20);
    }
}
}
