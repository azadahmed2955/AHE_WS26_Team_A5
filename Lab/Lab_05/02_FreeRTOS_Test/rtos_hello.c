/* Based on supplied Part B. Changes: GPIO directions and allocation checks. */
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include "xil_io.h"
#include "xil_printf.h"
#include "xil_cache.h"
#define GPIO0_BASE 0x40000000u
#define GPIO_LED 0x08u
static QueueHandle_t g_q;
static void producer_task(void *arg){u32 n=0; (void)arg; for(;;){xQueueSend(g_q,&n,portMAX_DELAY);n++;vTaskDelay(pdMS_TO_TICKS(500));}}
static void consumer_task(void *arg){u32 v; (void)arg; for(;;)if(xQueueReceive(g_q,&v,portMAX_DELAY)==pdPASS)xil_printf("received %d at tick %d\r\n",(int)v,(int)xTaskGetTickCount());}
static void blink_task(void *arg){u32 on=0; (void)arg; for(;;){on^=1;Xil_Out32(GPIO0_BASE+GPIO_LED,on);vTaskDelay(pdMS_TO_TICKS(250));}}
#ifndef LAB_BSP_PROVIDES_HOOKS
void vApplicationMallocFailedHook(void){xil_printf("malloc failed\r\n");for(;;){}}
void vApplicationStackOverflowHook(TaskHandle_t t,char *name){(void)t;xil_printf("stack overflow in %s\r\n",name);for(;;){}}
#endif
int main(void){Xil_ICacheEnable();Xil_DCacheEnable();Xil_Out32(GPIO0_BASE+0x0c,0);xil_printf("\r\nFreeRTOS hello\r\n");g_q=xQueueCreate(4,sizeof(u32));if(!g_q || xTaskCreate(producer_task,"prod",256,NULL,2,NULL)!=pdPASS || xTaskCreate(consumer_task,"cons",512,NULL,2,NULL)!=pdPASS || xTaskCreate(blink_task,"blink",256,NULL,1,NULL)!=pdPASS){xil_printf("allocation failed\r\n");for(;;){}}vTaskStartScheduler();for(;;){}}
