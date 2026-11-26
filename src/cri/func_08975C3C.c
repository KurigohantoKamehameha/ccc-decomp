/* 0x08975C3C — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
int func_08975EA4(void*); int func_0898118C(void*, void*, int); void func_08975B90(void*, void*, int);
void func_08975C3C(char* s, int a, int b){ char buf[0x30]; if (func_08975EA4(s) && func_0898118C(s + 0xC8, buf, b)) { func_08975B90(s, buf, a); return; } func_08975B90(s, 0, a); }
