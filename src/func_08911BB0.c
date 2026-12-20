#include "game/funcs.h"
typedef struct Node { struct Node *next; struct Node *prev; int data; } Node;
typedef struct Sound {
    Node *list;
    char f4[0x80];
    int f84[8];
    char fA4[0x3C4];
    char f468[0xCBD8];
    char fD040[0xCBD8];
    char pad[0x19C60 - 0x19C18];
    unsigned char vol0;
    unsigned char vol1;
    char pad2[2];
    int f19C64;
    char pad3[0x19C80 - 0x19C68];
    void *vt;
} Sound;
extern void *D_08A2D098[];
extern Sound *g_Sound;
void bzero(void *, int);
void func_08913134(Sound *);
Sound *func_08911BB0(Sound *s)
{
    Node *n;
    
    s->vt = D_08A2D098;
    s->list = 0;
    n = Mem_New(sizeof(Node));
    n->next = n;
    n->prev = n;
    s->list = n;
    bzero(s->f4, sizeof(s->f4));
    { int *p = s->f84; p[0] = 0; p[1] = 0; p[2] = 0; p[3] = 0; p[4] = 0; p[5] = 0; p[6] = 0; p[7] = 0; }
    bzero(s->fA4, sizeof(s->fA4));
    bzero(s->f468, sizeof(s->f468));
    bzero(s->fD040, sizeof(s->fD040));
    s->vol0 = 10;
    s->vol1 = 10;
    s->f19C64 = 0;
    g_Sound = s;
    func_08913134(s);
    return s;
}
