extern int g_CurrentBlend;
extern int g_CurrentTextureId;
extern int g_CurrentTexture;
int Gfx_BindTexture();
int func_0899699C();
int func_08997078();
int sceGuBlendFunc();
int sceGuDepthMask();
int sceGuDisable();
int sceGuEnable();
int sceGuTexFilter();
int sceGuTexFunc();
int sceGuTexWrap();

void GfxCmd_BeginState(void)

{
  func_0899699C(3);
  func_0899699C(1);
  sceGuDepthMask(1);
  func_0899699C(6);
  func_0899699C(5);
  sceGuTexFilter(0,0);
  sceGuTexFunc(0,1);
  func_08997078(1);
  sceGuTexWrap(1,1);
  sceGuBlendFunc(0,2,3,0,0);
  sceGuEnable(4);
  sceGuDisable(0x15,0);
  Gfx_BindTexture(0,-1, -0x1);
  g_CurrentTextureId = 0xffffffff;
  g_CurrentTexture = 0;
  g_CurrentBlend = 0xffffffff;
}
