/* Standalone app startup. This candidate has not run on a physical tester.
 * The resident bootloader is outside the application image. */
.syntax unified
.cpu cortex-m4
.fpu fpv4-sp-d16
.thumb

.section .isr_vector, "a", %progbits
.align 10
.global app_vectors
app_vectors:
  .word __stack_top
  .word Reset_Handler
  .word Default_Handler /* NMI */
  .word Default_Handler /* HardFault */
  .word Default_Handler /* MemManage */
  .word Default_Handler /* BusFault */
  .word Default_Handler /* UsageFault */
  .word 0
  .word 0
  .word 0
  .word 0
  .word Default_Handler /* SVC */
  .word Default_Handler /* DebugMon */
  .word 0
  .word Default_Handler /* PendSV */
  .word Default_Handler /* SysTick */
  .word TIMER4_IRQHandler /* stock IRQ0 route */
  .word USART3_IRQHandler /* stock IRQ1 route */
  .rept 4 /* stock IRQ2-IRQ5 routes */
    .word Default_Handler
  .endr
  .word TIMERA_IRQHandler /* stock sound IRQ6 route */
  /* Keep the reset handler at the stock-compatible 0x5294 address. The
   * vendor updater rejects a vector before application offset 0x280. */
  .rept 140
    .word Default_Handler
  .endr

.section .text.Reset_Handler, "ax", %progbits
.align 2
.thumb_func
.global Reset_Handler
Reset_Handler:
  cpsid i
  ldr r0, =__stack_top
  mov sp, r0
  ldr r0, =0xe000ed08 /* SCB->VTOR */
  ldr r1, =app_vectors
  str r1, [r0]
  dsb
  isb

  /* The bootloader's CPACR state is not known. Enable CP10/CP11 before
   * any hard-float C code executes. The stock app enables these bits too. */
  ldr r0, =0xe000ed88
  ldr r1, [r0]
  ldr r2, =0x00f00000
  orrs r1, r1, r2
  str r1, [r0]
  dsb
  isb

  /* Stock reset handler and the HC32F460 platform startup both configure
   * SRAM3 wait cycles before calling C code. At the 168 MHz application
   * clock, omitting this sequence can leave SRAM accesses unreliable. */
  ldr r0, =0x40050804
  mov.w r1, #0x77
  str r1, [r0]
  ldr r0, =0x4005080c
  str r1, [r0]
  ldr r0, =0x40050800
  mov.w r1, #0x1100
  str r1, [r0]
  ldr r0, =0x40050804
  mov.w r1, #0x76
  str r1, [r0]
  ldr r0, =0x4005080c
  str r1, [r0]

  ldr r0, =__data_load
  ldr r1, =__data_start
  ldr r2, =__data_end
1:
  cmp r1, r2
  bcs 2f
  ldr r3, [r0], #4
  str r3, [r1], #4
  b 1b
2:
  ldr r1, =__bss_start
  ldr r2, =__bss_end
  movs r3, #0
3:
  cmp r1, r2
  bcs 4f
  str r3, [r1], #4
  b 3b
4:
  bl gen2_main
5:
  b 5b

.section .text.Default_Handler, "ax", %progbits
.align 2
.thumb_func
.global Default_Handler
Default_Handler:
  b Default_Handler
