# Ghidra could not decompile these two functions.
# Addresses are flash addresses; this listing may interpret literal pools as instructions.


resources\Tail-YCS.bin:     file format binary


Disassembly of section .data:

000112ac <.data+0x32ac>:
   112ac:	b510      	push	{r4, lr}
   112ae:	ed2d 8b06 	vpush	{d8-d10}
   112b2:	b088      	sub	sp, #32
   112b4:	eeb0 8a40 	vmov.f32	s16, s0
   112b8:	eef0 8a60 	vmov.f32	s17, s1
   112bc:	eeb0 9a41 	vmov.f32	s18, s2
   112c0:	2000      	movs	r0, #0
   112c2:	9006      	str	r0, [sp, #24]
   112c4:	9007      	str	r0, [sp, #28]
   112c6:	a1a0      	add	r1, pc, #640	; (adr r1, 0x11548)
   112c8:	c903      	ldmia	r1, {r0, r1}
   112ca:	e9cd 0104 	strd	r0, r1, [sp, #16]
   112ce:	ed9f 0aa0 	vldr	s0, [pc, #640]	; 0x11550
   112d2:	eef0 9a40 	vmov.f32	s19, s0
   112d6:	a09f      	add	r0, pc, #636	; (adr r0, 0x11554)
   112d8:	6800      	ldr	r0, [r0, #0]
   112da:	9003      	str	r0, [sp, #12]
   112dc:	ed9f 0a9e 	vldr	s0, [pc, #632]	; 0x11558
   112e0:	eeb4 8ac0 	vcmpe.f32	s16, s0
   112e4:	eef1 fa10 	vmrs	APSR_nzcv, fpscr
   112e8:	dd28      	ble.n	0x1133c
   112ea:	f7ff fa7b 	bl	0x107e4
   112ee:	f640 409e 	movw	r0, #3230	; 0xc9e
   112f2:	9000      	str	r0, [sp, #0]
   112f4:	f89d 400d 	ldrb.w	r4, [sp, #13]
   112f8:	f89d 200e 	ldrb.w	r2, [sp, #14]
   112fc:	18a3      	adds	r3, r4, r2
   112fe:	4621      	mov	r1, r4
   11300:	f89d 000c 	ldrb.w	r0, [sp, #12]
   11304:	22b4      	movs	r2, #180	; 0xb4
   11306:	f004 fe6a 	bl	0x15fde
   1130a:	2018      	movs	r0, #24
   1130c:	f642 61e8 	movw	r1, #12008	; 0x2ee8
   11310:	f44f 4378 	mov.w	r3, #63488	; 0xf800
   11314:	a291      	add	r2, pc, #580	; (adr r2, 0x1155c)
   11316:	e9cd 1000 	strd	r1, r0, [sp]
   1131a:	2158      	movs	r1, #88	; 0x58
   1131c:	2046      	movs	r0, #70	; 0x46
   1131e:	f005 f859 	bl	0x163d4
   11322:	2018      	movs	r0, #24
   11324:	f642 61e8 	movw	r1, #12008	; 0x2ee8
   11328:	f44f 4378 	mov.w	r3, #63488	; 0xf800
   1132c:	a28d      	add	r2, pc, #564	; (adr r2, 0x11564)
   1132e:	e9cd 1000 	strd	r1, r0, [sp]
   11332:	216e      	movs	r1, #110	; 0x6e
   11334:	203c      	movs	r0, #60	; 0x3c
   11336:	f005 f84d 	bl	0x163d4
   1133a:	e04e      	b.n	0x113da
   1133c:	eeb5 8ac0 	vcmpe.f32	s16, #0.0
   11340:	eef1 fa10 	vmrs	APSR_nzcv, fpscr
   11344:	d130      	bne.n	0x113a8
   11346:	2030      	movs	r0, #48	; 0x30
   11348:	f640 419e 	movw	r1, #3230	; 0xc9e
   1134c:	f64f 73ff 	movw	r3, #65535	; 0xffff
   11350:	aa04      	add	r2, sp, #16
   11352:	e9cd 1000 	strd	r1, r0, [sp]
   11356:	2125      	movs	r1, #37	; 0x25
   11358:	2028      	movs	r0, #40	; 0x28
   1135a:	f005 f83b 	bl	0x163d4
   1135e:	2030      	movs	r0, #48	; 0x30
   11360:	f642 61e8 	movw	r1, #12008	; 0x2ee8
   11364:	f64f 73ff 	movw	r3, #65535	; 0xffff
   11368:	aa04      	add	r2, sp, #16
   1136a:	e9cd 1000 	strd	r1, r0, [sp]
   1136e:	2158      	movs	r1, #88	; 0x58
   11370:	2028      	movs	r0, #40	; 0x28
   11372:	f005 f82f 	bl	0x163d4
   11376:	2030      	movs	r0, #48	; 0x30
   11378:	f247 31af 	movw	r1, #29615	; 0x73af
   1137c:	f64f 73ff 	movw	r3, #65535	; 0xffff
   11380:	aa04      	add	r2, sp, #16
   11382:	e9cd 1000 	strd	r1, r0, [sp]
   11386:	218c      	movs	r1, #140	; 0x8c
   11388:	2028      	movs	r0, #40	; 0x28
   1138a:	f005 f823 	bl	0x163d4
   1138e:	ed9f 0a77 	vldr	s0, [pc, #476]	; 0x1156c
   11392:	4877      	ldr	r0, [pc, #476]	; (0x11570)
   11394:	ed80 0a0a 	vstr	s0, [r0, #40]	; 0x28
   11398:	ed9f 0a74 	vldr	s0, [pc, #464]	; 0x1156c
   1139c:	ed80 0a0b 	vstr	s0, [r0, #44]	; 0x2c
   113a0:	b008      	add	sp, #32
   113a2:	ecbd 8b06 	vpop	{d8-d10}
   113a6:	bd10      	pop	{r4, pc}
   113a8:	ee18 0a10 	vmov	r0, s16
   113ac:	f00f f880 	bl	0x204b0
   113b0:	ec41 0b1a 	vmov	d10, r0, r1
   113b4:	ed8d ab00 	vstr	d10, [sp]
   113b8:	a26e      	add	r2, pc, #440	; (adr r2, 0x11574)
   113ba:	2106      	movs	r1, #6
   113bc:	a806      	add	r0, sp, #24
   113be:	f7fd f883 	bl	0xe4c8
   113c2:	2030      	movs	r0, #48	; 0x30
   113c4:	f640 419e 	movw	r1, #3230	; 0xc9e
   113c8:	f64f 73ff 	movw	r3, #65535	; 0xffff
   113cc:	aa06      	add	r2, sp, #24
   113ce:	e9cd 1000 	strd	r1, r0, [sp]
   113d2:	2125      	movs	r1, #37	; 0x25
   113d4:	2028      	movs	r0, #40	; 0x28
   113d6:	f004 fffd 	bl	0x163d4
   113da:	2000      	movs	r0, #0
   113dc:	9006      	str	r0, [sp, #24]
   113de:	9007      	str	r0, [sp, #28]
   113e0:	ee18 0a90 	vmov	r0, s17
   113e4:	f00f f864 	bl	0x204b0
   113e8:	ec41 0b1a 	vmov	d10, r0, r1
   113ec:	ed9f 0b63 	vldr	d0, [pc, #396]	; 0x1157c
   113f0:	ec53 2b10 	vmov	r2, r3, d0
   113f4:	f00e ff3c 	bl	0x20270
   113f8:	d24c      	bcs.n	0x11494
   113fa:	eeb0 0a08 	vmov.f32	s0, #8	; 0x40400000  3.0
   113fe:	eeb4 8ac0 	vcmpe.f32	s16, s0
   11402:	eef1 fa10 	vmrs	APSR_nzcv, fpscr
   11406:	dd33      	ble.n	0x11470
   11408:	f7ff f9ec 	bl	0x107e4
   1140c:	f642 60e8 	movw	r0, #12008	; 0x2ee8
   11410:	9000      	str	r0, [sp, #0]
   11412:	f89d 400d 	ldrb.w	r4, [sp, #13]
   11416:	f89d 200e 	ldrb.w	r2, [sp, #14]
   1141a:	eb04 0442 	add.w	r4, r4, r2, lsl #1
   1141e:	f89d 200f 	ldrb.w	r2, [sp, #15]
   11422:	18a3      	adds	r3, r4, r2
   11424:	f89d 400d 	ldrb.w	r4, [sp, #13]
   11428:	f89d 200e 	ldrb.w	r2, [sp, #14]
   1142c:	4414      	add	r4, r2
   1142e:	f89d 200f 	ldrb.w	r2, [sp, #15]
   11432:	18a1      	adds	r1, r4, r2
   11434:	f89d 000c 	ldrb.w	r0, [sp, #12]
   11438:	22b4      	movs	r2, #180	; 0xb4
   1143a:	f004 fdd0 	bl	0x15fde
   1143e:	2018      	movs	r0, #24
   11440:	f642 61e8 	movw	r1, #12008	; 0x2ee8
   11444:	f44f 4378 	mov.w	r3, #63488	; 0xf800
   11448:	a244      	add	r2, pc, #272	; (adr r2, 0x1155c)
   1144a:	e9cd 1000 	strd	r1, r0, [sp]
   1144e:	2158      	movs	r1, #88	; 0x58
   11450:	2046      	movs	r0, #70	; 0x46
   11452:	f004 ffbf 	bl	0x163d4
   11456:	2018      	movs	r0, #24
   11458:	f642 61e8 	movw	r1, #12008	; 0x2ee8
   1145c:	f44f 4378 	mov.w	r3, #63488	; 0xf800
   11460:	a240      	add	r2, pc, #256	; (adr r2, 0x11564)
   11462:	e9cd 1000 	strd	r1, r0, [sp]
   11466:	216e      	movs	r1, #110	; 0x6e
   11468:	203c      	movs	r0, #60	; 0x3c
   1146a:	f004 ffb3 	bl	0x163d4
   1146e:	e04c      	b.n	0x1150a
   11470:	ed9f 0a3e 	vldr	s0, [pc, #248]	; 0x1156c
   11474:	483e      	ldr	r0, [pc, #248]	; (0x11570)
   11476:	ed80 0a0a 	vstr	s0, [r0, #40]	; 0x28
   1147a:	2030      	movs	r0, #48	; 0x30
   1147c:	f642 61e8 	movw	r1, #12008	; 0x2ee8
   11480:	f64f 73ff 	movw	r3, #65535	; 0xffff
   11484:	aa04      	add	r2, sp, #16
   11486:	e9cd 1000 	strd	r1, r0, [sp]
   1148a:	2158      	movs	r1, #88	; 0x58
   1148c:	2028      	movs	r0, #40	; 0x28
   1148e:	f004 ffa1 	bl	0x163d4
   11492:	e03a      	b.n	0x1150a
   11494:	eef5 8ac0 	vcmpe.f32	s17, #0.0
   11498:	eef1 fa10 	vmrs	APSR_nzcv, fpscr
   1149c:	d111      	bne.n	0x114c2
   1149e:	ed9f 0a33 	vldr	s0, [pc, #204]	; 0x1156c
   114a2:	4833      	ldr	r0, [pc, #204]	; (0x11570)
   114a4:	ed80 0a0a 	vstr	s0, [r0, #40]	; 0x28
   114a8:	2030      	movs	r0, #48	; 0x30
   114aa:	f642 61e8 	movw	r1, #12008	; 0x2ee8
   114ae:	f64f 73ff 	movw	r3, #65535	; 0xffff
   114b2:	aa04      	add	r2, sp, #16
   114b4:	e9cd 1000 	strd	r1, r0, [sp]
   114b8:	2158      	movs	r1, #88	; 0x58
   114ba:	2028      	movs	r0, #40	; 0x28
   114bc:	f004 ff8a 	bl	0x163d4
   114c0:	e023      	b.n	0x1150a
   114c2:	ee18 0a90 	vmov	r0, s17
   114c6:	f00e fff3 	bl	0x204b0
   114ca:	ec41 0b1a 	vmov	d10, r0, r1
   114ce:	ec53 2b1a 	vmov	r2, r3, d10
   114d2:	a02c      	add	r0, pc, #176	; (adr r0, 0x11584)
   114d4:	f7fc ffec 	bl	0xe4b0
   114d8:	ee18 0a90 	vmov	r0, s17
   114dc:	f00e ffe8 	bl	0x204b0
   114e0:	ec41 0b1a 	vmov	d10, r0, r1
   114e4:	ed8d ab00 	vstr	d10, [sp]
   114e8:	a222      	add	r2, pc, #136	; (adr r2, 0x11574)
   114ea:	2106      	movs	r1, #6
   114ec:	a806      	add	r0, sp, #24
   114ee:	f7fc ffeb 	bl	0xe4c8
   114f2:	2030      	movs	r0, #48	; 0x30
   114f4:	f642 61e8 	movw	r1, #12008	; 0x2ee8
   114f8:	f64f 73ff 	movw	r3, #65535	; 0xffff
   114fc:	aa06      	add	r2, sp, #24
   114fe:	e9cd 1000 	strd	r1, r0, [sp]
   11502:	2158      	movs	r1, #88	; 0x58
   11504:	2028      	movs	r0, #40	; 0x28
   11506:	f004 ff65 	bl	0x163d4
   1150a:	2000      	movs	r0, #0
   1150c:	9006      	str	r0, [sp, #24]
   1150e:	9007      	str	r0, [sp, #28]
   11510:	ee19 0a10 	vmov	r0, s18
   11514:	f00e ffcc 	bl	0x204b0
   11518:	ec41 0b1a 	vmov	d10, r0, r1
   1151c:	ed8d ab00 	vstr	d10, [sp]
   11520:	a214      	add	r2, pc, #80	; (adr r2, 0x11574)
   11522:	2106      	movs	r1, #6
   11524:	a806      	add	r0, sp, #24
   11526:	f7fc ffcf 	bl	0xe4c8
   1152a:	2030      	movs	r0, #48	; 0x30
   1152c:	f247 31af 	movw	r1, #29615	; 0x73af
   11530:	f64f 73ff 	movw	r3, #65535	; 0xffff
   11534:	aa06      	add	r2, sp, #24
   11536:	e9cd 1000 	strd	r1, r0, [sp]
   1153a:	218c      	movs	r1, #140	; 0x8c
   1153c:	2028      	movs	r0, #40	; 0x28
   1153e:	f004 ff49 	bl	0x163d4
   11542:	bf00      	nop
   11544:	e72c      	b.n	0x113a0
   11546:	0000      	movs	r0, r0
   11548:	2e30      	cmp	r6, #48	; 0x30
   1154a:	3030      	adds	r0, #48	; 0x30
   1154c:	0030      	movs	r0, r6
   1154e:	0000      	movs	r0, r0
   11550:	51ec      	str	r4, [r5, r7]
   11552:	3e38      	subs	r6, #56	; 0x38
   11554:	2305      	movs	r3, #5
   11556:	0232      	lsls	r2, r6, #8
   11558:	0000      	movs	r0, r0
   1155a:	4210      	tst	r0, r2
   1155c:	4853      	ldr	r0, [pc, #332]	; (0x116ac)
   1155e:	524f      	strh	r7, [r1, r1]
   11560:	0054      	lsls	r4, r2, #1
   11562:	0000      	movs	r0, r0
   11564:	4943      	ldr	r1, [pc, #268]	; (0x11674)
   11566:	4352      	muls	r2, r2
   11568:	4955      	ldr	r1, [pc, #340]	; (0x116c0)
   1156a:	0054      	lsls	r4, r2, #1
   1156c:	0000      	movs	r0, r0
   1156e:	0000      	movs	r0, r0
   11570:	8528      	strh	r0, [r5, #40]	; 0x28
   11572:	1fff      	subs	r7, r7, #7
   11574:	2e25      	cmp	r6, #37	; 0x25
   11576:	6633      	str	r3, [r6, #96]	; 0x60
   11578:	0000      	movs	r0, r0
   1157a:	0000      	movs	r0, r0
   1157c:	3333      	adds	r3, #51	; 0x33
   1157e:	3333      	adds	r3, #51	; 0x33
   11580:	3333      	adds	r3, #51	; 0x33
   11582:	401b      	ands	r3, r3
   11584:	7543      	strb	r3, [r0, #21]
   11586:	7272      	strb	r2, [r6, #9]
   11588:	6e65      	ldr	r5, [r4, #100]	; 0x64
   1158a:	4374      	muls	r4, r6
   1158c:	7275      	strb	r5, [r6, #9]
   1158e:	6572      	str	r2, [r6, #84]	; 0x54
   11590:	746e      	strb	r6, [r5, #17]
   11592:	3d20      	subs	r5, #32
   11594:	2e25      	cmp	r6, #37	; 0x25
   11596:	6633      	str	r3, [r6, #96]	; 0x60
   11598:	0a0d      	lsrs	r5, r1, #8
	...



resources\Tail-YCS.bin:     file format binary


Disassembly of section .data:

00015258 <.data+0x7258>:
   15258:	b530      	push	{r4, r5, lr}
   1525a:	ed2d 8b06 	vpush	{d8-d10}
   1525e:	b08b      	sub	sp, #44	; 0x2c
   15260:	4604      	mov	r4, r0
   15262:	460d      	mov	r5, r1
   15264:	eef0 8a40 	vmov.f32	s17, s0
   15268:	eeb0 9a60 	vmov.f32	s18, s1
   1526c:	eef0 9a41 	vmov.f32	s19, s2
   15270:	ed9f 0a4c 	vldr	s0, [pc, #304]	; 0x153a4
   15274:	eec8 0a80 	vdiv.f32	s1, s17, s0
   15278:	eeb0 8a60 	vmov.f32	s16, s1
   1527c:	a14a      	add	r1, pc, #296	; (adr r1, 0x153a8)
   1527e:	c903      	ldmia	r1, {r0, r1}
   15280:	e9cd 0109 	strd	r0, r1, [sp, #36]	; 0x24
   15284:	a14a      	add	r1, pc, #296	; (adr r1, 0x153b0)
   15286:	c903      	ldmia	r1, {r0, r1}
   15288:	e9cd 0107 	strd	r0, r1, [sp, #28]
   1528c:	eeb4 8ac9 	vcmpe.f32	s16, s18
   15290:	eef1 fa10 	vmrs	APSR_nzcv, fpscr
   15294:	dd12      	ble.n	0x152bc
   15296:	eeb2 0a04 	vmov.f32	s0, #36	; 0x41200000  10.0
   1529a:	eeb4 8ac0 	vcmpe.f32	s16, s0
   1529e:	eef1 fa10 	vmrs	APSR_nzcv, fpscr
   152a2:	d20b      	bcs.n	0x152bc
   152a4:	2010      	movs	r0, #16
   152a6:	f642 61e8 	movw	r1, #12008	; 0x2ee8
   152aa:	e9cd 1000 	strd	r1, r0, [sp]
   152ae:	b2a9      	uxth	r1, r5
   152b0:	b2a0      	uxth	r0, r4
   152b2:	2300      	movs	r3, #0
   152b4:	aa09      	add	r2, sp, #36	; 0x24
   152b6:	f001 f88d 	bl	0x163d4
   152ba:	e06e      	b.n	0x1539a
   152bc:	eeb4 8ae9 	vcmpe.f32	s16, s19
   152c0:	eef1 fa10 	vmrs	APSR_nzcv, fpscr
   152c4:	d225      	bcs.n	0x15312
   152c6:	ee18 0a10 	vmov	r0, s16
   152ca:	f00b f8f1 	bl	0x204b0
   152ce:	ec41 0b1a 	vmov	d10, r0, r1
   152d2:	ed9f 0b39 	vldr	d0, [pc, #228]	; 0x153b8
   152d6:	ec53 2b10 	vmov	r2, r3, d0
   152da:	f00a ffc9 	bl	0x20270
   152de:	d218      	bcs.n	0x15312
   152e0:	ee18 0a10 	vmov	r0, s16
   152e4:	f00b f8e4 	bl	0x204b0
   152e8:	ec41 0b1a 	vmov	d10, r0, r1
   152ec:	ed8d ab00 	vstr	d10, [sp]
   152f0:	a233      	add	r2, pc, #204	; (adr r2, 0x153c0)
   152f2:	2114      	movs	r1, #20
   152f4:	a802      	add	r0, sp, #8
   152f6:	f7f9 f8e7 	bl	0xe4c8
   152fa:	2010      	movs	r0, #16
   152fc:	f44f 4178 	mov.w	r1, #63488	; 0xf800
   15300:	e9cd 1000 	strd	r1, r0, [sp]
   15304:	b2a9      	uxth	r1, r5
   15306:	b2a0      	uxth	r0, r4
   15308:	2300      	movs	r3, #0
   1530a:	aa02      	add	r2, sp, #8
   1530c:	f001 f862 	bl	0x163d4
   15310:	e043      	b.n	0x1539a
   15312:	eeb2 0a04 	vmov.f32	s0, #36	; 0x41200000  10.0
   15316:	eeb4 8ac0 	vcmpe.f32	s16, s0
   1531a:	eef1 fa10 	vmrs	APSR_nzcv, fpscr
   1531e:	db0b      	blt.n	0x15338
   15320:	2010      	movs	r0, #16
   15322:	f44f 4178 	mov.w	r1, #63488	; 0xf800
   15326:	e9cd 1000 	strd	r1, r0, [sp]
   1532a:	b2a9      	uxth	r1, r5
   1532c:	b2a0      	uxth	r0, r4
   1532e:	2300      	movs	r3, #0
   15330:	aa09      	add	r2, sp, #36	; 0x24
   15332:	f001 f84f 	bl	0x163d4
   15336:	e030      	b.n	0x1539a
   15338:	ee18 0a10 	vmov	r0, s16
   1533c:	f00b f8b8 	bl	0x204b0
   15340:	ec41 0b1a 	vmov	d10, r0, r1
   15344:	ed9f 0b1c 	vldr	d0, [pc, #112]	; 0x153b8
   15348:	ec53 2b10 	vmov	r2, r3, d0
   1534c:	f00a fe56 	bl	0x1fffc
   15350:	d20b      	bcs.n	0x1536a
   15352:	2010      	movs	r0, #16
   15354:	f44f 4178 	mov.w	r1, #63488	; 0xf800
   15358:	e9cd 1000 	strd	r1, r0, [sp]
   1535c:	b2a9      	uxth	r1, r5
   1535e:	b2a0      	uxth	r0, r4
   15360:	2300      	movs	r3, #0
   15362:	aa07      	add	r2, sp, #28
   15364:	f001 f836 	bl	0x163d4
   15368:	e017      	b.n	0x1539a
   1536a:	ee18 0a10 	vmov	r0, s16
   1536e:	f00b f89f 	bl	0x204b0
   15372:	ec41 0b1a 	vmov	d10, r0, r1
   15376:	ed8d ab00 	vstr	d10, [sp]
   1537a:	a211      	add	r2, pc, #68	; (adr r2, 0x153c0)
   1537c:	2114      	movs	r1, #20
   1537e:	a802      	add	r0, sp, #8
   15380:	f7f9 f8a2 	bl	0xe4c8
   15384:	2010      	movs	r0, #16
   15386:	f642 61e8 	movw	r1, #12008	; 0x2ee8
   1538a:	e9cd 1000 	strd	r1, r0, [sp]
   1538e:	b2a9      	uxth	r1, r5
   15390:	b2a0      	uxth	r0, r4
   15392:	2300      	movs	r3, #0
   15394:	aa02      	add	r2, sp, #8
   15396:	f001 f81d 	bl	0x163d4
   1539a:	b00b      	add	sp, #44	; 0x2c
   1539c:	ecbd 8b06 	vpop	{d8-d10}
   153a0:	bd30      	pop	{r4, r5, pc}
   153a2:	0000      	movs	r0, r0
   153a4:	0000      	movs	r0, r0
   153a6:	447a      	add	r2, pc
   153a8:	4f20      	ldr	r7, [pc, #128]	; (0x1542c)
   153aa:	204c      	movs	r0, #76	; 0x4c
   153ac:	0020      	movs	r0, r4
   153ae:	0000      	movs	r0, r0
   153b0:	4720      	bx	r4
   153b2:	444e      	add	r6, r9
   153b4:	0020      	movs	r0, r4
   153b6:	0000      	movs	r0, r0
   153b8:	999a      	ldr	r1, [sp, #616]	; 0x268
   153ba:	9999      	ldr	r1, [sp, #612]	; 0x264
   153bc:	9999      	ldr	r1, [sp, #612]	; 0x264
   153be:	3fb9      	subs	r7, #185	; 0xb9
   153c0:	2e25      	cmp	r6, #37	; 0x25
   153c2:	6633      	str	r3, [r6, #96]	; 0x60
   153c4:	0000      	movs	r0, r0
	...
