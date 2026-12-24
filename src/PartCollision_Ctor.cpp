struct S1;
struct S1 { int owner; int data; int collision; };
extern "C" S1* PartCollision_Ctor(S1* p0){ p0->owner = 0; p0->data = 0; p0->collision = 0; return p0; }
