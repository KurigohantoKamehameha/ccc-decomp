#include "game/funcs.h"
#include "game/protos.h"
#include "game/layout.h"
typedef struct { unsigned char index, active; } Request;
typedef struct { char *name; int id; } Pair;
typedef struct {
    char pad[0x50]; Layout layout; char seq[0x10];
    int state;
    Request request;
    char gap[10];
    int mode;
} State;
extern char D_089B531C[1], D_089B5324[1], D_089B532C[1], D_089B5334[1], EventUI_UpdateMain_method[1];
extern void Layout_Setup(Layout *, int, int, int, void *, int);
extern void Layout_SetLayer(Layout *, int);
extern void EventUI_PlayMotion(State *);
extern void EventUI_SetPhase(void *, int);
extern void EventUI_SetParam(void *, Request *, int);
extern void EventUI_SetState(void *, char *, void *);

static inline int ReadStep(const State *s, Request *request)
{
    request->index = s->request.index;
    request->active = s->request.active;
    return s->state;
}

void EventUI_UpdateOpen(State *s)
{
    Request request;
    switch (ReadStep(s, &request)) {
    case 0: {
        Layout *layout = &s->layout;
        Layout_Setup(layout, 0x438, 0x438, 0x134, 0, 1);
        Layout_SetLayer(layout, s->mode);
        Pair entries[4];
        entries[0].name = D_089B531C;
        entries[0].id = 0x134000C;
        entries[1].name = D_089B5324;
        entries[1].id = 0x134000C;
        entries[2].name = D_089B532C;
        entries[2].id = 0x134000C;
        entries[3].name = D_089B5334;
        entries[3].id = 0x134000C;
        unsigned int i = 0;
        do {
            Layout_SetPartNamed(layout, entries[i].name, entries[i].id);
            ++i;
        } while (i < 4);
        EventUI_PlayMotion(s);
        EventUI_SetPhase(s->seq, 1);
        break;
    }
    case 1:
        if (Layout_IsMotionStop(&s->layout)) {
            Request next;
            next.index = s->request.index;
            int active = 1;
            Request *out = &next;
            next.active = active;
            EventUI_SetParam(s->seq, out, active);
            EventUI_SetState(s->seq, EventUI_UpdateMain_method, 0);
        }
        break;
    }
}
