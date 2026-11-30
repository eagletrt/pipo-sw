/*!
 * \file scheduler-api.c
 * \author Mario Mazzara
 * \date 2026-11-23
 * \brief Implementation of the scheduler module APIs
 */

#include "scheduler-api.h"

#include "eagletrt.h"
#include "can-primary.h"
#include "tasks-api.h"
#include "timebase-api.h"
#include "watchdogs-api.h"

#include "acquisition-api.h"
#include "feedback-api.h"
#include "status-api.h"

#include <string.h>

EAGLETRT_STATIC struct SchedulerHandler handler;

EAGLETRT_STATIC TaskList task_list = {
    {
        .task_id = TASK_STATUS_LED,
        .state = TASKS_STATE_ENABLED,
        .repeats = 0U,
        .function = status_api_task_led,
        .interval = 200U,
        .start = 0U,
    },
    {
        .task_id = TASK_STATUS_CAN,
        .state = TASKS_STATE_ENABLED,
        .repeats = 0U,
        .function = status_api_task_can,
        .interval = can_primary_cycle_time_pipofsm,
        .start = 5U,
    },
    {
        .task_id = TASK_FEEDBACK_CAN,
        .state = TASKS_STATE_ENABLED,
        .repeats = 0U,
        .function = feedbacks_api_task_can,
        .interval = can_primary_cycle_time_piposhutdown,
        .start = 5U,
    },
    {
        .task_id = TASK_ACQUISITION_UPDATE_DATA,
        .state = TASKS_STATE_ENABLED,
        .repeats = 0U,
        .function = acquisition_api_task_update_data,
        .interval = 100U,
        .start = 0U,
    },
    {
        .task_id = TASK_ACQUISITION_PRINT_DATA,
        .state = TASKS_STATE_ENABLED,
        .repeats = 0U,
        .function = acquisition_api_task_print_data,
        .interval = 1000U,
        .start = 0U,
    },
};

EAGLETRT_STATIC uint32_t prv_get_tick(void) {
    return timebase_get_tick(&handler.timebase);
}

enum SchedulerReturnCode scheduler_api_init(uint32_t ms_resolution) {
    memset(&handler, 0, sizeof(handler));

    enum TimebaseReturnCode timebase_rc = timebase_api_init(&handler.timebase, ms_resolution);
    if (timebase_rc != TIMEBASE_RC_OK) {
        return SCHEDULER_RC_ERROR;
    }

    timebase_rc = timebase_set_enable(&handler.timebase, true);
    if (timebase_rc != TIMEBASE_RC_OK) {
        return SCHEDULER_RC_ERROR;
    }

    enum TasksReturnCode tasks_rc = tasks_api_init(&handler.tasks, task_list, TASK_COUNT, prv_get_tick);
    if (tasks_rc != TASKS_RC_OK) {
        return SCHEDULER_RC_ERROR;
    }

    enum WatchdogReturnCode watchdog_rc = watchdogs_api_init_pool(&handler.watchdogs_handler, prv_get_tick);
    if (watchdog_rc != WATCHDOG_RC_OK) {
        return SCHEDULER_RC_ERROR;
    }

    return SCHEDULER_RC_OK;
}

enum TasksReturnCode scheduler_api_task_routine(void) {
    return tasks_api_routine(&handler.tasks);
}

enum TimebaseReturnCode scheduler_api_increase_tick(void) {
    return timebase_inc_tick(&handler.timebase);
}

uint32_t scheduler_api_get_tick(void) {
    return timebase_get_tick(&handler.timebase);
}

enum WatchdogReturnCode scheduler_api_watchdog_start(struct Watchdog *watchdog) {
    return watchdogs_api_watchdog_start(&handler.watchdogs_handler, watchdog);
}

enum WatchdogReturnCode scheduler_api_watchdog_stop(struct Watchdog *watchdog) {
    return watchdogs_api_watchdog_stop(&handler.watchdogs_handler, watchdog);
}

enum WatchdogReturnCode scheduler_api_watchdog_init(struct Watchdog *watchdog, uint32_t timeout, watchdog_timeout_callback callback) {
    return watchdogs_api_init_watchdog(watchdog, timeout, callback);
}
enum WatchdogReturnCode scheduler_api_watchdog_restart(struct Watchdog *watchdog) {
    return watchdogs_api_watchdog_restart(&handler.watchdogs_handler, watchdog);
}
enum WatchdogReturnCode scheduler_api_watchdog_reset(struct Watchdog *watchdog) {
    return watchdogs_api_watchdog_reset(&handler.watchdogs_handler, watchdog);
}
enum WatchdogReturnCode scheduler_api_watchdog_pet(struct Watchdog *watchdog) {
    return watchdogs_api_watchdog_pet(&handler.watchdogs_handler, watchdog);
}
enum WatchdogReturnCode scheduler_api_watchdog_routine(void) {
    return watchdogs_api_routine(&handler.watchdogs_handler);
}

enum TasksReturnCode scheduler_api_task_start(enum TaskList task_id) {
    return tasks_api_enable_task(&handler.tasks, task_id);
}
enum TasksReturnCode scheduler_api_task_stop(enum TaskList task_id) {
    return tasks_api_disable_task(&handler.tasks, task_id);
}
