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

void NameEntry_DeleteFamilyNameChar(Screen *screen)
{
    if (screen->first >= 0) {
        Request request;
        int i;
        request.index = screen->request.index;
        for (i = 0; i < 12; ++i)
            request.last[i] = screen->request.last[i];
        for (i = 0; i < 12; ++i)
            request.first[i] = screen->request.first[i];
        for (i = 0; i < 12; ++i)
            request.nick[i] = screen->request.nick[i];
        request.x = screen->request.x;
        request.y = screen->request.y;
        memcpy(&request.first[screen->first * 2], g_NameEntryBlankChar, 2);
        --screen->first;
        screen->first = screen->first < 0 ? 0 : screen->first;
        NameEntry_SetParam(screen->state, &request);
        Se_Play(5);
    }
}
