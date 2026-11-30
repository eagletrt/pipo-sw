/*!
 * \file pipo-fsm-api.c
 * \author Mario Mazzara
 * \date 2026-11-23
 * \brief Implementation of the pipo FSM api
 */
#include "eagletrt-api.h"
#include "eagletrt-fsm-api.h"
#include "pipo-fsm-api.h"
#include "eagletrt-fsm.h"
#include "post-api.h"
#include "scheduler-api.h"
#include "bootloader-api.h"
#include "can-communication-api.h"
#include "can-communication.h"

EAGLETRT_STATIC struct FSMHandler fsm_handler;

void prv_start_tasks(void *data) {
    EAGLETRT_API_UNUSED(data);
    scheduler_api_task_start(TASK_STATUS_LED);
    scheduler_api_task_start(TASK_STATUS_CAN);
    scheduler_api_task_start(TASK_FEEDBACK_CAN);
    scheduler_api_task_start(TASK_ACQUISITION_UPDATE_DATA);
    scheduler_api_task_start(TASK_ACQUISITION_PRINT_DATA);
}
void prv_stop_tasks(void *data) {
    EAGLETRT_API_UNUSED(data);
    scheduler_api_task_stop(TASK_STATUS_LED);
    scheduler_api_task_stop(TASK_STATUS_CAN);
    scheduler_api_task_stop(TASK_FEEDBACK_CAN);
    scheduler_api_task_stop(TASK_ACQUISITION_UPDATE_DATA);
    scheduler_api_task_stop(TASK_ACQUISITION_PRINT_DATA);
}

// _______ INIT ______
struct Transition init_transition_list[] = {
    { .to = PIPO_FSM_IDLE, .function = prv_start_tasks },
    { .to = PIPO_FSM_FATAL, .function = NULL },
};
void prv_init(void *data) {
    enum PostReturnCode rc = post_api_run((struct PostInitData *)data);
    if (rc != POST_RC_OK) {
        fsm_api_transition_to(&fsm_handler, PIPO_FSM_FATAL);
    } else {
        fsm_api_transition_to(&fsm_handler, PIPO_FSM_IDLE);
    }
}
// ___________________

// _______ IDLE ______
struct Transition idle_transition_list[] = {
    { .to = PIPO_FSM_FLASH, .function = prv_stop_tasks },
    { .to = PIPO_FSM_FATAL, .function = prv_stop_tasks },
};

void prv_idle(void *data) {
    EAGLETRT_API_UNUSED(data);
    if (can_communication_api_process_rx(CAN_COMMUNICATION_NETWORK_PRIMARY) != CAN_COMMUNICATION_RC_OK) {
        fsm_api_transition_to(&fsm_handler, PIPO_FSM_FATAL);
        return;
    }
    enum TasksReturnCode rc = scheduler_api_task_routine();
    if (rc != TASKS_RC_OK) {
        fsm_api_transition_to(&fsm_handler, PIPO_FSM_FATAL);
        return;
    }
    if (bootloader_api_is_flashing()) {
        if (bootloader_api_watchdog_restart() != BOOTLOADER_RC_OK) {
            fsm_api_transition_to(&fsm_handler, PIPO_FSM_FATAL);
        } else {
            fsm_api_transition_to(&fsm_handler, PIPO_FSM_FLASH);
        }
    }
}
// ___________________

// ______ FLASH ______
struct Transition flash_transition_list[] = {
    { .to = PIPO_FSM_IDLE, .function = prv_start_tasks },
    { .to = PIPO_FSM_FATAL, .function = NULL },
};

void prv_flash(void *data) {
    EAGLETRT_API_UNUSED(data);
    if (scheduler_api_watchdog_routine() != WATCHDOG_RC_OK) {
        fsm_api_transition_to(&fsm_handler, PIPO_FSM_FATAL);
        return;
    }
    if (bootloader_api_is_flashing() == false) {
        fsm_api_transition_to(&fsm_handler, PIPO_FSM_IDLE);
        return;
    }
    if (can_communication_api_process_rx(CAN_COMMUNICATION_NETWORK_PRIMARY) != CAN_COMMUNICATION_RC_OK) {
        fsm_api_transition_to(&fsm_handler, PIPO_FSM_FATAL);
        return;
    }
}
// ___________________

// ______ FATAL ______
struct Transition fatal_transition_list[] = {
    { .to = PIPO_FSM_FATAL, .function = NULL },
};
void prv_fatal(void *data) {
    EAGLETRT_API_UNUSED(data);
    return;
}
// ___________________

struct State state_list[PIPO_FSM_STATE_COUNT] = {
    { .id = PIPO_FSM_INIT,
      .function = prv_init,
      .next_default = PIPO_FSM_INIT,
      .transitions = init_transition_list,
      .num_transitions = EAGLETRT_FSM_TRANSITION_LEN(init_transition_list) },
    { .id = PIPO_FSM_IDLE,
      .function = prv_idle,
      .next_default = PIPO_FSM_IDLE,
      .transitions = idle_transition_list,
      .num_transitions = EAGLETRT_FSM_TRANSITION_LEN(idle_transition_list) },
    { .id = PIPO_FSM_FLASH,
      .function = prv_flash,
      .next_default = PIPO_FSM_FLASH,
      .transitions = flash_transition_list,
      .num_transitions = EAGLETRT_FSM_TRANSITION_LEN(flash_transition_list) },
    { .id = PIPO_FSM_FATAL,
      .function = prv_fatal,
      .next_default = PIPO_FSM_FATAL,
      .transitions = fatal_transition_list,
      .num_transitions = EAGLETRT_FSM_TRANSITION_LEN(fatal_transition_list) }
};

enum PipoFsmReturnCode pipo_fsm_api_init() {
    enum FSMReturnCode rc = fsm_api_init(&fsm_handler, state_list, PIPO_FSM_STATE_COUNT, PIPO_FSM_INIT);
    if (rc != FSM_RC_OK) {
        return PIPO_FSM_RC_ERROR;
    }
    return PIPO_FSM_RC_OK;
}
enum PipoFsmStates pipo_fsm_api_get_state() {
    return (enum PipoFsmStates)fsm_api_get_state(&fsm_handler);
}
enum FSMReturnCode pipo_fsm_api_run_state(void *data) {
    return fsm_api_run_state(&fsm_handler, data);
}
