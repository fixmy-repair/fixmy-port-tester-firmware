/* Standalone second-generation application layout. A complete application
 * must link at 0x5000 and fit below the updater staging area at 0x28000.
 * No output section can occupy the resident bootloader below 0x5000. */
ENTRY(Reset_Handler)

MEMORY {
  APP (rx) : ORIGIN = 0x00005000, LENGTH = 0x00023000
  RAM (rwx) : ORIGIN = 0x1FFF8000, LENGTH = 0x000243F0
}

__stack_top = ORIGIN(RAM) + LENGTH(RAM);

SECTIONS {
  .isr_vector ORIGIN(APP) : ALIGN(4) {
    KEEP(*(.isr_vector))
  } > APP

  .text : ALIGN(4) {
    *(.text .text.*)
    *(.rodata .rodata.*)
    . = ALIGN(4);
  } > APP

  .data : ALIGN(4) {
    __data_start = .;
    *(.data .data.*)
    . = ALIGN(4);
    __data_end = .;
  } > RAM AT> APP
  __data_load = LOADADDR(.data);

  .bss (NOLOAD) : ALIGN(4) {
    __bss_start = .;
    *(.bss .bss.* COMMON)
    . = ALIGN(4);
    __bss_end = .;
  } > RAM

  /DISCARD/ : { *(.comment) *(.note*) *(.ARM.attributes) }
}

ASSERT(ADDR(.isr_vector) == 0x5000, "Application vector moved")
ASSERT(__data_load + SIZEOF(.data) <= 0x28000,
       "Application image overlaps updater staging")
ASSERT(__bss_end <= __stack_top, "RAM data overlaps stack top")
