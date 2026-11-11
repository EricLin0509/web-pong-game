#ifndef SCHEDULER_H
#define SCHEDULER_H

#include <SDL3/SDL.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct Scheduler Scheduler;

typedef struct Task {
    Uint64 trigger_time;

    /* The task callback */
    void (*callback)(void *user_data);

    /* The task cancel function */
    bool (*cancel_checker)(const struct Task *task);
    void (*cancel_callback)(void *user_data);

    /* The object destroyer function */
    void (*destroyer)(void *user_data);

    void *user_data;
} Task;

typedef void (*TaskCallback)(void *user_data);
typedef bool (*TaskCancelChecker)(const struct Task *task);
typedef void (*TaskCancelCallback)(void *user_data);
typedef void (*TaskDestroyer)(void *user_data);

Scheduler *scheduler_create(void);

void scheduler_destroy(Scheduler **scheduler);

/* Add a task to the scheduler */
/*
  * @param scheduler
  * the scheduler to add the task to
  * @param relative_time
  * the relative time in milliseconds
  * @param callback
  * the callback function to be called when the task is triggered
  * @param cancel_checker
  * the cancel checker function to check if the task should be cancelled
  * @param cancel_callback
  * the cancel callback function to be called when the task is cancelled
  * @param cancel destroyer
  * the destroyer function to be called when the task is processed/cleared
  * @param user_data
  * the user data to be passed to the callback function
  * @warning If the cancel_checker returns true, the destroyer function will NOT be called
*/
void scheduler_add_task(Scheduler *scheduler, Uint64 relative_time,
                      TaskCallback callback, TaskCancelChecker cancel_checker,
                      TaskCancelCallback cancel_callback, TaskDestroyer destroyer,
                      void *user_data);

/* Clear all tasks from a scheduler */ 
void scheduler_clear_tasks(Scheduler *scheduler);

/* Process all tasks that are time out in the scheduler */
void scheduler_process_tasks(Scheduler *scheduler);

#ifdef __cplusplus
}
#endif

#endif // SCHEDULER_H