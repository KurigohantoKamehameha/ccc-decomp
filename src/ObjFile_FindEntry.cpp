struct N { int a; N* next; int p[4]; char name[1]; };
struct L { int a; N* first; };
extern "C" L D_08B6C3E0;
extern "C" int strcmp(const char*, const char*);
extern "C" N* ObjFile_FindEntry(const char* s){ N* n; for (n = D_08B6C3E0.first; n; n = n->next) { if (strcmp(n->name, s) == 0) return n; } return 0; }
