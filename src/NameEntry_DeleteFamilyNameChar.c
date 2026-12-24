#include "game/funcs.h"
typedef struct {
    int index;
    char last[12], first[12], nick[12];
    unsigned char x, y;
} Request;

typedef struct {
    char pad[0x2A8];
    char state[0x14];
    Request request;
    char gap2E8[0x40];
    int first;
} Screen;

extern void NameEntry_SetParam(void *, Request *);
extern const char *g_NameEntryBlankChar;
extern void *memcpy(void *, const void *, unsigned);

void NameEntry_DeleteFamilyNameChar(Screen *s)
{
    if (s->first >= 0) {
        Request request;
        int i;
        request.index = s->request.index;
        for (i = 0; i < 12; ++i)
            request.last[i] = s->request.last[i];
        for (i = 0; i < 12; ++i)
            request.first[i] = s->request.first[i];
        for (i = 0; i < 12; ++i)
            request.nick[i] = s->request.nick[i];
        request.x = s->request.x;
        request.y = s->request.y;
        memcpy(&request.first[s->first * 2], g_NameEntryBlankChar, 2);
        --s->first;
        s->first = s->first < 0 ? 0 : s->first;
        NameEntry_SetParam(s->state, &request);
        Se_Play(5);
    }
}
