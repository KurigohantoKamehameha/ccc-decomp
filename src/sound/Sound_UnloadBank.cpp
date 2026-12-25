#include "game/stl.h"
#include "game/file_funcs.h"
#include "game/mem_funcs.h"
#include "game/se_voice_funcs.h"

struct Bank {
    int f0;
    int f4;
    void *pbd;
    void *pbs;
    int id;
};

struct Sound {
    List<Bank *> l;
};

extern "C" int Sound_UnloadBank(Sound *sound, int id)
{
    if (!sound->l.size())
        return 0;
    int r = 0;
    List<Bank *>::iterator it;
    it = sound->l.begin();
    while (it != sound->l.end()) {
        if ((*it)->id == id) {
            SeVoice_UnbindBank((*it)->id);
            if ((*it)->pbd)
                File_Free((void *)(int)((*it)->pbd));
            if ((*it)->pbs)
                File_Free((void *)(int)((*it)->pbs));
            Mem_Free(*it);
            sound->l.erase(it);
            r = 1;
            break;
        }
        ++it;
    }
    return r;
}
