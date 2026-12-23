#include "game/choice.h"

struct H { int a; int f4; };

void Mob_Draw(int, float, float, void *); void Choice_Draw(struct Choice *, int); void MenuIndicator_Draw(void *);
void Choice_DrawAll(struct Choice *o){ int i; Mob_Draw(((struct H *)o->mob)->f4, 0.0f, 0.0f, 0); for (i = 0; i < o->rowCount; i++) Choice_Draw(o, i); MenuIndicator_Draw(o->surface); }
