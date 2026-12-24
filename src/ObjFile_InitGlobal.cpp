#include "game/obj_file.h"
extern "C" ObjFileList g_ObjFileList;
extern "C" char D_08A29A0C[];
extern "C" ObjFileList *ObjFileEntry_Ctor(ObjFileList *);
extern "C" void __record_needed_destruction(void *);

extern "C" void ObjFile_InitGlobal(void)
{
    ObjFileEntry_Ctor(&g_ObjFileList);
    __record_needed_destruction(D_08A29A0C);
}
