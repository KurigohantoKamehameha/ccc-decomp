struct ActorMotion;
struct Actor;
extern "C" {
#define F(T, o) (*(T *)((char *)p + (o)))
void LookAt_ReadHeadPose(void *);
void LookAt_SetRange(void *, float);
void LookAt_SetMode(void *, int);

void LookAt_Init(ActorMotion *actorMotion, float f, Actor *actor, Actor *bArg, int c)
{
    void *p = (void *)actorMotion;
    int b = (int)bArg;
    float x, y;
    F(int, 4) = (int)actor;
    F(int, 8) = b;
    LookAt_ReadHeadPose(p);
    x = F(float, 0x1D0);
    y = F(float, 0x1D4);
    F(float, 0xC) = x;
    F(float, 0x18) = x;
    F(float, 0x10) = 0.0f;
    F(float, 0x3C) = y;
    F(float, 0x48) = y;
    F(float, 0x40) = 0.0f;
    LookAt_SetRange(p, f);
    LookAt_SetMode(p, -1);
    F(int, 0x278) = c;
}
}
