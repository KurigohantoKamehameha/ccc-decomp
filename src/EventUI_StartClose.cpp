extern "C" char D_089B52B8[];
extern "C" char D_089B52C0[];
extern "C" int EventUI_IsState(int, void*);
extern "C" int EventUI_SetState(int, void*, int);
extern "C" void EventUI_StartClose(int p0){ int r0 = EventUI_IsState((p0 + 176), (&D_089B52B8)); if (r0 == 0) { return; } EventUI_SetState((p0 + 176), (&D_089B52C0), 0); return; }
