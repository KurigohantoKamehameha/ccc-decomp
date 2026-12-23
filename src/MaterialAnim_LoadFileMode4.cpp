struct Key { float t; int a, b; };
struct Tr { int w[8]; int n; int p; Key* keys; int p2; };
struct K { int a, b; float f8; int c, d; Tr* f14; };
struct R { K* f0; };
extern "C" K* File_Load(void*, int, int, int, int, int);
extern "C" void MaterialAnim_Relocate(R*);
extern "C" void MaterialAnim_LoadFileMode4(R* r, void* src){ r->f0 = File_Load(src, 4, 0, -1, 0, 0); MaterialAnim_Relocate(r); }
