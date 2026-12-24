struct S1;
struct S1 { float x; float y; float z; };
extern "C" float Vec3_LengthSq(S1* p0){  return (((p0->x * p0->x) + (p0->y * p0->y)) + (p0->z * p0->z)); }
