#ifndef YCS_PREFS_H
#define YCS_PREFS_H

#include <stdint.h>

/* Read one-byte setting IDs 5..9 from the original two-sector flash log. */
uint8_t ycs_prefs_read_byte(uint8_t id, uint8_t *value);

/* Read the original seven-byte ID 0 firmware-version record, with a NUL
 * terminator for display. Returns zero if the record is absent or malformed. */
uint8_t ycs_prefs_read_version(char version[8]);

/* Recreates the compare step at original 0x1D318 without writing flash. */
uint8_t ycs_prefs_version_needs_update(void);

/* Save boot flag ID 1 or a menu setting ID 5..9. Returns 1 only when the
 * value was saved or was already unchanged.
 * The hardware write backend is compiled out unless the build explicitly
 * sets YCS_ALLOW_PREF_FLASH_WRITES=1 after a full device backup. */
uint8_t ycs_prefs_write_byte(uint8_t id, uint8_t value);

/* The USB updater's boot-entry command needs only ID 1 = 0x11. This writer
 * is present independently of the menu-preference write build switch. */
uint8_t ycs_prefs_write_boot_flag(void);

/* Same gated backend for the seven ASCII digits stored under ID 0. */
uint8_t ycs_prefs_write_version(const uint8_t version[7]);

#endif
