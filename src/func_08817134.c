typedef struct Actor { char p[0x2C]; int f2C; char q[0x100 - 0x30]; char script[4]; } Actor;
typedef struct Node { Actor *actor; struct Node *next, *prev; } Node;
typedef struct { Node head; char gap[0x1C04]; } Group;
typedef struct { char pad[0x910]; Group groups[4]; } Manager;
extern Manager g_ActorMgr;
int func_0881A9B8(Actor *); int func_0881AB04(Actor *); void func_08807764(Actor *); void func_0881ADB8(Actor *); void Script_Update(void *, int); void func_088233BC(Actor *);
void func_08817134(void){ int i; for (i = 0; i < 4; i++) { Node *h = &g_ActorMgr.groups[i].head; Node *n = h->next; if (n != h) { do { Actor *a = n->actor; int k = func_0881A9B8(a); if (k == -1) k = func_0881AB04(a); if (k != -1) { a->f2C = k; func_08807764(a); func_0881ADB8(a); Script_Update(a->script, 1); func_088233BC(a); } n = n->next; } while (n != h); } } }
