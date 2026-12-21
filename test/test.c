#include <stdio.h>
#include <pico/stdlib.h>
#include <stdint.h>
#include <unity.h>
#include "unity_config.h"

#include "FreeRTOS.h"
#include "task.h"

#define MAIN_TASK_PRIORITY      ( tskIDLE_PRIORITY + 2UL ) 
#define BLINK_TASK_PRIORITY     ( tskIDLE_PRIORITY + 1UL )
#define MAIN_TASK_STACK_SIZE configMINIMAL_STACK_SIZE
#define BLINK_TASK_STACK_SIZE configMINIMAL_STACK_SIZE


void setUp(void) {}

void tearDown(void) {}

void busy_busy(__unused void *params){
    for(int i = 0; ; i++);
}

void busy_yield(__unused void *params){
    for(int i = 0; ; i++){
        taskYIELD();
    }   
}

void test_variable_assignment()
{
    int x = 1;
    TEST_ASSERT_TRUE_MESSAGE(x == 1,"Variable assignment failed.");
}

void test_multiplication(void)
{
    int x = 30;
    int y = 6;
    int z = x / y;
    TEST_ASSERT_TRUE_MESSAGE(z == 5, "Multiplication of two integers returned incorrect value.");
}

void test_busy_busy_same(void)
{
    xTaskCreate(busy_busy,"busy_busy",
                BLINK_TASK_STACK_SIZE, NULL, tskIDLE_PRIORITY + 2UL, NULL); 
    xTaskCreate(busy_busy,"busy_busy",
                BLINK_TASK_STACK_SIZE, NULL, tskIDLE_PRIORITY + 2UL, NULL); 
}
void test_busy_yield_same(void)
{
    xTaskCreate(busy_yield,"busy_yield",
                BLINK_TASK_STACK_SIZE, NULL, tskIDLE_PRIORITY + 2UL, NULL); 
    xTaskCreate(busy_yield,"busy_yield",
                BLINK_TASK_STACK_SIZE, NULL, tskIDLE_PRIORITY + 2UL, NULL); 
}
void test_busy_busy_yield_same(void)
{
    xTaskCreate(busy_busy,"busy_busy",
                BLINK_TASK_STACK_SIZE, NULL, tskIDLE_PRIORITY + 2UL, NULL); 
    xTaskCreate(busy_yield,"busy_yield",
                BLINK_TASK_STACK_SIZE, NULL, tskIDLE_PRIORITY + 2UL, NULL); 
}

void test_busy_busy_high_first(void)
{
    xTaskCreate(busy_busy,"busy_busy",
                BLINK_TASK_STACK_SIZE, NULL, tskIDLE_PRIORITY + 3UL, NULL); 
    xTaskCreate(busy_busy,"busy_busy",
                BLINK_TASK_STACK_SIZE, NULL, tskIDLE_PRIORITY + 2UL, NULL); 
}
void test_busy_busy_low_first(void)
{
    xTaskCreate(busy_busy,"busy_busy",
                BLINK_TASK_STACK_SIZE, NULL, tskIDLE_PRIORITY + 1UL, NULL); 
    xTaskCreate(busy_busy,"busy_busy",
                BLINK_TASK_STACK_SIZE, NULL, tskIDLE_PRIORITY + 2UL, NULL); 
}
void test_busy_yield_dif(void)
{
    xTaskCreate(busy_yield,"busy_yield",
                BLINK_TASK_STACK_SIZE, NULL, tskIDLE_PRIORITY + 1UL, NULL); 
    xTaskCreate(busy_yield,"busy_yield",
                BLINK_TASK_STACK_SIZE, NULL, tskIDLE_PRIORITY + 2UL, NULL); 
}



int main (void)
{
    stdio_init_all();
    while (1) {
        sleep_ms(5000); // Give time for TTY to attach.
        printf("Start tests\n");
        UNITY_BEGIN();
        RUN_TEST(test_variable_assignment);
        RUN_TEST(test_multiplication);
        sleep_ms(5000);
        UNITY_END();
    }
}
