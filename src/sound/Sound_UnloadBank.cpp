#include "game/stl.h"
#include "game/file_funcs.h"
#include "game/mem_funcs.h"
#include "game/se_voice_funcs.h"

struct SoundBankEntry {
    int f0;
    int f4;
    void *header;
    void *body;
    int id;
};

struct SoundList {
    List<SoundBankEntry *> l;
};

extern "C" int Sound_UnloadBank(SoundList *sound, int id)
{
    if (!sound->l.size())
        return 0;
    int r = 0;
    List<SoundBankEntry *>::iterator it;
    it = sound->l.begin();
    while (it != sound->l.end()) {
        if ((*it)->id == id) {
            SeVoice_UnbindBank((*it)->id);
            if ((*it)->header)
                File_Free((*it)->header);
            if ((*it)->body)
                File_Free((*it)->body);
            Mem_Free(*it);
            sound->l.erase(it);
            r = 1;
            break;
        }
        ++it;
    }
    return r;
}
