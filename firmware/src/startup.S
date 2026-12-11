/* GNU Thumb startup adapted from the HDSC HC32F460 device pack.
 * The original Tail application has 16 core and 144 peripheral vectors.
 * IRQ000..IRQ127 are supplied by the matching HDSC interrupt driver. */

    .syntax unified
    .cpu cortex-m4
    .fpu fpv4-sp-d16
    .thumb

    .section .isr_vector, "a", %progbits
    .balign 1024
    .global __isr_vector
__isr_vector:
    .word _estack
    .word Reset_Handler
    .word NMI_Handler
    .word HardFault_Handler
    .word MemManage_Handler
    .word BusFault_Handler
    .word UsageFault_Handler
    .word 0
    .word 0
    .word 0
    .word 0
    .word SVC_Handler
    .word DebugMon_Handler
    .word 0
    .word PendSV_Handler
    .word SysTick_Handler
    .word IRQ000_Handler
    .word IRQ001_Handler
    .word IRQ002_Handler
    .word IRQ003_Handler
    .word IRQ004_Handler
    .word IRQ005_Handler
    .word IRQ006_Handler
    .word IRQ007_Handler
    .word IRQ008_Handler
    .word IRQ009_Handler
    .word IRQ010_Handler
    .word IRQ011_Handler
    .word IRQ012_Handler
    .word IRQ013_Handler
    .word IRQ014_Handler
    .word IRQ015_Handler
    .word IRQ016_Handler
    .word IRQ017_Handler
    .word IRQ018_Handler
    .word IRQ019_Handler
    .word IRQ020_Handler
    .word IRQ021_Handler
    .word IRQ022_Handler
    .word IRQ023_Handler
    .word IRQ024_Handler
    .word IRQ025_Handler
    .word IRQ026_Handler
    .word IRQ027_Handler
    .word IRQ028_Handler
    .word IRQ029_Handler
    .word IRQ030_Handler
    .word IRQ031_Handler
    .word IRQ032_Handler
    .word IRQ033_Handler
    .word IRQ034_Handler
    .word IRQ035_Handler
    .word IRQ036_Handler
    .word IRQ037_Handler
    .word IRQ038_Handler
    .word IRQ039_Handler
    .word IRQ040_Handler
    .word IRQ041_Handler
    .word IRQ042_Handler
    .word IRQ043_Handler
    .word IRQ044_Handler
    .word IRQ045_Handler
    .word IRQ046_Handler
    .word IRQ047_Handler
    .word IRQ048_Handler
    .word IRQ049_Handler
    .word IRQ050_Handler
    .word IRQ051_Handler
    .word IRQ052_Handler
    .word IRQ053_Handler
    .word IRQ054_Handler
    .word IRQ055_Handler
    .word IRQ056_Handler
    .word IRQ057_Handler
    .word IRQ058_Handler
    .word IRQ059_Handler
    .word IRQ060_Handler
    .word IRQ061_Handler
    .word IRQ062_Handler
    .word IRQ063_Handler
    .word IRQ064_Handler
    .word IRQ065_Handler
    .word IRQ066_Handler
    .word IRQ067_Handler
    .word IRQ068_Handler
    .word IRQ069_Handler
    .word IRQ070_Handler
    .word IRQ071_Handler
    .word IRQ072_Handler
    .word IRQ073_Handler
    .word IRQ074_Handler
    .word IRQ075_Handler
    .word IRQ076_Handler
    .word IRQ077_Handler
    .word IRQ078_Handler
    .word IRQ079_Handler
    .word IRQ080_Handler
    .word IRQ081_Handler
    .word IRQ082_Handler
    .word IRQ083_Handler
    .word IRQ084_Handler
    .word IRQ085_Handler
    .word IRQ086_Handler
    .word IRQ087_Handler
    .word IRQ088_Handler
    .word IRQ089_Handler
    .word IRQ090_Handler
    .word IRQ091_Handler
    .word IRQ092_Handler
    .word IRQ093_Handler
    .word IRQ094_Handler
    .word IRQ095_Handler
    .word IRQ096_Handler
    .word IRQ097_Handler
    .word IRQ098_Handler
    .word IRQ099_Handler
    .word IRQ100_Handler
    .word IRQ101_Handler
    .word IRQ102_Handler
    .word IRQ103_Handler
    .word IRQ104_Handler
    .word IRQ105_Handler
    .word IRQ106_Handler
    .word IRQ107_Handler
    .word IRQ108_Handler
    .word IRQ109_Handler
    .word IRQ110_Handler
    .word IRQ111_Handler
    .word IRQ112_Handler
    .word IRQ113_Handler
    .word IRQ114_Handler
    .word IRQ115_Handler
    .word IRQ116_Handler
    .word IRQ117_Handler
    .word IRQ118_Handler
    .word IRQ119_Handler
    .word IRQ120_Handler
    .word IRQ121_Handler
    .word IRQ122_Handler
    .word IRQ123_Handler
    .word IRQ124_Handler
    .word IRQ125_Handler
    .word IRQ126_Handler
    .word IRQ127_Handler
    .rept 16
    .word Default_Handler
    .endr
    .global __isr_vector_end
__isr_vector_end:

    .section .text.Reset_Handler, "ax", %progbits
    .balign 4
    .global Reset_Handler
    .thumb_func
Reset_Handler:
    /* Preserve the SRAM enable sequence in the shipped startup routine. */
    ldr r0, =0x40050804
    movs r1, #0x77
    str r1, [r0]
    ldr r0, =0x4005080C
    str r1, [r0]
    ldr r0, =0x40050800
    movw r1, #0x1100
    str r1, [r0]
    ldr r0, =0x40050804
    movs r1, #0x76
    str r1, [r0]
    ldr r0, =0x4005080C
    str r1, [r0]

    bl SystemInit
    ldr r0, =_sidata
    ldr r1, =_sdata
    ldr r2, =_edata
1:
    cmp r1, r2
    bcs 2f
    ldr r3, [r0], #4
    str r3, [r1], #4
    b 1b
2:
    ldr r1, =_sbss
    ldr r2, =_ebss
    movs r3, #0
3:
    cmp r1, r2
    bcs 4f
    str r3, [r1], #4
    b 3b
4:
    bl ycs_app_main
5:
    b 5b

    .section .text.Default_Handler, "ax", %progbits
    .global Default_Handler
    .thumb_func
Default_Handler:
    b .

    .weak NMI_Handler
    .thumb_set NMI_Handler, Default_Handler
    .weak HardFault_Handler
    .thumb_set HardFault_Handler, Default_Handler
    .weak MemManage_Handler
    .thumb_set MemManage_Handler, Default_Handler
    .weak BusFault_Handler
    .thumb_set BusFault_Handler, Default_Handler
    .weak UsageFault_Handler
    .thumb_set UsageFault_Handler, Default_Handler
    .weak SVC_Handler
    .thumb_set SVC_Handler, Default_Handler
    .weak DebugMon_Handler
    .thumb_set DebugMon_Handler, Default_Handler
    .weak PendSV_Handler
    .thumb_set PendSV_Handler, Default_Handler
    .weak SysTick_Handler
    .thumb_set SysTick_Handler, Default_Handler

    .section .note.GNU-stack, "", %progbits
