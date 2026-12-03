struct G { char pad[0x24]; int cnt; };
extern "C" struct G g_GameState;
extern "C" int func_08805B2C(void){ int v = g_GameState.cnt++; if (!(v < 10000)) v = 0; return v; }
