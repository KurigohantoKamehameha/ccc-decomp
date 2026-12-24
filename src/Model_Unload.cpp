#include "game/model.h"
#include "game/funcs.h"

extern "C" char TexRef_Dtor[];
extern "C" int Model_ReleaseDrawLists();
extern "C" int Model_FreeMemory(Model *, int);
extern "C" int __vec_delete(int, int, int, void *, int, int);
extern "C" int ObjFile_FindValueByKey(int);
extern "C" int Model_DeleteTextures(Model *);

extern "C" void Model_Unload(Model *p0)
{
    Model_ReleaseDrawLists();
    if (!(((int)p0->skinMatrices) == 0)) {
        Model_FreeMemory(p0, ((int)p0->skinMatrices));
        p0->skinMatrices = (Mat4 *)(0);
    }
    if (!(((int)p0->boneMatrices) == 0)) {
        Model_FreeMemory(p0, ((int)p0->boneMatrices));
        p0->boneMatrices = (Mat4 *)(0);
    }
    if (!(((int)p0->textures) == 0)) {
        __vec_delete(((int)p0->textures), -1, 0x18, (&TexRef_Dtor), 0x1, 0);
        p0->textures = (void *)(0);
    }
    if (!(p0->tagged8 != 0)) {
        if (!(((int)p0->data) == 0)) {
            ObjFile_FindValueByKey(((int)p0->data));
            Model_DeleteTextures(p0);
            File_Free(((int)p0->data));
            p0->data = (void *)(0);
        }
    }
    return;
}
