extern "C" char EventUI_UpdateMain_method[];
extern "C" char EventUI_UpdateClose_method[];
extern "C" int EventUI_IsState(int, void*);
extern "C" int EventUI_SetState(int, void*, int);
extern "C" void EventUI_StartClose(int p0){ int r0 = EventUI_IsState((p0 + 176), (&EventUI_UpdateMain_method)); if (r0 == 0) { return; } EventUI_SetState((p0 + 176), (&EventUI_UpdateClose_method), 0); return; }
