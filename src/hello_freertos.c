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

#define MAIN_TASK_PRIORITY      ( tskIDLE_PRIORITY + 2UL ) 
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
        vTaskDelay(100);
    }
}

void medium_priority_task(__unused void *params) {
    printf("Medium priority task attempting to starve the system \n");
    while(1){}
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

void busy_busy(void){
    for(int i = 0; ; i++);
}

void busy_yield(void){
    for(int i = 0; ; i++){
        taskYIELD();
    }
}

void supervisor_task(__unused void *params){
    xTaskCreate(low_priority_task, "LowPriorityTask",
                BLINK_TASK_STACK_SIZE, NULL, tskIDLE_PRIORITY + 1UL, NULL);
    vTaskDelay(1000);
    xTaskCreate(medium_priority_task, "MediumPriorityTask",
                BLINK_TASK_STACK_SIZE, NULL, tskIDLE_PRIORITY + 2UL, NULL);
    xTaskCreate(high_priority_task, "HighPriorityTask",
                BLINK_TASK_STACK_SIZE, NULL, tskIDLE_PRIORITY + 3UL, NULL);
    while(1){
        taskYIELD();
    }
}

int main( void )
{
    stdio_init_all();
    const char *rtos_name;
    rtos_name = "FreeRTOS";
    semaphore = xSemaphoreCreateBinary();
    xSemaphoreGive(semaphore);
    TaskHandle_t supervisor;
    xTaskCreate(supervisor_task, "SupervisorThread",
                MAIN_TASK_STACK_SIZE, NULL, MAIN_TASK_PRIORITY, &supervisor);
    vTaskStartScheduler();
    return 0;
}
