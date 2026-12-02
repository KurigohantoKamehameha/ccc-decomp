struct M { unsigned char b0, b1; char p[2]; };
struct W { char pad[0x44]; void* vt; M m48; char p2[0x314 - 0x4C]; unsigned char b314; };
extern "C" void Install_Update(M*);
extern "C" void func_08913E44(W* w){ Install_Update(&w->m48); }
