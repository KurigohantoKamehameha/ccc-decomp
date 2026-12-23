struct Snd { char p[0x34]; unsigned char on; };
extern "C" { extern Snd *D_08A28B80; extern void *g_Sound; void TexBank_Free(int); void Sound_StopStream(void *); }
extern "C" void func_088895B8(void)
{
    if (D_08A28B80 == 0) return;
    Sound_StopStream(g_Sound);
    TexBank_Free(0x195);
    D_08A28B80->on = 1;
    D_08A28B80 = 0;
}
