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
void Gallery_UpdateOpen(State *gallery)
{
    Request request;
    Request *snapshot = &request;
    request.a = gallery->request.a;
    request.b = gallery->request.b;
    request.c = gallery->request.c;
    request.d = gallery->request.d;
    request.e = gallery->request.e;
    request.f = gallery->request.f;
    request.g = gallery->request.g;
    request.mode = gallery->request.mode;
    request.active = gallery->request.active;
    switch (gallery->state) {
    case 0:
        {
            Vec2A origin;
            origin.y = origin.x = 0.0f;
            gallery->point = origin;
            gallery->type = 14;
            Surface_SetResource(&gallery->point, -1);
            gallery->active = 1;
            gallery->flags |= g_SurfaceHidden;
            Layout_Setup(&gallery->layout, 0x448, 0x447, 0x2EE, 1, 1);
            unsigned int i = 0;
            Pair *entry = D_089B6240;
            do {
                Layout_SetPartNamed(&gallery->layout, entry->a, entry->b);
                i++;
                ++entry;
            } while (i < 5);
            Gallery_SetPage(gallery, 0);
            Layout_PlayMotion(&gallery->layout, 0, 1, 0);
            Gallery_SetPhase(gallery->seq, 1);
            break;
        }
    case 1:
        if (Layout_IsMotionStop(&gallery->layout)) {
            Layout_TryPlayMotion(&gallery->layout, 1, 1, 0);
            Gallery_SetState(gallery->seq, Gallery_UpdateSelect_method, 0);
        }
        break;
    }
}
