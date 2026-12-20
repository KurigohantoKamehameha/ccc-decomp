typedef struct EventName {
    char name[128];
    unsigned char f80;
    int f84;
} EventName;
typedef struct Mgr {
    EventName a[15];
    EventName b[15];
} Mgr;
extern char D_089BD6F8[1];
void *memset(void *, int, unsigned int);
void *memcpy(void *, const void *, unsigned int);
unsigned int strlen(const char *);
int strcmp(const char *, const char *);
int sprintf(char *, const char *, ...);
void func_088D7268(void *owner, EventName *entry, const char *name, unsigned char type, int value);
void Pak_Request(char *, int, int, int, int);
void Event_RequestPak(Mgr *m, const char *name, int value, unsigned char type, unsigned char load) {
    char buf[256];
    int i, j;
    memset(buf, 0, 0xFF);
    memcpy(buf, name, strlen(name));
    sprintf(buf, D_089BD6F8, name);
    for (i = 0; i < 15; i++) {
        if (strcmp(buf, m->a[i].name) == 0 || strcmp(buf, m->b[i].name) == 0) return;
    }
    for (j = 0; j < 15; j++) {
        if (strlen(m->a[j].name) == 0) {
            func_088D7268(m, &m->a[j], buf, type, value);
            if (load) Pak_Request(m->a[j].name, 4, -1, 0, 0); else Pak_Request(m->a[j].name, 0, -1, 0, 0);
            return;
        }
    }
}
