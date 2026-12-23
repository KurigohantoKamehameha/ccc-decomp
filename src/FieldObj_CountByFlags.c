struct Obj { char p[0x120]; char name[0xC8]; int fE8x; };
struct FO { char p[0xE8]; int fE8; int fEC; int fF0; char q[0x120 - 0xF4]; char name[0x84]; float f1A4; };
struct Node { struct FO *o; struct Node *next; };
#define HEAD(l) ((struct Node *)(*(l) + 0x230))

extern int g_FieldObjLists[4];
int FieldObj_CountByFlags(int m1, int m2){ int n = 0; int i = 0; int *l = g_FieldObjLists; do { struct Node *h = HEAD(l); struct Node *p = h->next; if (p != h) { do { int f = p->o->fEC; if ((f & m1) && !(f & m2)) n++; p = p->next; } while (p != h); } i++; l++; } while (i < 4); return n; }
