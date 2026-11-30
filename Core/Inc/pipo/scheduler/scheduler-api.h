/*!
 * \file scheduler-api.h
 * \author Mario Mazzara
 * \date 2026-11-23
 * \brief APIs for the scheduler to manage tasks and watchdogs
 */

#ifndef SCHEDULER_API_H
#define SCHEDULER_API_H

#include "scheduler.h"

/*!
 * \brief Initializes the task scheduler.
 *
 * \details Initializes the timebase, configured tasks, and watchdog pool.
 * \param ms_resolution Duration of one timebase tick, in milliseconds.
 *
 * \retval SCHEDULER_RC_OK Initialization succeeded.
 * \retval SCHEDULER_RC_ERROR Initialization failed.
 */
enum SchedulerReturnCode scheduler_api_init(uint32_t ms_resolution);

/*!
 * \brief Runs scheduled tasks that are due.
 *
 * \details Call regularly from the main loop.
 *
 * \retval TASKS_RC_OK The routine completed successfully.
 * \retval TASKS_RC_ERROR The task scheduler encountered an error. 
 * \retval TASKS_RC_TEMPORAL_DISCONTINUITY The user tried to travel to the past
 * \retval TASKS_RC_NULL_POINTER A null pointer was passed as argument to the task api
 */
enum TasksReturnCode scheduler_api_task_routine(void);

/*!
 * \brief Advances the scheduler tick.
 *
 * \details Call from the periodic timer interrupt.
 *
 * \retval TIMEBASE_RC_OK The tick was advanced.
 * \retval TIMEBASE_RC_DISABLED The timebase is disabled.
 * \retval TIMEBASE_RC_NULL_POINTER The timebase handler is null.
 */
enum TimebaseReturnCode scheduler_api_increase_tick(void);

/*!
 * \brief Returns the current scheduler tick.
 *
 * \details The tick count is maintained by the scheduler timebase.
 *
 * \return Current tick count. Each tick represents \p ms_resolution milliseconds
 * as provided to scheduler_api_init.
 */
uint32_t scheduler_api_get_tick(void);

/*!
 * \brief Starts the scheduler watchdog.
 * \details Starts the watchdog configured by scheduler_api_init.
 * \retval WATCHDOG_RC_OK The watchdog started.
 * \retval WATCHDOG_RC_BUSY The watchdog is already running.
 * \retval WATCHDOG_RC_TIMED_OUT The watchdog has already timed out.
 * \retval WATCHDOG_RC_TEMPORAL_DISCONTINUITY The tick count moved backwards.
 * \retval WATCHDOG_RC_NULL_POINTER The watchdog tick getter is unavailable.
 * \retval WATCHDOG_RC_UNINITIALIZED The scheduler watchdog is not initialized.
 * \retval WATCHDOG_RC_ERROR The watchdog could not be scheduled.
 */
enum WatchdogReturnCode scheduler_api_watchdog_start(struct Watchdog *watchdog);

/*!
 * \brief Stops the scheduler watchdog.
 * \retval WATCHDOG_RC_OK The watchdog stopped.
 * \retval WATCHDOG_RC_NOT_RUNNING The watchdog is not running.
 * \retval WATCHDOG_RC_TIMED_OUT The watchdog has already timed out.
 * \retval WATCHDOG_RC_NULL_POINTER A required watchdog pointer is null.
 * \retval WATCHDOG_RC_UNINITIALIZED The scheduler watchdog is not initialized.
 * \retval WATCHDOG_RC_ERROR The watchdog could not be removed from the schedule.
 */
enum WatchdogReturnCode scheduler_api_watchdog_stop(struct Watchdog *watchdog);

/*!
 * \brief Pets the scheduler watchdog.
 * \retval WATCHDOG_RC_OK The watchdog deadline was extended.
 * \retval WATCHDOG_RC_NOT_RUNNING The watchdog is not running.
 * \retval WATCHDOG_RC_TIMED_OUT The watchdog has already timed out.
 * \retval WATCHDOG_RC_TEMPORAL_DISCONTINUITY The tick count moved backwards.
 * \retval WATCHDOG_RC_NULL_POINTER The watchdog tick getter is unavailable.
 * \retval WATCHDOG_RC_UNINITIALIZED The scheduler watchdog is not initialized.
 * \retval WATCHDOG_RC_ERROR The watchdog could not be rescheduled.
 */
enum WatchdogReturnCode scheduler_api_watchdog_pet(struct Watchdog *watchdog);

/*!
 * \brief Initializes a watchdog.
 * \param[in] watchdog Watchdog instance to initialize.
 * \param[in] timeout Timeout in scheduler ticks.
 * \param[in] callback Function called when the watchdog times out.
 * \retval WATCHDOG_RC_OK The watchdog was initialized.
 * \retval WATCHDOG_RC_NULL_POINTER The watchdog or callback is null.
 * \retval WATCHDOG_RC_ERROR The timeout is zero or the watchdog is already initialized.
 */
enum WatchdogReturnCode scheduler_api_watchdog_init(struct Watchdog *watchdog, uint32_t timeout, watchdog_timeout_callback callback);

/*!
 * \brief Restarts a watchdog regardless of its current state.
 * \param[in] watchdog Watchdog instance to restart.
 * \retval WATCHDOG_RC_OK The watchdog was restarted.
 * \retval WATCHDOG_RC_NULL_POINTER The watchdog or scheduler tick getter is null.
 * \retval WATCHDOG_RC_UNINITIALIZED The watchdog has not been initialized.
 * \retval WATCHDOG_RC_TEMPORAL_DISCONTINUITY The scheduler tick moved backwards.
 * \retval WATCHDOG_RC_ERROR The watchdog could not be scheduled.
 */
enum WatchdogReturnCode scheduler_api_watchdog_restart(struct Watchdog *watchdog);

/*!
 * \brief Checks for expired watchdogs and runs their callbacks.
 * \details Call periodically while watchdog timeouts should be monitored.
 * \retval WATCHDOG_RC_OK The routine completed successfully.
 * \retval WATCHDOG_RC_NULL_POINTER The scheduler tick getter is unavailable.
 * \retval WATCHDOG_RC_TEMPORAL_DISCONTINUITY The scheduler tick moved backwards.
 * \retval WATCHDOG_RC_ERROR The routine could not process scheduled watchdogs.
 */
enum WatchdogReturnCode scheduler_api_watchdog_routine(void);

/*!
 * \brief Enables a scheduled task.
 * \details A disabled task starts according to its configured start delay.
 * \param task_id ID of the task to enable.
 * \retval TASKS_RC_OK The task was enabled.
 * \retval TASKS_RC_INVALID_ID The task ID is not valid.
 * \retval TASKS_RC_NULL_POINTER The task handler is not initialized.
 * \retval TASKS_RC_TEMPORAL_DISCONTINUITY The tick count moved backwards.
 * \retval TASKS_RC_ERROR The task could not be scheduled.
 */
enum TasksReturnCode scheduler_api_task_start(enum TaskList task_id);

/*!
 * \brief Disables a scheduled task.
 * \details The task starts from its configured delay when enabled again.
 * \param task_id ID of the task to disable.
 * \retval TASKS_RC_OK The task was disabled.
 * \retval TASKS_RC_INVALID_ID The task ID is not valid.
 * \retval TASKS_RC_NULL_POINTER The task handler is not initialized.
 * \retval TASKS_RC_TEMPORAL_DISCONTINUITY The tick count moved backwards.
 * \retval TASKS_RC_ERROR The task could not be removed from the schedule.
 */
enum TasksReturnCode scheduler_api_task_stop(enum TaskList task_id);
#endif
