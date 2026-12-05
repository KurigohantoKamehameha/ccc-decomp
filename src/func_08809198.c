typedef struct { float x,y,z,w; } Vec;
typedef struct { char pad[0x420]; } Entry;
typedef struct { char pad[0x3F0]; char transform[0x10]; Vec pos, angle; char gap[0x600]; Vec currentPos, currentAngle; char gapA40[0xA0]; Entry entries[4]; } State;
extern void func_08808F34(State *);
extern void func_0880A8AC(State *);
extern void func_0880B27C(State *);
extern void func_0880E028(State *);
extern void func_088E3C8C(Entry *);
extern void func_088FBCA8(void *);
void func_08809198(State *s)
{
    int i;
    Entry *entry;
    Vec *pos;
    Vec *angle;
    func_08808F34(s);
    func_0880A8AC(s);
    func_0880B27C(s);
    func_0880E028(s);
    i = 0;
    entry = s->entries;
    pos = &s->currentPos;
    do {
        func_088E3C8C(entry);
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
    func_088FBCA8(s->transform);
}
