#include "game/vec.h"

typedef struct { char pad[0x420]; } Entry;
typedef struct { char pad[0x3F0]; char transform[0x10]; Vec4 pos, angle; char gap[0x600]; Vec4 currentPos, currentAngle; char gapA40[0xA0]; Entry entries[4]; } State;
extern void func_08808F34(State *);
extern void func_0880A8AC(State *);
extern void func_0880B27C(State *);
extern void func_0880E028(State *);
extern void PaletteAnim_Update(Entry *);
extern void Model_Update(void *);
void func_08809198(State *s)
{
    int i;
    Entry *entry;
    Vec4 *pos;
    Vec4 *angle;
    func_08808F34(s);
    func_0880A8AC(s);
    func_0880B27C(s);
    func_0880E028(s);
    i = 0;
    entry = s->entries;
    pos = &s->currentPos;
    do {
        PaletteAnim_Update(entry);
        ++i;
        ++entry;
    } while (i < 4);
    angle = &s->currentAngle;
    s->angle.x = angle->x;
    s->angle.y = angle->y;
    s->angle.z = angle->z;
    if (pos) {
        s->pos.x = pos->x;
        s->pos.y = pos->y;
        s->pos.z = pos->z;
    }
    Model_Update(s->transform);
}
