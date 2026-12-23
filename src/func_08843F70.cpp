#include "game/stl.h"
struct Actor { char p[0x1B94]; void *f1B94; };
struct File;
struct S { Actor *actor; char p[0xC]; void *f10; char q[0x1114]; void *f1128; char r[0x24C]; List<File *> files; };
extern "C" {
void func_08840D88(S *);
void func_08844188(S *);
void func_0884294C(S *);
void func_0895668C(File *);
void File_Free(File *);
void List_ClearNoFail_0899FE98(List<File *> *);
void Actor_ShowWeapon(Actor *, int, int);
void func_0893A76C(void *, int);
void func_08841408(S *);
void func_0883DB0C(void *, int);
void func_088177A0(Actor *);
void Chara_ReleaseResources(Actor *, int);
}
extern "C" void func_08843F70(S *s)
{
    func_08840D88(s);
    func_08844188(s);
    func_0884294C(s);
    List<File *>::iterator it;
    it = s->files.begin();
    while (it != s->files.end()) {
        File *file = *it;
        func_0895668C(file);
        File_Free(file);
        it = s->files.erase(it);
    }
    List_ClearNoFail_0899FE98(&s->files);
    Actor_ShowWeapon(s->actor, 0, 0);
    Actor_ShowWeapon(s->actor, 1, 0);
    Actor_ShowWeapon(s->actor, 2, 0);
    Actor_ShowWeapon(s->actor, 3, 0);
    Actor_ShowWeapon(s->actor, 4, 0);
    Actor_ShowWeapon(s->actor, 5, 0);
    Actor_ShowWeapon(s->actor, 6, 0);
    if (s->f1128) {
        func_0893A76C(s->f1128, 3);
        s->f1128 = 0;
    }
    func_08841408(s);
    if (s->f10) {
        func_0883DB0C(s->f10, 3);
        s->f10 = 0;
    }
    func_088177A0(s->actor);
    if (s->actor->f1B94) {
        Mem_Free(s->actor->f1B94);
        s->actor->f1B94 = 0;
    }
    Chara_ReleaseResources(s->actor, 0);
    s->actor = 0;
}
