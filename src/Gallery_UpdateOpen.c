#include "game/vec.h"
#include "game/layout.h"

typedef struct { int a,b,c,d,e,f,g; unsigned char mode, active; } Request;
typedef struct {
    int a, b;
} Pair;
typedef struct {
    char pad[0x50]; Layout layout;
    Vec2A point;
    char gap[0x18];
    int type;
    char gapDC[8];
    int flags, active;
    char gapEC[0x14], seq[0x10];
    int state;
    Request request;
} State;
extern Pair D_089B6240[5];
extern char Gallery_UpdateSelect_method[1];
extern void Layout_Setup(Layout *, int, int, int, int, int), Layout_SetPartNamed(void *, int, int),
    Layout_PlayMotion(void *, int, int, void *), Gallery_SetPhase(void *, int),
    Gallery_SetState(void *, char *, void *);
extern int Layout_IsMotionStop(Layout *);
extern int g_SurfaceHidden;
extern void Surface_SetResource(void *, int);
extern void Gallery_SetPage(State *, int);
extern void Layout_TryPlayMotion(Layout *, int, int, int);
void Gallery_UpdateOpen(State *s)
{
    Request request;
    Request *snapshot = &request;
    request.a = s->request.a;
    request.b = s->request.b;
    request.c = s->request.c;
    request.d = s->request.d;
    request.e = s->request.e;
    request.f = s->request.f;
    request.g = s->request.g;
    request.mode = s->request.mode;
    request.active = s->request.active;
    switch (s->state) {
    case 0:
        {
            Vec2A origin;
            origin.y = origin.x = 0.0f;
            s->point = origin;
            s->type = 14;
            Surface_SetResource(&s->point, -1);
            s->active = 1;
            s->flags |= g_SurfaceHidden;
            Layout_Setup(&s->layout, 0x448, 0x447, 0x2EE, 1, 1);
            unsigned int i = 0;
            Pair *entry = D_089B6240;
            do {
                Layout_SetPartNamed(&s->layout, entry->a, entry->b);
                i++;
                ++entry;
            } while (i < 5);
            Gallery_SetPage(s, 0);
            Layout_PlayMotion(&s->layout, 0, 1, 0);
            Gallery_SetPhase(s->seq, 1);
            break;
        }
    case 1:
        if (Layout_IsMotionStop(&s->layout)) {
            Layout_TryPlayMotion(&s->layout, 1, 1, 0);
            Gallery_SetState(s->seq, Gallery_UpdateSelect_method, 0);
        }
        break;
    }
}
