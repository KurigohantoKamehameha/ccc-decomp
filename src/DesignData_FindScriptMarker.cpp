struct E32 { int w[7]; short h1C; short h1E; };
struct E48 { int w[12]; };
struct E96 { int pad[10]; int f28; int f2C; int pad30[8]; int f50; int pad54[3]; };
struct Mdl { int f0; int n4; int n8; int nC; E32* e10; E48* e14; E96* e18; };
extern "C" E96* DesignData_FindScriptMarker(Mdl* m, int id){ int i; for (i = 0; i < m->nC; i++) { if (m->e18[i].f50 != -1 && !(m->e18[i].f2C & 0x40) && id == (short)(m->e18[i].f50 & 0xFFFF)) return &m->e18[i]; } return 0; }
