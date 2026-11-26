/* 0x08999198 — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float. */
void* func_08999198(void* a0, void* a1){
 __asm__ volatile(
  ".set push\n.set noreorder\n"
  "lv.q       C100, 0x0($5)\n"
  "lv.q       C010, 0x10($5)\n"
  "lv.q       C120, 0x20($5)\n"
  "lv.q       C130, 0x30($5)\n"
  "vzero.t    R003\n"
  "vcrsp.t    C020, C100, C010\n"
  "vcrsp.t    C000, C010, C020\n"
  "vdot.t     S100, C000, C000\n"
  "vdot.t     S101, C010, C010\n"
  "vdot.t     S102, C020, C020\n"
  "vrsq.t     C110, C100\n"
  "vscl.t     C000, C000, S110\n"
  "vscl.t     C010, C010, S111\n"
  "vscl.t     C020, C020, S112\n"
  "sv.q       C000, 0x0($4)\n"
  "sv.q       C010, 0x10($4)\n"
  "sv.q       C020, 0x20($4)\n"
  "sv.q       C130, 0x30($4)\n"
  ".set pop\n"
  : : : "memory");
 return a0; }
