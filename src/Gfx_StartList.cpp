extern "C" {
extern char D_08A2E900[]; void sceGuStart(int, void*, int);
void Gfx_StartList(void){ sceGuStart(0, D_08A2E900, 0x80000); }
}
