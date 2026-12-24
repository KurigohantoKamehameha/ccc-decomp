void* Vfpu_Mat2Identity(void* a0){
 __asm__ volatile(
  ".set push\n.set noreorder\n"
  "vmidt.p    E000\n"
  "sv.s       S000, 0x0($4)\n"
  "sv.s       S001, 0x4($4)\n"
  "sv.s       S010, 0x8($4)\n"
  "sv.s       S011, 0xC($4)\n"
  ".set pop\n"
  : : : "memory");
 return a0; }
