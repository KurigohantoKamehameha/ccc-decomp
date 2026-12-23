struct G { char pad[0x100]; char *p; char pad2[0xC]; char a[0x40]; char b[4]; };
extern "C" struct G g_EffectContext;
extern "C" void func_08998C74(void *, void *);
extern "C" void EffectContext_UpdateInverse(void){ func_08998C74(g_EffectContext.a, g_EffectContext.p + 0x10); }
