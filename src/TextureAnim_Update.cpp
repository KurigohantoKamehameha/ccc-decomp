#include "game/value_anims.h"

struct S2;

struct S2 { char pad0[0x3]; signed char flag; char pad4[0x4]; short texture; short previousTexture; };
extern "C" float g_ParticleStep;
extern "C" S2* KeyAnim_AdvanceStep(TextureKeyAnim*, int, int, float);
extern "C" void TextureAnim_Update(TextureKeyAnim* p0, int p1){ S2* r0 = KeyAnim_AdvanceStep(p0, p1, 0xC, g_ParticleStep); if (!(r0 == 0)) { if (p0->texture != r0->texture) { p0->texture = r0->texture; } else {  } if (p0->previousTexture != r0->previousTexture) { p0->previousTexture = r0->previousTexture; } else {  } p0->flags = ((p0->flags & -5) | (((r0->flag & 0xFF) & 0x1) << 2)); } return; }
