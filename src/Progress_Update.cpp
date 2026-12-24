extern "C" {
#include "game/layout.h"
#include "game/progress.h"
}

struct C {
    unsigned char st;
};

extern "C" void Progress_CallState(Progress *, Progress *);
extern "C" int Progress_IsState(Progress *, const char *);
extern "C" char Progress_UpdateMain_method[1];
extern "C" void Layout_Update(Layout *);
extern "C" void Progress_Close(void);

extern "C" void Progress_Update(Progress *progress)
{
    Progress *m = ((Progress *)&progress->state);
    Progress_CallState(m, progress);
    if (Progress_IsState(m, Progress_UpdateMain_method) != 0) {
        Layout_Update(&progress->layout);
    }
    C *c = ((C *)&progress->params);
    if (c->st == 1)
        Progress_Close();
}
