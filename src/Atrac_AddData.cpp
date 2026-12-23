struct O { int a[5]; int f14; int p18[3]; unsigned char b24; char p[15]; int f34; };
extern "C" int File_GetReadSize(int);
extern "C" int sceAtracAddStreamData(int, unsigned int);
extern "C" void Atrac_AddData(O* o){ int n = File_GetReadSize(o->f34); if (n < 0) return; if (sceAtracAddStreamData(o->f14, n) < 0) return; o->b24 = 0; }
