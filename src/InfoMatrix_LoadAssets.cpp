#include "game/funcs.h"
extern "C" {

typedef struct {
    void *data;
    unsigned int size;
} AssetBuffer;

typedef struct {
    char pad00[0x10];
    int step;
} AssetSequence;
typedef struct StateHandler StateHandler;

extern int ResTable_Add(const char *, int);
extern int LayoutRes_CenterScripts(int);

struct InfoMatrixCache {
    AssetBuffer records;
    void *models[8];
    void *images[8];
};
struct InfoMatrixMenu {
    char pad[0x1210];
    AssetSequence sequence;
    char gap[0x1314 - 0x1224];
    char records[0x190C - 0x1314];
    void *images[8];
};
extern InfoMatrixCache g_InfoMatrixFiles;
extern StateHandler InfoMatrix_Unload_method, InfoMatrix_UpdateOpen_method;
extern const char *g_InfoMatrixDataPaths[8], *g_InfoMatrixTextPaths[8], *g_InfoMatrixTexPaths[8];
extern void InfoMatrix_SetState(AssetSequence *, StateHandler *, int);
extern void InfoMatrix_SetPhase(AssetSequence *, int);
extern int FileRef_Load(const char *, AssetBuffer *, unsigned int *);
extern void FileRef_Set(void *, void *, unsigned int);
extern const char D_089B6B10[1];
extern const char D_089B6B30[1];
extern const char D_089B6B50[1];
extern const char D_089B6B70[1];
extern const char D_089B6B90[1];
extern const char D_089B6BB0[1];
extern const char D_089B6BD0[1];
extern const char D_089B6BF0[1];
extern const char D_089B6C10[1];
extern const char D_089B6C30[1];

void InfoMatrix_LoadAssets(InfoMatrixMenu *menu)
{
    switch (menu->sequence.step) {
    case 0: {
        g_InfoMatrixFiles.records.data = 0;
        g_InfoMatrixFiles.records.size = 0;
        for (int i = 0; i < 8; ++i) {
            g_InfoMatrixFiles.models[i] = 0;
            g_InfoMatrixFiles.images[i] = 0;
        }
        if (!LayoutRes_Load((void *)(D_089B6B10), 0x41F, (void *)(1)) ||
            !LayoutRes_Load((void *)(D_089B6B30), 0x420, (void *)(1)) ||
            !LayoutRes_Load((void *)(D_089B6B50), 0x421, (void *)(1)) ||
            !LayoutRes_Load((void *)(D_089B6B70), 0x422, (void *)(1)) ||
            !ResTable_Add(D_089B6B90, 0x420) ||
            !ResTable_Add(D_089B6BB0, 0x421) ||
            !ResTable_Add(D_089B6BD0, 0x422) ||
            !ResTable_Add(D_089B6BF0, 0x423) ||
            !TexBank_Load((void *)(D_089B6C10), 0x13D, 0)) {
            InfoMatrix_SetState(&menu->sequence, &InfoMatrix_Unload_method, 0);
            break;
        }
        if (!LayoutRes_CenterScripts(0x41F) || !LayoutRes_CenterScripts(0x420) ||
            !LayoutRes_CenterScripts(0x421) || !LayoutRes_CenterScripts(0x422)) {
            InfoMatrix_SetState(&menu->sequence, &InfoMatrix_Unload_method, 0);
            return;
        }
        InfoMatrix_SetPhase(&menu->sequence, 1);
        break;
    }
    case 1: {
        if (!FileRef_Load(D_089B6C30, &g_InfoMatrixFiles.records, &g_InfoMatrixFiles.records.size)) {
            InfoMatrix_SetState(&menu->sequence, &InfoMatrix_Unload_method, 0);
            break;
        }
        AssetSequence *sequence = &menu->sequence;
        FileRef_Set(menu->records, g_InfoMatrixFiles.records.data, g_InfoMatrixFiles.records.size);
        for (int i = 0; i < 8; ++i) {
            g_InfoMatrixFiles.models[i] = File_Load((void *)(g_InfoMatrixDataPaths[i]), 0, 0, -1, 0, 0);
            g_InfoMatrixFiles.images[i] = File_Load((void *)(g_InfoMatrixTextPaths[i]), 0, 0, -1, 0, 0);
        }
        for (int i = 0; i < 8; ++i) menu->images[i] = g_InfoMatrixFiles.images[i];
        for (unsigned int i = 0; i < 8; ++i) TexBank_Load((void *)(g_InfoMatrixTexPaths[i]), i + 0x13E, 0);
        InfoMatrix_SetState(sequence, &InfoMatrix_UpdateOpen_method, 0);
        break;
    }
    }
}
}
