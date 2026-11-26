/* 0x08999854 — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float. */
void* func_08999854(void* a0, void* a1){
 __asm__ volatile(
  ".set push\n.set noreorder\n"
  "lv.q       C130, 0x0($5)\n"
  "vpfxs      W, Z, -Y, -X\n"
  "vmov.q     C100, C130\n"
  "vpfxs      -Z, W, X, -Y\n"
  "vmov.q     C110, C130\n"
  "vpfxs      Y, -X, W, -Z\n"
  "vmov.q     C120, C130\n"
  "vpfxs      W, Z, -Y, X\n"
  "vmov.q     C200, C130\n"
  "vpfxs      -Z, W, X, Y\n"
  "vmov.q     C210, C130\n"
  "vpfxs      Y, -X, W, Z\n"
  "vmov.q     C220, C130\n"
  "vpfxs      -X, -Y, -Z, W\n"
  "vmov.q     C230, C130\n"
  "vmmul.q    E000, E200, E100\n"
  "vidt.q     R003\n"
  "vidt.q     C030\n"
  "sv.q       C000, 0x0($4)\n"
  "sv.q       C010, 0x10($4)\n"
  "sv.q       C020, 0x20($4)\n"
  "sv.q       C030, 0x30($4)\n"
  ".set pop\n"
  : : : "memory");
 return a0; }
