#ifndef BOOTLOADER_H
#define BOOTLOADER_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "watchdogs.h"

/*!
 * \brief Inclusive CAN identifier range reserved for flashing traffic.
 */
#define BOOTLOADER_CAN_FLASH_ID_MIN CAN_PRIMARY_MESSAGE_FRAME_ID_ECUFLASHINGTX
#define BOOTLOADER_CAN_FLASH_ID_MAX CAN_PRIMARY_MESSAGE_FRAME_ID_STEERINGBOARDFLASHINGRX

/*!
 * \brief Return to normal operation after this many ms without flashing traffic.
 */
#define BOOTLOADER_INACTIVITY_TIMEOUT_MS (500U)

/*!
 * \brief Reboot callback
 */
typedef void (*reboot_callback)(void);

/*!
 * \brief The handler containing the handlers for the watchdog and the state of the
 * module
 */
struct BootloaderHandler {
    struct Watchdog inactivity_watchdog;
    reboot_callback reboot;
    bool flashing;
};

/*!
 * \brief Return codes for the bootloader module APIs.
 */
enum BootloaderReturnCode {
    BOOTLOADER_RC_OK = 0,         /*!< Operation completed successfully. */
    BOOTLOADER_RC_NULL_POINTER,   /*!< A required pointer argument was null. */
    BOOTLOADER_RC_WATCHDOG_ERROR, /*!< A watchdog operation failed. */
    BOOTLOADER_RC_ERROR,          /*!< Operation failed for another reason. */
};

#endif // BOOTLOADER_H
