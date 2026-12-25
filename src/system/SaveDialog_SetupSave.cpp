#include "game/save_dialog_funcs.h"
#include "game/vfpu_funcs.h"
#include "game/save.h"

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
void SaveData_FormatSfo(Ctx *, Param *);
void *SaveData_LoadIconFile(Ctx *, int, int *);

void SaveDialog_SetupSave(SaveDialog *saveDialog, Param *param)
{
    Ctx *context = (Ctx *)saveDialog;
    param->mode = 5;
    sceVfpuMemcpy((unsigned int *)context->info->data, (const unsigned int *)&g_Save, 0x67418);
    SaveData_FormatSfo(context, param);
    sceVfpuMemset((unsigned char *)&context->data, 0, sizeof(Data));
    context->data.buf = SaveData_LoadIconFile(context, 2, &context->dataSize);
    context->data.bufSize = context->dataSize;
    context->data.size = context->dataSize;
    context->data.unk2 = 0;
    param->data = (FileData *)&context->data;
    if (!context->info->clearCount)
        context->icon0.buf = SaveData_LoadIconFile(context, 0, &context->icon0.size);
    else
        context->icon0.buf = SaveData_LoadIconFile(context, 1, &context->icon0.size);
    context->icon1.buf = 0;
    context->pic1.buf = SaveData_LoadIconFile(context, 4, &context->pic1.size);
    context->snd0.buf = 0;
    param->icon0.buf = context->icon0.buf;
    param->icon0.bufSize = context->icon0.size;
    param->icon0.size = context->icon0.size;
    param->icon1.buf = context->icon1.buf;
    param->icon1.bufSize = 0;
    param->icon1.size = 0;
    param->pic1.buf = context->pic1.buf;
    param->pic1.bufSize = context->pic1.size;
    param->pic1.size = context->pic1.size;
    param->snd0.buf = context->snd0.buf;
    param->snd0.bufSize = 0;
    param->snd0.size = 0;
}
}
