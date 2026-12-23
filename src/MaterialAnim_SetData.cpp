struct Key { float t; int a, b; };
struct Tr { int w[8]; int n; int p; Key* keys; int p2; };
struct K { int a, b; float f8; int c, d; Tr* f14; };
struct R { K* f0; };
extern "C" void MaterialAnim_Relocate(R*);
extern "C" int MaterialAnim_SetData(R* r, K* k){ if (!k) return 0; r->f0 = k; MaterialAnim_Relocate(r); return 1; }
