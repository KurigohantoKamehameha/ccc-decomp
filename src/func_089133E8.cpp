#include "game/funcs.h"
#include "game/stl.h"
struct Bank { int f0; int f4; void *pbd; void *pbs; int id; };
struct Snd { List<Bank *> l; };
extern "C" void func_08911074(int);
extern "C" int func_089133E8(Snd *s, int id)
{
    if (!s->l.size())
        return 0;
    int r = 0;
    List<Bank *>::iterator it;
    it = s->l.begin();
    while (it != s->l.end()) {
        if ((*it)->id == id) {
            func_08911074((*it)->id);
            if ((*it)->pbd)
                File_Free((int)((*it)->pbd));
            if ((*it)->pbs)
                File_Free((int)((*it)->pbs));
            Mem_Free(*it);
            s->l.erase(it);
            r = 1;
            break;
        }
        ++it;
    }
    return r;
}
