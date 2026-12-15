FixMY Gen2 firmware beta - friend hardware test
================================================

This bundle is ONLY for the second-generation YCS tail tester. Do not use it
on the first-generation YCS/iBridge A3 or the Mechanic tester.

IMPORTANT: This image is not yet verified to boot on real Gen2 hardware.
An earlier Gen2 candidate transferred successfully but left the only tested
unit with a black screen and no serial response. The new image has several
startup fixes, but recovery from a failed boot may require an SWD programmer.
Use a spare tester whose loss you can accept. The BIN does not contain or
overwrite a bootloader image; the resident bootloader has not been dumped.

Files:
  FixMY-Gen2-Flasher.exe                 Windows graphical flasher
  USBFIX-FixMY-gen2-v0.4.7-unverified.bin  Exact image sent by the flasher
  image-manifest.json                    Image size and SHA-256 check

Keep these files together in the same folder. The flasher refuses to start
if the BIN is missing, changed, or invalid.

1. Disconnect any HDMI adapter or target board from the tester.
2. Connect the second-generation YCS tester to the Windows PC and turn it on.
3. Open FixMY-Gen2-Flasher.exe. Select its COM port and click Test connection.
   E1 must acknowledge before attempting the update. The E1 reply does not
   identify the hardware model, so confirm the case yourself.
4. Click Flash beta image, read the confirmation, then wait until F5 is
   acknowledged. Keep power and USB connected during the transfer.
5. Check that the tester boots. Test Type C and HDMI page navigation and a
   known-good, unpowered board. Record the screen and any result or failure.

If E1 fails, the tester has a black screen, or the update stops, do not
repeatedly click Flash. Save the error and contact FixMY for recovery work.

Offline Windows bundle check (optional):
  FixMY-Gen2-Flasher.exe --self-test-file check.json

Report back: tester model/case photo, COM port, whether E1 acknowledged,
whether F5 acknowledged, boot screen photo, and Type C/HDMI result photos.
