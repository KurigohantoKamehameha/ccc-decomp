extern "C" char D_08A28790[];
extern "C" int __record_needed_destruction(void*);
extern "C" int DeadEnd_StaticInit(void){ return __record_needed_destruction(D_08A28790); }
