#include "game/actor.h"
#include "game/funcs.h"

extern int func_08827128(Actor *);
extern int func_088270A0(Actor *);
extern int func_088250FC(int, Actor *);

int func_088251EC(int id, Actor *actor, unsigned char force)
{
    int type, value, cost, maximum, current;
    if (id < 0 || id >= 0x212) return 0;
    if (((const unsigned char *)actor)[0x1B98] && !force) return 0;
    type = SkillData_Get06(id);
    value = SkillData_Get08(id);
    cost = 0;
    maximum = func_08827128(actor);
    current = func_088270A0(actor);
    switch (type) {
    case 0: cost = 0; break;
    case 1: cost = value; break;
    case 2: cost = (int)(maximum * (value / 100.0f)); break;
    case 3: cost = (int)(current * (value / 100.0f)); break;
    case 4: cost = value; break;
    }
    return func_088250FC(cost, actor);
}
