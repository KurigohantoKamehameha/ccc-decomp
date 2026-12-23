#include "game/actor.h"

struct Save { char p[0xCC6]; short fCC6; };
extern "C" {
extern Save g_Save;
int Chara_GetKind(Actor *);
void *Heap3_NewTagged(unsigned int, int);
void *Mem_New(unsigned int);
void Mem_Free(void *);
void ServantParam_Ctor(void *);
void MasterParam_Copy(void *, void *);
void ServantParam_Copy(void *, void *, int);
void EnemyParam_Copy(void *, void *, int);
}
inline void *operator new(unsigned int n, int h) { return Heap3_NewTagged(n, h); }
inline void *operator new(unsigned int n) { return Mem_New(n); }
struct Param { char p[0x6C]; Param() { ServantParam_Ctor(this); } };
inline void Set0(Actor *s, int id, void *data, int own) {
if (data && !own) s->data = data;
else {
if (!own || !data) {
if (s->async) s->data = Heap3_NewTagged(0x16, 1); else s->data = Mem_New(0x16);
s->flags |= 0x40000; data = s->data;
} else s->data = data;
MasterParam_Copy(data, (void *)s->charaId);
}
}
inline void Set1(Actor *s, int id, void *data, int own) {
if (data && !own) s->data = data;
else {
if (!own || !data) {
if (s->async) s->data = new(1) Param; else s->data = new Param;
s->flags |= 0x40000;
} else s->data = data;
ServantParam_Copy(s->data, (void *)s->charaId, g_Save.fCC6);
}
}
inline void Set2(Actor *s, int id, void *data, int own) {
if (data && !own) s->data = data;
else {
if (!own || !data) {
if (s->data) { Mem_Free(s->data); s->data = 0; }
if (s->async) s->data = Heap3_NewTagged(0x58, 1); else s->data = Mem_New(0x58);
s->flags |= 0x40000;
} else s->data = data;
EnemyParam_Copy(s->data, (void *)s->charaId, id);
}
}
extern "C" void Chara_InitParams(Actor *s, int id, void *data, bool own)
{
    switch (Chara_GetKind(s)) {
case 0: Set0(s, id, data, own); break;
case 1: Set1(s, id, data, own); break;
case 2: Set2(s, id, data, own); break;
default: s->data = 0; break;
}
}
