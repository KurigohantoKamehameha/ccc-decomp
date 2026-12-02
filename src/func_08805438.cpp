extern "C" int *File_Load(void *, int, int, int, int, int);
extern "C" void func_08805438(void *a){ int *r = File_Load(a, 0, 0, -1, 0, 0); r[1] = (int)(r + 2); }
