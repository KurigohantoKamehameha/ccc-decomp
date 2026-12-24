#include "game/obj_file.h"
#include "game/obj_file_entry_funcs.h"
#include "game/obj_file_funcs.h"
extern "C" ObjFileList g_ObjFileList;
extern "C" char D_08A29A0C[];
extern "C" void __record_needed_destruction(void *);

void ObjFile_InitGlobal(void)
{
    ObjFileEntry_Ctor((ObjFileEntry *)&g_ObjFileList);
    __record_needed_destruction(D_08A29A0C);
}
