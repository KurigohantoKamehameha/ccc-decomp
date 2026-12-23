typedef struct Info { int hasError, error; char message[0x200]; int f208; unsigned char f20C; int f210; unsigned char f214; int f218; char left[0x40]; char right[0x40]; } Info;
typedef struct Param { int size; char p4[0x30]; int mode; int err; char msg[0x200]; int flags; char p240[4]; char left[0x40]; char right[0x40]; } Param;
extern int g_SystemDialog;
void *memset(void *, int, unsigned int);
char *strcpy(char *, const char *);
void SaveData_SetSystemParams(int, Param *);
void MsgDialog_SetupParams(int unused, Param *p, Info info) {
    int size = sizeof(Param);
    memset(p, 0, sizeof(Param));
    SaveData_SetSystemParams(g_SystemDialog, p);
    p->size = size;
    if (info.hasError == 0) {
        p->mode = 0;
        p->err = info.error;
    } else {
        p->mode = 1;
        strcpy(p->msg, info.message);
        if (p->left[0]) strcpy(p->left, info.left);
        if (p->right[0]) strcpy(p->right, info.right);
    }
    int f208 = info.f208;
    Param *q = p;
    int flags = q->flags;
    unsigned char f20C = info.f20C;
    int f210 = info.f210;
    unsigned char f214 = info.f214;
    int f218 = info.f218;
    if (f208) {
        flags |= 1;
        q->flags = flags;
    }
    if (!f20C) {
        flags |= 2;
        q->flags = flags;
    }
    if (f210) {
        if (f210 == 1) flags |= 0x10;
        else flags |= 0x20;
        q->flags = flags;
    }
    if (!f214) {
        flags |= 0x80;
        q->flags = flags;
    }
    if (f218 == 0) {
    } else if (f218 == 1) {
    } else if (f218 == 2) {
        flags |= 0x100;
        q->flags = flags;
    }
}
