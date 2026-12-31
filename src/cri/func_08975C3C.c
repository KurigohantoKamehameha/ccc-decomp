#include "game/addr.h"
int func_08975EA4(void*); int func_0898118C(void*, void*, int); int func_08975B90(void*, void*, Addr);
int func_08975C3C(char* s, int a, int b){ char buf[0x30]; if (func_08975EA4(s) && func_0898118C(s + 0xC8, buf, b)) return func_08975B90(s, buf, a); return func_08975B90(s, 0, a); }
