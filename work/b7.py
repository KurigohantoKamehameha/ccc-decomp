X = 'extern "C" '
H = 'struct TexHdr { unsigned short type; unsigned short x; unsigned short w; unsigned short h; };\nstruct Tex { int a, b; TexHdr* hdr; };\nstruct Spr { int f0; int w; int h; int hw; int hh; Tex* tex; };\n'
CANDS = {
 'func_088EEC20': [X+'int func_088EEC20(void){ return 1; }'],
 'func_088EECEC': [X+'int func_088EECEC(void){ return 1; }'],
 'func_088F00D8': [X+'char D_7FFFFFFF[];\n'+X+'unsigned int func_088F00D8(unsigned int** pp){ return **pp & (unsigned int)D_7FFFFFFF; }'],
 'func_088F00F0': [X+'int func_088F00F0(unsigned int** pp){ if (**pp & 0x80000000) return 1; return 0; }'],
 'func_088F0118': [X+'unsigned int* func_088F0118(unsigned int** pp){ return *pp + 1; }'],
 'func_088F0124': [X+'unsigned int func_088F0124(unsigned int** pp, int i){ return (*pp)[i + 1]; }',
                   X+'unsigned int func_088F0124(unsigned int** pp, int i){ return (*pp + 1)[i]; }'],
 'func_088F0388': [X+'int D_08B69BC0[];\n'+X+'void func_088F0388(int i, int v){ if (i != -1 && i >= 0 && i < 0x400) D_08B69BC0[i] = v; }'],
 'func_088F03BC': [X+'void func_088F03BC(int* p){ if (p) { p[0] = -1; p[1] = 0; p[2] = 0; p[3] = 0; } }'],
 'func_088F0594': ['struct Q { int a[5]; void* p; };\n'+X+'Q* func_088F0594(Q* q){ q->p = 0; return q; }'],
 'func_088F0638': [X+'void func_088E1B34(void*);\n'+X+'void func_088F0638(void* p, int flag){ if (p && (flag & 1)) func_088E1B34(p); }'],
 'func_088F06EC': [X+'void* func_088F03DC(int);\n'+X+'void func_088F0664(void*);\n'+X+'void func_088F06EC(int x){ void* p = func_088F03DC(x); if (p) func_088F0664(p); }'],
 'func_088F071C': [X+'int func_088F071C(void){ return 1; }'],
 'func_088F0724': [X+'int func_088F0724(void){ return 1; }'],
 'func_088F07F0': [X+'void func_088F07F0(void){}'],
 'func_088F0A54': [X+'unsigned char D_08A29838;\n'+X+'void func_088F0A54(unsigned char v){ D_08A29838 = v; }'],
 'func_088F0CC0': [H+X+'Tex* func_088F0CC0(Spr* s){ return s->tex; }'],
 'func_088F0FD8': [H+X+'int func_088F0FD8(Spr* s){ int t = s->tex->hdr->type; if (t == 4 || t == 5 || t == 6 || t == 7) return 4; return 0; }',
                   H+X+'int func_088F0FD8(Spr* s){ switch (s->tex->hdr->type) { case 4: case 5: case 6: case 7: return 4; } return 0; }'],
 'func_088F10E0': [H+X+'void func_088F10E0(Spr* s, Tex* t){ s->tex = t; s->w = t->hdr->w; s->h = t->hdr->h; s->hw = s->w >> 1; s->hh = s->h >> 1; s->f0 = 4; }'],
}
