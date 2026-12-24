#include "game/vec.h"
#include "game/actor.h"
extern "C" {
typedef struct Save { char p[8]; int f8; int fC; char p10[0x24 - 0x10]; int f24; int f28; char p2C[0x88 - 0x2C]; char family[0xC]; char given[0xC]; char nick[0xC]; char pAC[0xEB0 - 0xAC]; char servant[4]; } Save;
typedef struct G2 { int a; unsigned int f; int f8; int fC; } G2;
extern char g_DefaultFamilyName[1], g_DefaultGivenName[1], D_089A7AF8[1];
extern int FieldEffect_Attach(void *, int, int, int, float);


void Actor_AttachDefaultEffect(Actor *actor, int kind, int n)
{
    if (kind == 0x98 && n == 3) actor->fx = FieldEffect_Attach(actor, 0x2032320, 0xD, 4, -1.0f);
}

}
