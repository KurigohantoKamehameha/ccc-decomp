extern "C" void* Event_Get(void);
extern "C" void func_088D7E40(void*);
extern "C" void func_088D9D70(void){ void* p = Event_Get(); if (p) func_088D7E40(p); }
