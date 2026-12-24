struct S1;
struct S1 { char pad0[0xC0]; int fC0; };
extern "C" char EventUI_Unload_method[];
extern "C" int EventUI_SetState(void*, void*, int);
extern "C" void EventUI_UpdateClose(S1* p0){ if (!(p0->fC0 != 0)) { EventUI_SetState(((char*)p0 + 176), (&EventUI_Unload_method), 0); } return; }
