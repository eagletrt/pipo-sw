#include "bootloader-api.h"
#include "eagletrt.h"
#include "scheduler-api.h"

#include <string.h>

EAGLETRT_STATIC struct BootloaderHandler bootloader_handler;

EAGLETRT_STATIC void prv_bootloader_inactivity_timeout(void) {
    bootloader_handler.flashing = false;
}

enum BootloaderReturnCode bootloader_api_init(reboot_callback reboot) {
    memset(&bootloader_handler, 0, sizeof(bootloader_handler));

    if (reboot == nullptr) {
        return BOOTLOADER_RC_NULL_POINTER;
    }

    bootloader_handler.reboot = reboot;

    if (scheduler_api_watchdog_init(&bootloader_handler.inactivity_watchdog,
                                    BOOTLOADER_INACTIVITY_TIMEOUT_MS,
                                    prv_bootloader_inactivity_timeout) != WATCHDOG_RC_OK) {
        return BOOTLOADER_RC_WATCHDOG_ERROR;
    }

    bootloader_handler.flashing = false;

    return BOOTLOADER_RC_OK;
}

enum BootloaderReturnCode bootloader_api_reboot(void) {
    if (bootloader_handler.reboot == nullptr) {
        return BOOTLOADER_RC_NULL_POINTER;
    }

    bootloader_handler.reboot();

    return BOOTLOADER_RC_OK;
}

enum BootloaderReturnCode bootloader_api_watchdog_restart(void) {
    switch (scheduler_api_watchdog_restart(&bootloader_handler.inactivity_watchdog)) {
        case WATCHDOG_RC_OK:
            return BOOTLOADER_RC_OK;
        case WATCHDOG_RC_NULL_POINTER:
            return BOOTLOADER_RC_NULL_POINTER;
        default:
            return BOOTLOADER_RC_ERROR;
    }
    return BOOTLOADER_RC_OK;
}

enum BootloaderReturnCode bootloader_api_note_flash_activity(void) {
    enum WatchdogReturnCode rc = scheduler_api_watchdog_pet(&bootloader_handler.inactivity_watchdog);
    /* Before the FSM starts/restarts the timer, NOT_RUNNING or TIMED_OUT is expected. */
    if (rc != WATCHDOG_RC_OK && rc != WATCHDOG_RC_NOT_RUNNING && rc != WATCHDOG_RC_TIMED_OUT) {
        return BOOTLOADER_RC_WATCHDOG_ERROR;
    }

    bootloader_handler.flashing = true;
    return BOOTLOADER_RC_OK;
}

bool bootloader_api_is_flashing(void) {
    return bootloader_handler.flashing;
}
