struct __attribute__((aligned(16))) Vec {
    float x, y, z, w;
};
struct __attribute__((aligned(16))) Position { float x, y, z; };
struct Actor {
    char pad[0x1C];
    unsigned flags;
    char body[0xA80 - 0x20];
    unsigned motion;
    float speed, yaw;
    char gap[0xAD0 - 0xA8C];
    unsigned char turning;
    float duration;
};
extern "C" void Actor_GetPos(Actor *, Position *);
extern "C" void Vfpu_Vec3Sub(Vec *, const Position *, const Position *);
extern "C" float sceVfpuScalarAtan2(float, float);
extern "C" float Actor_GetYaw(Actor *);
extern "C" float func_08919A74(float, float);
extern "C" double fabs(double);
inline void Sub(Position &o, const Position &a, const Position &b)
{
    Vec r;
    Vfpu_Vec3Sub(&r, &a, &b);
    o.x = r.x;
    o.y = r.y;
    o.z = r.z;
}

extern "C" int Actor_TurnTowardPosition(Actor *actor, const Position *target, float speed)
{
    Position delta;
    Position facing;
    Position position;
    float yaw = Actor_GetYaw(actor);
    Actor_GetPos(actor, &position);
    Sub(delta, *target, position);
    facing = delta;
    float direction = sceVfpuScalarAtan2(facing.x, facing.z);
    float angle = func_08919A74(direction, yaw);
    speed *= 0.01745329252f;
    actor->speed = speed;
    actor->duration = fabs(angle) / speed;
    if (angle < 0.0f)
        actor->speed = -speed;
    actor->yaw = angle + yaw;
    actor->turning = 1;
    unsigned motion = actor->motion;
    actor->motion = motion | 2;
    unsigned flags = actor->flags;
    actor->flags = flags | 0x10;
    if (fabs(angle) >= 0.2617994f) return 1;
    return 0;
}
