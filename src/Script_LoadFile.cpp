#include "game/script.h"

extern "C" {
void *File_Load(const char *, int, int, int, int, int);
void *memset(void *, int, int);

int Script_LoadFile(Script *s, const char *path)
{
    int *header;
    s->file = File_Load(path, 0, 0, -1, 0, 0);
    header = (int *)s->file;
    if (!header)
        return 0;
    s->owner = s;
    s->base = (char *)header;
    {
        int start = header[0];
        char *b0 = ((volatile Script *)s)->base;
        char *b1 = ((volatile Script *)s)->base;
        int exit;
        s->pc = (int *)(b0 + start);
        exit = header[1];
        s->frameCode = 0;
        s->exitCode = (int *)(b1 + exit);
    }
    s->f10 = 0;
    memset(s->regs, 0, 0x28);
    s->depth = 0;
    return 1;
}
}
