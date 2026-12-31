#include "game/addr.h"

extern "C" int g_ArrayHeaderSize;
extern "C" int __0FUarray_delete_generalPviUiPFPvi_vTCPFPv_vTCTD(Addr, int, int, Addr, int, Addr, int, int);
extern "C" int __vec_delete(Addr p0, int p1, int p2, int p3, int p4){ int r0 = __0FUarray_delete_generalPviUiPFPvi_vTCPFPv_vTCTD(p0, p1, p2, p3, p4, 0, 0, g_ArrayHeaderSize); return r0; }
