/* 0x08998ACC — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float. */
void* func_08998ACC(void* a0){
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
