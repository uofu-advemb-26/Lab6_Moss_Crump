/**
 * Copyright (c) 2022 Raspberry Pi (Trading) Ltd.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include <stdio.h>

#include "FreeRTOS.h"
#include "task.h"

#include "pico/stdlib.h"
#include "pico/multicore.h"
#include "pico/cyw43_arch.h"
#include <semphr.h>

int count = 0;
bool on = false;
SemaphoreHandle_t semaphore;

#define MAIN_TASK_PRIORITY      ( tskIDLE_PRIORITY + 10UL ) 
#define BLINK_TASK_PRIORITY     ( tskIDLE_PRIORITY + 1UL )
#define MAIN_TASK_STACK_SIZE configMINIMAL_STACK_SIZE
#define BLINK_TASK_STACK_SIZE configMINIMAL_STACK_SIZE

void high_priority_task(__unused void *params) {
    printf("High priority task started \n");
    if(xSemaphoreTake(semaphore, 1000) == pdTRUE) {
        printf("High priority task started \n");
        xSemaphoreGive(semaphore);
    } else {
        printf("High priority task failed to take semaphore \n");
    }
    while(1) {
        printf("high priority task loop\n");
        vTaskDelay(100);
    }
}

void medium_priority_task(__unused void *params) {
    printf("Medium priority task attempting to starve the system \n");
    while(1){
        printf("medium priority task loop\n");
    }
}

void low_priority_task(__unused void *params) {
    printf("Low priority task started \n");
    if(xSemaphoreTake(semaphore, 1000) == pdTRUE) {
        printf("Low priority task started \n");
        xSemaphoreGive(semaphore);
    } else {
        printf("Low priority task failed to take semaphore \n");
    }
    while(1) {
        vTaskDelay(100);
        printf("low priority task loop\n");
    }
}

void blink_task(__unused void *params) {
    hard_assert(cyw43_arch_init() == PICO_OK);
    if(xSemaphoreTake(semaphore, 1000) == pdTRUE) {
        printf("Blink task started \n");
        xSemaphoreGive(semaphore);
    }
}

void main_task(__unused void *params) {
    if(xSemaphoreTake(semaphore, 1000) == pdTRUE) {
        printf("Main task started \n");
        xSemaphoreGive(semaphore);
    }
}

void busy_busy(__unused void *params){
    for(int i = 0; ; i++)
        if (i % 1000000 == 0) printf("Busy busy! %d\n", i);
}

void busy_yield(__unused void *params){
    for(int i = 0; ; i++){
        if (i % 1000000 == 0) printf("Busy yield. %d\n", i);
        taskYIELD();
    }
}

void start_busy(bool fir_bb, bool fir_high_pri, bool sec_bb, bool sec_high_pri){
    xTaskCreate((fir_bb ? busy_busy : busy_yield), "first_task",
                BLINK_TASK_STACK_SIZE, NULL, tskIDLE_PRIORITY + (fir_high_pri ? 2UL : 1UL), NULL);
    xTaskCreate((sec_bb ? busy_busy : busy_yield), "first_task",
                BLINK_TASK_STACK_SIZE, NULL, tskIDLE_PRIORITY + (sec_high_pri ? 2UL : 1UL), NULL);
}

void supervisor_task(__unused void *params){
    printf("Started supervisor task\n");
/*
    // For Activities 0 and 1
    xTaskCreate(low_priority_task, "LowPriorityTask",
                BLINK_TASK_STACK_SIZE, NULL, tskIDLE_PRIORITY + 1UL, NULL);
    vTaskDelay(5000);
    xTaskCreate(medium_priority_task, "MediumPriorityTask",
                BLINK_TASK_STACK_SIZE, NULL, tskIDLE_PRIORITY + 2UL, NULL);
    xTaskCreate(high_priority_task, "HighPriorityTask",
  
              BLINK_TASK_STACK_SIZE, NULL, tskIDLE_PRIORITY + 3UL, NULL);
*/
    // For Activity 2:
    unsigned char subactivity = 22;
    switch(subactivity){ 
        case 11:  start_busy(true,  false, true,  false); break; // 1.1
        case 12:  start_busy(false, false, false, false); break; // 1.2
        case 13:  start_busy(true,  false, false, false); break; // 1.3
        case 211: start_busy(true,  true,  true,  false); break; // 2.1.1
        case 212: start_busy(true,  false, true,  true);  break; // 2.1.2
        case 22:  start_busy(false, true,  false, false); break; // 2.2
        default: break;
    }
    
//    unsigned short counter = 0; // For debugging
    while(1){
        //counter++;
        //if (counter == 65500){ printf("Running\n"); counter = 0;}
        taskYIELD();
    }
}

int main( void )
{
    stdio_init_all();
    const char *rtos_name;
    rtos_name = "FreeRTOS";
    //semaphore = xSemaphoreCreateBinary(); // Activity 0
    semaphore = xSemaphoreCreateMutex(); // Activity 1
    TaskHandle_t supervisor;
    xTaskCreate(supervisor_task, "SupervisorThread",
                MAIN_TASK_STACK_SIZE, NULL, MAIN_TASK_PRIORITY, &supervisor);
    vTaskStartScheduler();
    return 0;
}
