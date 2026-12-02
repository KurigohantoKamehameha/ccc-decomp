void* Vfpu_Mat4Identity(void* a0){
 __asm__ volatile(
  ".set push\n.set noreorder\n"
  "vmidt.q    E000\n"
  "sv.q       C000, 0x0($4)\n"
  "sv.q       C010, 0x10($4)\n"
  "sv.q       C020, 0x20($4)\n"
  "sv.q       C030, 0x30($4)\n"
  ".set pop\n"
  : : : "memory");
 return a0; }
