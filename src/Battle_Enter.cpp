#include "game/script.h"
struct Battle;

struct NewScript : Script {
    NewScript();
};

struct Hud {
    char d[0xAF0];
    Hud();
};

struct X18 {
    char d[0x18];
    X18();
};

struct Sub {
    int a, b, c;
};

struct B {
    char p[0xE0];
    Script *script;
    char q[0x360 - 0xE4];
    void *camera;
    char r[0x3E0 - 0x364];
    Hud *hud;
    Sub sub[2];
    char s[0x404 - 0x3FC];
    int startVoice;
};

extern "C" void *Mem_New(int);

inline void *operator new(unsigned n)
{
    return Mem_New(n);
}

extern "C" char s_battle_Script_camSp_dat[1], s_battle_Script_battleSeq_dat[1];
extern "C" void *File_Load(char *, int, int, int, int, void *);

extern "C" void Battle_Enter(Battle *b)
{
    ((B *)b)->camera = File_Load(s_battle_Script_camSp_dat, 0, 0, -1, 0, 0);
    ((B *)b)->script = new NewScript;
    Script_LoadFile(((B *)b)->script, s_battle_Script_battleSeq_dat);
    Script_PrepareSub(((B *)b)->script, ((int *)((B *)b)->script->base)[0]);
    Script_Update(((B *)b)->script, 1);
    ((B *)b)->hud = new Hud;
    for (int i = 0; i < 2; i++) {
        ((B *)b)->sub[i].a = 0;
        ((B *)b)->sub[i].c = -1;
        ((B *)b)->sub[i].b = -1;
    }
    new X18;
    ((B *)b)->startVoice = -1;
}
