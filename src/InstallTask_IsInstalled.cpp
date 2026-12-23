struct M { unsigned char b0, b1; char p[2]; };
struct W { char pad[0x44]; void* vt; M m48; char p2[0x314 - 0x4C]; unsigned char b314; };
extern "C" void Install_IsInstalled(M*);
extern "C" void InstallTask_IsInstalled(W* w){ Install_IsInstalled(&w->m48); }
