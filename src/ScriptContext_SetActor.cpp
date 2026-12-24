extern "C" {

#include "game/actor.h"

typedef struct H H;
struct H
{
  char pad[0xC];
  Actor *t;
  int a;
  int b;
};
extern struct H g_ScriptContext;
extern void ScriptContext_SetActor(Actor *t)
{
  if (!t)
  {
    g_ScriptContext.t = 0;
    g_ScriptContext.a = 0;
 do { g_ScriptContext.b = 0; } while (0);
    return;
  }
  g_ScriptContext.t = t;
  g_ScriptContext.a = (int)t->nearestTarget;
  g_ScriptContext.b = (int)t->leader;
}

}
