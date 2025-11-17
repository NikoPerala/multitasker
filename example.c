#include <stdio.h>
#include <sys/time.h>

#define EPHO_MULTITASKER_IMPLEMENTATION
#include "multitasker.h"

#define FUNCTION_1_INTERVAL 1000
#define FUNCTION_2_INTERVAL 3000

void error(char *msg)
{
    printf("%s\n", msg);
    exit(1);
}

uint32_t millis(){
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return (uint32_t)(tv.tv_sec * 1000 + (uint32_t)(tv.tv_usec / 1000));
}

typedef struct params {
    uint8_t func_1_value;
    uint8_t func_2_value;
} Params;

void function_1(void *params)
{
    Params *p = (Params*) params;
    printf("function 1 value: %d\n", p->func_1_value++);
}

void function_2(void *params)
{
    Params *p = (Params*) params;
    printf("        function 2 value: %d\n", p->func_2_value++);
}

int main(void)
{
    uint32_t current_time = millis();

    E_multitasker multitasker;
    if (initialize_multitasker(&multitasker) != MULTITASKER_SUCCESS) {
        error("Scheduler allocation failed");
    }

    Params params = { 0, 0 };

    if (add_task(&multitasker, get_task(0, FUNCTION_1_INTERVAL, &function_1, &params), NULL) != MULTITASKER_SUCCESS) error("Task allocation failed"); 
    if (add_task(&multitasker, get_task(0, FUNCTION_2_INTERVAL, &function_2, &params), NULL) != MULTITASKER_SUCCESS) error("Task allocation failed"); 

    for (;;){
        current_time = millis();
        run_multitasker(&multitasker, current_time);    
    }

    free_tasks(&multitasker);

    return 0;
}
