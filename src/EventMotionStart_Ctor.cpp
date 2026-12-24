struct S1;
struct S1 { int actorId; int slot; int motionId; unsigned char loop; };
extern "C" S1* EventMotionStart_Ctor(S1* p0){ p0->actorId = -1; p0->slot = -1; p0->motionId = -1; p0->loop = 0; return p0; }
