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

void blink_task(__unused void *params) {
    hard_assert(cyw43_arch_init() == PICO_OK);
    if(xSemaphoreTake(semaphore, 1000) == pdTRUE) {
        printf("Blink task started");
        xSemaphoreGive(semaphore);
    }
}

void main_task(__unused void *params) {
    if(xSemaphoreTake(semaphore, 1000) == pdTRUE) {
        printf("Main task started");
        xSemaphoreGive(semaphore);
    }
}

int main( void )
{
    stdio_init_all();
    const char *rtos_name;
    rtos_name = "FreeRTOS";
    TaskHandle_t task, blink1, blink2, blink3;
    semaphore = xSemaphoreCreateBinary();
    xTaskCreate(blink_task, "BlinkThread",
                BLINK_TASK_STACK_SIZE, NULL, BLINK_TASK_PRIORITY, &blink1);
    xTaskCreate(blink_task, "BlinkThread",
                BLINK_TASK_STACK_SIZE, NULL, BLINK_TASK_PRIORITY, &blink2);
    xTaskCreate(blink_task, "BlinkThread",
                BLINK_TASK_STACK_SIZE, NULL, BLINK_TASK_PRIORITY, &blink3);
    sleep_ms(100);
    xTaskCreate(main_task, "MainThread",
                MAIN_TASK_STACK_SIZE, NULL, MAIN_TASK_PRIORITY, &task);
    
    vTaskStartScheduler();
    return 0;
}
