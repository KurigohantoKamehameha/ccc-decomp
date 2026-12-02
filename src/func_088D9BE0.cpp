extern "C" void* Event_Get(int, int, int, int);
extern "C" void func_088D92C0(void*, int);
extern "C" void func_088D9BE0(int a, int b, int c, int d){ void* p = Event_Get(a, b, c, d); if (p) func_088D92C0(p, a); }
