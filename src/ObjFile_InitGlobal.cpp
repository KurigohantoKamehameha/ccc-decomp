struct F { int f0; int f4; int f8; int fC; int f10; int pad14[11]; unsigned int f40; int f44; int pad48[2]; void* f50; int f54; int f58; int f5C; int f60[2]; int f68; int f6C; };
extern "C" F g_ObjFileList;
extern "C" char D_08A29A0C[];
extern "C" F* ObjFileEntry_Ctor(F*);
extern "C" void __record_needed_destruction(void*);
extern "C" void ObjFile_InitGlobal(void){ ObjFileEntry_Ctor(&g_ObjFileList); __record_needed_destruction(D_08A29A0C); }
