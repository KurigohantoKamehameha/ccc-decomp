struct MsgDialog;
extern "C" {
typedef struct Info {
    int hasMessage, error;
    char message[0x200];
    int isNormal;
    unsigned char hasSound;
    int buttonType;
    unsigned char canCancel;
    int defaultButton;
    char left[0x40];
    char right[0x40];
} Info;

typedef struct Param {
    int size;
    char p4[0x30];
    int mode;
    int err;
    char msg[0x200];
    int flags;
    char p240[4];
    char left[0x40];
    char right[0x40];
} Param;

extern int g_SystemDialog;
void *memset(void *, int, unsigned int);
char *strcpy(char *, const char *);
void SaveData_SetSystemParams(int, Param *);

void MsgDialog_SetupParams(MsgDialog *unused, Param *p, Info info)
{
    int size = sizeof(Param);
    memset(p, 0, sizeof(Param));
    SaveData_SetSystemParams(g_SystemDialog, p);
    p->size = size;
    if (info.hasMessage == 0) {
        p->mode = 0;
        p->err = info.error;
    } else {
        p->mode = 1;
        strcpy(p->msg, info.message);
        if (p->left[0])
            strcpy(p->left, info.left);
        if (p->right[0])
            strcpy(p->right, info.right);
    }
    int isNormal = info.isNormal;
    Param *q = p;
    int flags = q->flags;
    unsigned char hasSound = info.hasSound;
    int buttonType = info.buttonType;
    unsigned char canCancel = info.canCancel;
    int defaultButton = info.defaultButton;
    if (isNormal) {
        flags |= 1;
        q->flags = flags;
    }
    if (!hasSound) {
        flags |= 2;
        q->flags = flags;
    }
    if (buttonType) {
        if (buttonType == 1)
            flags |= 0x10;
        else
            flags |= 0x20;
        q->flags = flags;
    }
    if (!canCancel) {
        flags |= 0x80;
        q->flags = flags;
    }
    if (defaultButton == 0) {
    } else if (defaultButton == 1) {
    } else if (defaultButton == 2) {
        flags |= 0x100;
        q->flags = flags;
    }
}
}
