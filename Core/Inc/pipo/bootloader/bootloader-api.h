#ifndef BOOTLOADER_API_H
#define BOOTLOADER_API_H

#include "bootloader.h"

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/*!
 * \brief Initialize the flashing state and register its inactivity watchdog.
 *
 * \param[in] reboot Callback used to reboot the MCU.
 * \retval BOOTLOADER_RC_OK Initialization succeeded.
 * \retval BOOTLOADER_RC_NULL_POINTER The reboot callback is null.
 * \retval BOOTLOADER_RC_WATCHDOG_ERROR The inactivity watchdog could not be initialized.
 */
enum BootloaderReturnCode bootloader_api_init(reboot_callback reboot);

/*!
 * \brief Reboots the MCU using the configured callback.
 *
 * \retval BOOTLOADER_RC_OK The reboot callback was called.
 * \retval BOOTLOADER_RC_NULL_POINTER No reboot callback is configured.
 */
enum BootloaderReturnCode bootloader_api_reboot(void);

/*!
 * \brief Restarts the inactivity watchdog when entering flashing mode.
 * \retval BOOTLOADER_RC_OK The watchdog was restarted.
 * \retval BOOTLOADER_RC_NULL_POINTER A required watchdog pointer is null.
 * \retval BOOTLOADER_RC_ERROR The watchdog could not be restarted.
 */
enum BootloaderReturnCode bootloader_api_watchdog_restart(void);

/*!
 * \brief Records CAN activity from another board's flashing session.
 * \retval BOOTLOADER_RC_OK Activity was recorded.
 * \retval BOOTLOADER_RC_WATCHDOG_ERROR The watchdog could not be petted.
 */
enum BootloaderReturnCode bootloader_api_note_flash_activity(void);

/*!
 * \brief Checks whether the MCU is in flashing mode.
 *
 * \retval true The MCU is in flashing mode.
 * \retval false The MCU is not in flashing mode.
 */
bool bootloader_api_is_flashing(void);

#endif // BOOTLOADER_API_H
