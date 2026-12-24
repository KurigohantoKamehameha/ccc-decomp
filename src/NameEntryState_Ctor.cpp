#include "game/name_entry.h"
#include "game/state_of.h"

extern "C" MethodPtr D_089B84C0;
extern "C" void *memset(void *, int, unsigned int);

extern "C" StateOf<NameEntryParams> *NameEntryState_Ctor(StateOf<NameEntryParams> *s) {
    s->state.current = D_089B84C0;
    s->state.previous = D_089B84C0;
    s->state.phase = 0;
    s->params.index = 0;
    memset(s->params.givenName, 0, sizeof(s->params.givenName));
    memset(s->params.familyName, 0, sizeof(s->params.familyName));
    memset(s->params.nickName, 0, sizeof(s->params.nickName));
    s->params.tableColumn = 0;
    s->params.tableRow = 0;
    return s;
}
