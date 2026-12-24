#include "game/event_file.h"

extern "C" {
void *memset(void *, int, unsigned int);
int sprintf(char *, const char *, ...);
extern char D_089BD720[1];

void EventRes_SetName(void *owner, EventFile *entry, const char *name, unsigned char type, int value)
{
    memset(entry->name, 0, sizeof(entry->name));
    sprintf(entry->name, D_089BD720, name);
    entry->deferred = type;
    entry->id = value;
}
}
