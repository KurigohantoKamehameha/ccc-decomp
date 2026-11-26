/* 0x08998B70 — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float. */
void* func_08998B70(void* a0){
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
