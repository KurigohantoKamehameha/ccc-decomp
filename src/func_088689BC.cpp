extern "C" int g_Camera;
extern "C" int func_08866618();
extern "C" int Camera_SetFar(void*, float);
extern "C" int func_088689BC(float x0){ int ret = 0x0; int r0 = func_08866618(); if (!(r0 == 0)) { Camera_SetFar(((char*)g_Camera + 80), x0); } return ret; }
