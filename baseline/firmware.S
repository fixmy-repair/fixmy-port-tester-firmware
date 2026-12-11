/* Control image: embed the vendor bytes unchanged at the observed app base. */
.section .firmware, "a", %progbits
.balign 4
.global firmware_image_start
firmware_image_start:
    .incbin "resources/Tail-YCS.bin"
.global firmware_image_end
firmware_image_end:
