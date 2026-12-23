extern "C" {
#include "game/pad.h"
struct Mob { int flags; void *f4; };
struct S { char p[0x48]; int f48, f4C, f50; char q[0xC]; Mob *f60; };
struct Dlg { char p[0x48]; void *f48; };
struct Buf { int a[4]; };
extern Dlg *D_08A29B10; extern void *g_Sound; extern int D_08A296FC, D_08A29700, D_08A29708, D_08A2970C, D_08A29710; extern char D_089BB4E4[1];
int Mob_Play(Mob *, int, int, int); int Se_Play(int); void func_089147F8(Buf *, void *, int); void func_08914870(Buf *, int);
int func_08913D44(int, int, int, int, int, int, int, unsigned short); void *func_08913E38(void); void func_08913E7C(void *); int func_08913E98(void *); int func_08913EB4(void *);
void Sound_StopVoiceById(void *, int, int); void func_08914454(void *, int); int func_08914714(Dlg *); void func_08913E1C(void); int Install_SetMessage(int, unsigned char); int Dialog_GetError(void);
void Sound_PlayVoice(void *, int, int, int, int, int);
inline bool Hit(int i) { return g_Pad.btn[i].pressed == 0; }
void Title_CheckInstall(S *s)
{
S * self = s;
switch (self->f50)
{
case 0:
Mob_Play(self->f60, -1, 12, 0);
self->f50 = 1;
break;
case 1:
if (self->f60->flags & 2)
self->f50 = 10;
break;
case 10:
if (Hit(10))
{
Mob_Play(self->f60, -1, 13, 0);
self->f50 = 50;
Se_Play(5);
}
else
if (Hit(9))
{
Buf b;
func_089147F8(&b, D_089BB4E4, 1);
func_08913D44(0, 0, D_08A296FC, D_08A29700, D_08A29708, D_08A2970C, D_08A29710, 8);
void *p;
p = func_08913E38();
if (p)
func_08913E7C(p);
self->f50 = 11;
Sound_StopVoiceById(g_Sound, 0, 30);
Se_Play(3);
func_08914870(&b, 2);
}
else
if (Hit(11))
{
func_08914454(D_08A29B10->f48, 2);
Se_Play(3);
self->f50 = 80;
}
break;
case 11:
{
void *p = func_08913E38();
if (!p)
{
self->f50 = 10;
}
else
if (func_08913E98(p))
{
int r = func_08913EB4(p);
if (r == 2)
{
self->f50 = 30;
}
else
{
self->f50 = 40;
if (r == 1)
Se_Play(5);
}
if (30 == self->f50 || self->f50 == 40)
func_08913E1C();
}
break;
}
case 30:
if (Install_SetMessage(4, 0))
self->f50 = 31;
break;
case 31:
if (!Dialog_GetError()) self->f50 = 40;
break;
case 40:
{
Mob_Play(self->f60, -1, 13, 0);
int z = 0;
Sound_PlayVoice(g_Sound, 0, 0, z, 0, 0x7F);
self->f50 = 50;
break;
}
case 80:
if (!func_08914714(D_08A29B10))
self->f50 = 10;
break;
case 50:
if (self->f60->flags & 2)
{
self->f48 = 0;
self->f50 = 20;
}
break;
}
}
}
