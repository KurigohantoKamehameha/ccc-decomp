#include "game/save_dialog_funcs.h"
#include "game/vfpu_funcs.h"

extern "C" {
typedef struct FileData {
    void *buf;
    int bufSize;
    int size;
    int unk;
} FileData;

typedef struct Param {
    char p0[0x30];
    int mode;
    char p34[0x550];
    FileData icon0;
    FileData icon1;
    FileData pic1;
    FileData snd0;
    FileData *data;
} Param;

typedef struct Img {
    void *buf;
    int size;
} Img;

typedef struct Data {
    void *buf;
    int bufSize;
    int size;
    int unk;
    int unk2;
} Data;

typedef struct Info {
    char p0[8];
    char data[0x2C];
    int clearCount;
} Info;

typedef struct Ctx {
    Info *info;
    char p4[0x608];
    Img icon0;
    Img icon1;
    Img pic1;
    Img snd0;
    Data data;
    int dataSize;
} Ctx;
struct Save;
extern struct Save g_Save;
extern char D_67418[];
void SaveData_FormatSfo(Ctx *, Param *);
void *SaveData_LoadIconFile(Ctx *, int, int *);

void SaveDialog_SetupSave(SaveDialog *saveDialog, Param *p)
{
    Ctx *c = (Ctx *)saveDialog;
    p->mode = 5;
    sceVfpuMemcpy((unsigned int *)c->info->data, (const unsigned int *)&g_Save, (int)D_67418);
    SaveData_FormatSfo(c, p);
    sceVfpuMemset((unsigned char *)&c->data, 0, sizeof(Data));
    c->data.buf = SaveData_LoadIconFile(c, 2, &c->dataSize);
    c->data.bufSize = c->dataSize;
    c->data.size = c->dataSize;
    c->data.unk2 = 0;
    p->data = (FileData *)&c->data;
    if (!c->info->clearCount)
        c->icon0.buf = SaveData_LoadIconFile(c, 0, &c->icon0.size);
    else
        c->icon0.buf = SaveData_LoadIconFile(c, 1, &c->icon0.size);
    c->icon1.buf = 0;
    c->pic1.buf = SaveData_LoadIconFile(c, 4, &c->pic1.size);
    c->snd0.buf = 0;
    p->icon0.buf = c->icon0.buf;
    p->icon0.bufSize = c->icon0.size;
    p->icon0.size = c->icon0.size;
    p->icon1.buf = c->icon1.buf;
    p->icon1.bufSize = 0;
    p->icon1.size = 0;
    p->pic1.buf = c->pic1.buf;
    p->pic1.bufSize = c->pic1.size;
    p->pic1.size = c->pic1.size;
    p->snd0.buf = c->snd0.buf;
    p->snd0.bufSize = 0;
    p->snd0.size = 0;
}
}
