typedef struct EventName {
    char name[128];
    unsigned char f80;
    int f84;
} EventName;

void *memset(void *, int, unsigned int);
int sprintf(char *, const char *, ...);
extern char D_089BD720[1];

void EventRes_SetName(void *owner, EventName *entry, const char *name, unsigned char type, int value)
{
    memset(entry->name, 0, sizeof(entry->name));
    sprintf(entry->name, D_089BD720, name);
    entry->f80 = type;
    entry->f84 = value;
}
