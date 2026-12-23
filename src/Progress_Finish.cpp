extern "C" int Progress_SetParam(void*, void*);
extern "C" int Progress_Finish(int p0){ unsigned char l0; l0 = 0x1; int r0 = Progress_SetParam(((char*)p0 + 176), (&l0)); return r0; }
