struct S1;
struct S1 { char pad0[0x64]; unsigned char negatePriority; };
extern "C" S1* Event_FindPicture();
extern "C" void Event_SetPictureNegatePriority(void){ S1* r0 = Event_FindPicture(); if (r0 == 0) { return; } r0->negatePriority = 0x1; return; }
