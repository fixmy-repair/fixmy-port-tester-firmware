ENTRY(firmware_reset_vector)
firmware_reset_vector = 0x0000e38d;

MEMORY
{
    FLASH (rx) : ORIGIN = 0x0000e000, LENGTH = 0x0002c0c8
}

SECTIONS
{
    .firmware ORIGIN(FLASH) :
    {
        KEEP(*(.firmware))
    } > FLASH
}

ASSERT(SIZEOF(.firmware) == LENGTH(FLASH), "Firmware image size changed")
