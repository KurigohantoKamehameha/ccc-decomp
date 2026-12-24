extern "C" {
#include "game/layout.h"
#include "game/progress.h"
}


struct C { unsigned char st; };

extern "C" void Progress_CallState(Progress *, Progress *);
extern "C" int Progress_IsState(Progress *, const char *);
extern "C" char Progress_UpdateMain_method[1];
extern "C" void Layout_Update(Layout *);
extern "C" void Progress_Close(void);

extern "C" void Progress_Update(Progress *s)
{
    Progress *m = ((Progress *)&s->state);
    Progress_CallState(m, s);
    if (Progress_IsState(m, Progress_UpdateMain_method) != 0) {
        Layout_Update(&s->layout);
    }
    C *c = ((C *)&s->params);
    if (c->st == 1) Progress_Close();
}
