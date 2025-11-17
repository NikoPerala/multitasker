#ifndef EPHO_MULTITASKER_H
#define EPHO_MULTITASKER_H

#include <stdlib.h>
#include <stdint.h>
#include <stdio.h>

enum MULTITASKER_STATUSES {
    MULTITASKER_SUCCESS,
    MULTITASKER_ALLOCATION_FAILED,
};

typedef struct e_task {
    uint32_t previous_task;
    uint16_t interval;
    void (*function)(void *params);
    void *params;
    uint8_t run;
} E_task;

typedef struct e_multitasker {
    E_task *tasks;
    uint8_t count;
    uint32_t time;
} E_multitasker;

E_task get_task(uint32_t previous_task, uint32_t interval, void (*function), void *params);
uint8_t add_task(E_multitasker *multitasker, E_task task, uint8_t *index);
uint8_t allocate_tasks(E_multitasker *multitasker);
uint8_t initialize_multitasker(E_multitasker *multitasker);
uint8_t allocate_tasks(E_multitasker *multitasker);

void run_multitasker(E_multitasker *multitasker, uint32_t time);
void run_task(E_task *task);

#endif // EPHO_MULTITASKER_H

#ifdef EPHO_MULTITASKER_IMPLEMENTATION

E_task 
get_task(uint32_t previous_task, uint32_t interval, void (*function), void *params)
{
    E_task task;
    task.previous_task = previous_task;
    task.interval = interval;
    task.function = function;
    task.params = params;
    task.run = 1;
    return task;
}

uint8_t 
add_task(E_multitasker *multitasker, E_task task, uint8_t *index)
{
    ++multitasker->count;
    
    if (allocate_tasks(multitasker) != MULTITASKER_SUCCESS) return MULTITASKER_ALLOCATION_FAILED;
    
    if (index != NULL) *index = multitasker->count - 1;
    multitasker->tasks[multitasker->count - 1] = task;

    return MULTITASKER_SUCCESS;
}

uint8_t 
allocate_tasks(E_multitasker *multitasker)
{
    multitasker->tasks = (E_task*) realloc(multitasker->tasks, sizeof(E_task) * multitasker->count); 

    if (multitasker->tasks == NULL) return MULTITASKER_ALLOCATION_FAILED;
   
    return MULTITASKER_SUCCESS;
}
void
free_tasks(E_multitasker *multitasker)
{
    free(multitasker->tasks);
}

uint8_t 
initialize_multitasker(E_multitasker *multitasker){
    multitasker->count = 0;
    multitasker->tasks = malloc(0);
    if (multitasker->tasks == NULL) return MULTITASKER_ALLOCATION_FAILED;
    multitasker->time = 0; 
    return MULTITASKER_SUCCESS;
}

void 
run_multitasker(E_multitasker *multitasker, uint32_t time)
{
    uint8_t i;
    E_task *ptr;

    multitasker->time = time;
    
    for (i = 0; i < multitasker->count; ++i){
        ptr = &multitasker->tasks[i];
        if (time - ptr->previous_task >= ptr->interval && ptr->run) {
            run_task(&multitasker->tasks[i]);
            ptr->previous_task = time;
        }
    }
}

void 
run_task(E_task *task) 
{
    task->function(task->params);
}

#endif // EPHO_MULTITASKER_IMPLEMENTATION

