#include "game/vec.h"

extern "C" {

typedef struct P
{
  int a;
  int b;
} P;
extern P D_08B64F88;
extern char D_08A28904[1];
extern Vec2 g_LayoutTextScale;
extern Vec2 D_08A28870;
void __record_needed_destruction(void *);
void EquipMenu_StaticInit(void)
{
  Vec2 new_var2;
  float new_var;
  D_08B64F88.a = 0;
  D_08B64F88.b = 0;
  __record_needed_destruction(D_08A28904);
  new_var2 = g_LayoutTextScale;
  new_var = new_var2.x;
  D_08A28870.x = new_var;
  D_08A28870.y = new_var2.y;
}

}
