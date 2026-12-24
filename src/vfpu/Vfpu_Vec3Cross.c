void* Vfpu_Vec3Cross(void* a0, void* a1, void* a2){
 __asm__ volatile(
  ".set push\n.set noreorder\n"
  "lv.s       S010, 0x0($5)\n"
  "lv.s       S011, 0x4($5)\n"
  "lv.s       S012, 0x8($5)\n"
  "lv.s       S020, 0x0($6)\n"
  "lv.s       S021, 0x4($6)\n"
  "lv.s       S022, 0x8($6)\n"
  "vcrsp.t    C000, C010, C020\n"
  "sv.s       S000, 0x0($4)\n"
  "sv.s       S001, 0x4($4)\n"
  "sv.s       S002, 0x8($4)\n"
  ".set pop\n"
  : : : "memory");
 return a0; }
