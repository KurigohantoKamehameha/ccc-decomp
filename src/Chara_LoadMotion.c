#include "game/character_data.h"
#include "game/save.h"

typedef struct {
    char pad00[0x14];
    int id;
    char pad18[0x8DC - 0x18];
    void *model;
    char pad8E0[0x68];
    unsigned *settings;
} MotionActor;

extern char D_089AEF88[1], D_089AEF9C[1];
extern void *memset(void *, int, unsigned);
extern int sprintf(char *, const char *, ...);
extern int func_0880BBC8(MotionActor *);
extern void func_0881E9E8(CharacterData *, int, void **, char *, int, int);
extern void func_088F8384(void *, int, void *);
extern int func_0884B9C4(int);
extern void Actor_SetHiShape(MotionActor *, int);

void Chara_LoadMotion(MotionActor *actor)
{
    if (*actor->settings & 1) {
        char path[128];
        memset(path, 0, sizeof(path));
        int variant = func_0880BBC8(actor);
        int id = actor->id;
        char *name = D_08B64458[func_08821F2C(id)];
        if (variant >= 0) sprintf(path, D_089AEF88, name, variant);
        else sprintf(path, D_089AEF9C, name);
        CharacterData *entry = CharaData_Find(id);
        if (entry) {
            void *motion = 0;
            func_0881E9E8(entry, 1, &motion, path, 0, 0);
            func_088F8384(actor->model, 1, motion);
        }
    }
    if (g_GameState.flags & 0x40) {
        CharacterData *entry = CharaData_Find(actor->id);
        if (entry && (entry->flags & 0x200) && func_0884B9C4(entry->id))
            entry->flags |= 0x40;
    }
    if (actor) {
        switch (actor->id) {
        case 34:
        case 39:
            Actor_SetHiShape(actor, 1);
            break;
        }
    }
}
