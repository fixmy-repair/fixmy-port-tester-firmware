.syntax unified
.thumb
.section .text.store_page_state, "ax", %progbits
.global store_page_state
.type store_page_state, %function
.thumb_func
store_page_state:
    /* Replaces the stock page-ID store at 0xE986. The stock function keeps
     * its new page number in r4; preserve the HDMI view bits through tests. */
    push {r0, r1, r2, lr}
    ldr r0, =0x1fff84b4
    ldrb r1, [r0]
    cmp r4, #2
    blo 1f
    cmp r4, #4
    beq 1f
    and r1, r1, #0xc0
    b 2f
1:
    movs r1, #0
2:
    orr r1, r1, r4
    strb r1, [r0]
    pop {r0, r1, r2, pc}
.size store_page_state, . - store_page_state
