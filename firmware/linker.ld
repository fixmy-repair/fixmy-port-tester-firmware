/* Experimental application layout. Do not flash the current prototype. */
ENTRY(Reset_Handler)

MEMORY
{
    FLASH (rx)  : ORIGIN = 0x0000E000, LENGTH = 0x00072000
    RAM   (rwx) : ORIGIN = 0x1FFF8000, LENGTH = 0x00006438
}

_estack = ORIGIN(RAM) + LENGTH(RAM);
_stack_reserve = 0xC00;

PHDRS
{
    flash PT_LOAD FLAGS(5);
    ram PT_LOAD FLAGS(6);
}

SECTIONS
{
    .isr_vector ORIGIN(FLASH) :
    {
        KEEP(*(.isr_vector))
    } > FLASH :flash

    .text :
    {
        . = ALIGN(4);
        /* Keep the exact original detector for binary-level comparison even
         * though the live loop uses the broader activity trigger. */
        KEEP(*(.text.ycs_connector_detect))
        *(.text*)
        *(.rodata*)
        . = ALIGN(4);
    } > FLASH :flash

    .ARM.exidx :
    {
        *(.ARM.exidx*)
    } > FLASH :flash

    .data : ALIGN(4)
    {
        _sdata = .;
        *(.data*)
        . = ALIGN(4);
        _edata = .;
    } > RAM AT> FLASH :ram
    _sidata = LOADADDR(.data);

    .bss (NOLOAD) : ALIGN(4)
    {
        _sbss = .;
        *(.bss*)
        *(COMMON)
        . = ALIGN(4);
        _ebss = .;
    } > RAM :NONE

    .noinit (NOLOAD) : ALIGN(4)
    {
        *(.noinit*)
        . = ALIGN(4);
    } > RAM :NONE

    _end = .;
}

ASSERT(SIZEOF(.isr_vector) == 640, "Expected 160 vector words")
ASSERT(_end + _stack_reserve <= _estack, "Prototype RAM overlaps reserved stack")
ASSERT(ADDR(.isr_vector) == 0xE000, "Application vectors must begin at 0xE000")
