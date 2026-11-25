/* 0x0890B144 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * sceIoIoctl 0x04100001 on a file (16-byte argument D_089BE5B0); -1 on failure. */
extern "C" int sceIoIoctl(int, unsigned int, void*, int, void*, int);
extern "C" char D_089BE5B0[];
extern "C" int func_0890B144(int fd){ int r = sceIoIoctl(fd, 0x04100001, D_089BE5B0, 0x10, 0, 0); return r != 0 ? -1 : 0; }
