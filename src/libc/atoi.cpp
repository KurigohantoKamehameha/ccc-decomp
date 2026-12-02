extern "C" int strtol(int, int, int);
extern "C" int atoi(int p0){ int r0 = strtol(p0, 0, 0xA); return r0; }
