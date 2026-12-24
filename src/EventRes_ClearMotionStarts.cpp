extern "C" {

struct Link { int actorId, slot, motionId; char loop; Link() { actorId = -1; slot = -1; motionId = -1; loop = 0; } };
struct Party { char pad0[0x2BE0]; Link links[17]; int pad1; int count; };
void EventRes_ClearMotionStarts(Party *p)
{
    for (int i = 0; i < p->count; i++) p->links[i] = Link();
    p->count = 0;
}

}
