void* Vfpu_Vec2Normalize(void* a0, void* a1){
 __asm__ volatile(
  ".set push\n.set noreorder\n"
  "lv.s       S000, 0x0($5)\n"
  "lv.s       S001, 0x4($5)\n"
  "vdot.p     S010, C000, C000\n"
  "vzero.s    S011\n"
  "vcmp.s     ez, S010, S010\n"
  "vrsq.s     S010, S010\n"
  "vcmovt.s   S010, S011, 0\n"
  "vpfxd      1, 1, M, M\n"
  "vscl.p     C000, C000, S010\n"
  "sv.s       S000, 0x0($4)\n"
  "sv.s       S001, 0x4($4)\n"
  ".set pop\n"
  : : : "memory");
 return a0; }
