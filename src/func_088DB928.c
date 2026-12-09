struct FO { char p[0xE8]; int fE8; int fEC; int fF0; char q[0x120 - 0xF4]; char name[0x84]; float f1A4; };
struct Node { struct FO *o; struct Node *next; };
#define HEAD(l) ((struct Node *)(*(l) + 0x230))

extern int g_FieldObjLists[4];
int strcmp(const char *, const char *);
void func_088DB928(const char *name, float v){ int i = 0; int *l = g_FieldObjLists; do { struct Node *h = HEAD(l); struct Node *p = h->next; if (p != h) { do { struct FO *o = p->o; p = p->next; if (strcmp(o->name, name) == 0) o->f1A4 = v; } while (p != HEAD(l)); } i++; l++; } while (i < 4); }
