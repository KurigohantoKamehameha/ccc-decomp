typedef struct EventName {
    char name[128];
    unsigned char f80;
    int f84;
} EventName;
typedef struct Mgr {
    EventName a[15];
    EventName b[15];
    char pFF0[0x2CF8 - 0xFF0];
    unsigned char ready;
} Mgr;
typedef struct Cmd { int type; char data[0x3C]; int f40; int f44; } Cmd;
typedef struct File { int count; char p4[0xC]; Cmd cmds[1]; } File;
extern void *g_Sound;
extern char D_089BD888[];
unsigned int strlen(const char *);
void *memset(void *, int, unsigned int);
void *memcpy(void *, const void *, unsigned int);
int sprintf(char *, const char *, ...);
void func_088E430C(char *, char *);
void Path_StripExt(char *, char *);
File *File_Load(char *, int, int, int, int, int);
void func_088D6AF0(Mgr *, File *, int);
void func_088D6D7C(Mgr *, char *, int);
void func_088D6E70(Mgr *, char *, int);
void func_088D6F68(Mgr *, char *, int);
void func_088D6B38(Mgr *, char *, int);
void func_088D7010(Mgr *, char *, int);
void func_088D70AC(Mgr *, char *, int);
void func_088D7158(Mgr *, char *, int);
void func_088D72FC(Mgr *, int, int, int);
void func_088D721C(Mgr *, EventName *, EventName *);
void func_088D71E0(Mgr *, EventName *);
void Event_LoadFiles(Mgr *m)
{
    char name[256];
    char base[256];
    char path[256];
    int i;
    for (i = 0; i < 15; i++) {
        int key, j;
        Cmd *c;
        File *f;
        if (!strlen(m->a[i].name)) continue;
        if (m->a[i].f80 == 1) {
            for (j = 0; j < 15; j++) {
                if (!strlen(m->b[j].name)) {
                    func_088D721C(m, &m->b[j], &m->a[i]);
                    break;
                }
            }
            func_088D71E0(m, &m->a[i]);
            continue;
        }
        memset(name, 0, 0xFF);
        memset(base, 0, 0xFF);
        memset(path, 0, 0xFF);
        memcpy(name, m->a[i].name, strlen(m->a[i].name) + 1);
        func_088E430C(name, base);
        Path_StripExt(base, base);
        sprintf(path, D_089BD888, base);
        key = m->a[i].f84;
        f = File_Load(path, 0, 0, -1, 0, 0);
        if (!f) continue;
        func_088D6AF0(m, f, key);
        c = f->cmds;
        for (j = 0; j < f->count; j++, c++) {
            if (!c) continue;
            switch (c->type) {
            case 0:
                func_088D6D7C(m, c->data, key);
                break;
            case 2:
                func_088D6E70(m, c->data, key);
                break;
            case 1:
                func_088D6F68(m, c->data, key);
                break;
            case 3:
                func_088D6B38(m, c->data, key);
                break;
            case 4:
                func_088D7010(m, c->data, key);
                break;
            case 5:
                if (g_Sound) func_088D70AC(m, c->data, key);
                break;
            case 6:
                func_088D7158(m, c->data, key);
                break;
            case 7:
                if (m->ready) func_088D72FC(m, c->f40, c->f44, key);
                break;
            }
        }
        for (j = 0; j < 15; j++) {
            if (!strlen(m->b[j].name)) {
                func_088D721C(m, &m->b[j], &m->a[i]);
                break;
            }
        }
        func_088D71E0(m, &m->a[i]);
    }
}
