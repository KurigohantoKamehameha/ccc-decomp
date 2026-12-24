struct FO { char p[0xE8]; int id; int flags; int drawFlags; char q[0x120 - 0xF4]; char name[0x84]; float radius; };
struct Node { struct FO *o; struct Node *next; };
#define HEAD(l) ((struct Node *)(*(l) + 0x230))

extern int g_FieldObjLists[4];
int strcmp(const char *, const char *);
void FieldObj_SetRadiusByName(const char *name, float v){ int i = 0; int *l = g_FieldObjLists; do { struct Node *h = HEAD(l); struct Node *p = h->next; if (p != h) { do { struct FO *o = p->o; p = p->next; if (strcmp(o->name, name) == 0) o->radius = v; } while (p != HEAD(l)); } i++; l++; } while (i < 4); }
