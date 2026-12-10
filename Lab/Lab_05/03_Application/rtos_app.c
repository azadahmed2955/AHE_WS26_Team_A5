/* Based on supplied Part C. Changes marked CHANGE. */
#include <string.h>
#include <stdlib.h>
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include "semphr.h"
#include "timers.h"
#include "xil_io.h"
#include "xil_printf.h"
#include "xil_cache.h"
#define UART_BASE 0x40600000u
#define GPIO0_BASE 0x40000000u
#define GPIO_SW 0x00u
#define GPIO_LED 0x08u
#define GPIO1_BASE 0x40010000u
#define SEG_REG 0x00u
#define AN_REG 0x08u
/* CHANGE: runtime tick check in main, because some ports cast configTICK_RATE_HZ. */
#define LOG_ENTRIES 65536u
typedef struct {u32 tick;u32 sw;} event_t;
static event_t *g_log;
static volatile u32 g_log_head,g_log_count,g_seg_value,g_mirror=1,g_monitor;
static QueueHandle_t g_q;
static SemaphoreHandle_t g_print_mx;
static u32 g_led;
static TaskHandle_t h_input,h_display,h_logger,h_shell,h_monitor;
static const u8 seg_tab[16]={0xC0,0xF9,0xA4,0xB0,0x99,0x92,0x82,0xF8,0x80,0x90,0x88,0x83,0xC6,0xA1,0x86,0x8E};
#define PRINT(...) do{xSemaphoreTake(g_print_mx,portMAX_DELAY);xil_printf(__VA_ARGS__);xSemaphoreGive(g_print_mx);}while(0)
static void led_update(u32 mask,u32 val){taskENTER_CRITICAL();g_led=(g_led&~mask)|(val&mask);Xil_Out32(GPIO0_BASE+GPIO_LED,g_led);taskEXIT_CRITICAL();}
static int uart_getc(void){return (Xil_In32(UART_BASE+8)&1)?(int)(Xil_In32(UART_BASE)&255):-1;}
static void input_task(void *arg){u32 last=Xil_In32(GPIO0_BASE+GPIO_SW)&0xffff;TickType_t t=xTaskGetTickCount();(void)arg;for(;;){u32 sw=Xil_In32(GPIO0_BASE+GPIO_SW)&0xffff;if(sw!=last){event_t e={(u32)xTaskGetTickCount(),sw};xQueueSend(g_q,&e,0);last=sw;} /* CHANGE: mirror immediately, including initial state */ taskENTER_CRITICAL();if(g_mirror)led_update(0x7fff,sw);taskEXIT_CRITICAL();vTaskDelayUntil(&t,pdMS_TO_TICKS(20));}}
static void display_task(void *arg){(void)arg;Xil_Out32(GPIO1_BASE+4,0);Xil_Out32(GPIO1_BASE+12,0);for(;;){u32 v=g_seg_value;for(int d=0;d<4;d++){Xil_Out32(GPIO1_BASE+AN_REG,255);Xil_Out32(GPIO1_BASE+SEG_REG,seg_tab[(v>>(4*d))&15]);Xil_Out32(GPIO1_BASE+AN_REG,~(1u<<d)&255);vTaskDelay(pdMS_TO_TICKS(2));}}}
static void logger_task(void *arg){event_t e;(void)arg;for(;;)if(xQueueReceive(g_q,&e,portMAX_DELAY)==pdPASS){/* CHANGE: protect ring metadata */taskENTER_CRITICAL();g_log[g_log_head]=e;g_log_head=(g_log_head+1)%LOG_ENTRIES;if(g_log_count<LOG_ENTRIES)g_log_count++;taskEXIT_CRITICAL();}}
static void print_stats(void){PRINT("uptime %d ticks, heap free %d bytes (minimum %d), log %d entries\r\n",(int)xTaskGetTickCount(),(int)xPortGetFreeHeapSize(),(int)xPortGetMinimumEverFreeHeapSize(),(int)g_log_count);
#if (INCLUDE_uxTaskGetStackHighWaterMark == 1)
PRINT("stack free (words): input %d, display %d, logger %d, shell %d, monitor %d\r\n",(int)uxTaskGetStackHighWaterMark(h_input),(int)uxTaskGetStackHighWaterMark(h_display),(int)uxTaskGetStackHighWaterMark(h_logger),(int)uxTaskGetStackHighWaterMark(h_shell),(int)uxTaskGetStackHighWaterMark(h_monitor));
#else
PRINT("stack free: n/a (enable INCLUDE_uxTaskGetStackHighWaterMark)\r\n");
#endif
}
static void monitor_task(void *arg){(void)arg;for(;;){vTaskDelay(pdMS_TO_TICKS(5000));if(g_monitor)print_stats();}}
static void run_cmd(char *line){char *cmd=strtok(line," "),*arg=strtok(NULL," ");if(!cmd)return;
if(!strcmp(cmd,"help")){PRINT("help | led <hex> | sw | seg <hex> | mirror on/off | log [clear] | stats | monitor on/off\r\n");}
else if(!strcmp(cmd,"led")&&arg){taskENTER_CRITICAL();g_mirror=0;led_update(0x7fff,strtoul(arg,0,16));taskEXIT_CRITICAL();}
else if(!strcmp(cmd,"sw")){PRINT("switches: %04x\r\n",(unsigned)(Xil_In32(GPIO0_BASE+GPIO_SW)&0xffff));}
else if(!strcmp(cmd,"seg")&&arg){g_seg_value=strtoul(arg,0,16)&0xffff;}
else if(!strcmp(cmd,"mirror")&&arg){g_mirror=!strcmp(arg,"on");}
else if(!strcmp(cmd,"monitor")&&arg){g_monitor=!strcmp(arg,"on");}
else if(!strcmp(cmd,"stats")){print_stats();}
else if(!strcmp(cmd,"log")){if(arg&&!strcmp(arg,"clear")){taskENTER_CRITICAL();g_log_head=0;g_log_count=0;taskEXIT_CRITICAL();}else{/* CHANGE: snapshot under lock, print outside lock */event_t recent[10];u32 count,n;taskENTER_CRITICAL();count=g_log_count;n=count<10?count:10;for(u32 i=0;i<n;i++)recent[i]=g_log[(g_log_head+LOG_ENTRIES-1-i)%LOG_ENTRIES];taskEXIT_CRITICAL();for(u32 i=0;i<n;i++)PRINT("tick %d: switches %04x\r\n",(int)recent[i].tick,(unsigned)recent[i].sw);PRINT("%d entries in total\r\n",(int)count);}}
else{PRINT("unknown command, try help\r\n");}}
static void shell_task(void *arg){char line[64];unsigned n=0;int prev=0;(void)arg;PRINT("\r\n> ");for(;;){int c=uart_getc();if(c<0){vTaskDelay(pdMS_TO_TICKS(10));continue;}if(c=='\n'&&prev=='\r'){prev=c;continue;}prev=c;if(c=='\r'||c=='\n'){line[n]=0;PRINT("\r\n");if(n)run_cmd(line);n=0;PRINT("> ");}else if((c==8||c==127)&&n){n--;PRINT("\b \b");}else if(c>=32&&c<127&&n<sizeof(line)-1){line[n++]=(char)c;PRINT("%c",c);}}}
static void heartbeat_cb(TimerHandle_t t){static u32 s;(void)t;s^=1;led_update(0x8000,s?0x8000:0);}
#ifndef LAB_BSP_PROVIDES_HOOKS
void vApplicationMallocFailedHook(void){xil_printf("malloc failed\r\n");for(;;){}}
void vApplicationStackOverflowHook(TaskHandle_t t,char *name){(void)t;xil_printf("stack overflow in %s\r\n",name);for(;;){}}
#endif
static void fail(void){xil_printf("allocation or configuration failed\r\n");for(;;){}}
int main(void){Xil_ICacheEnable();Xil_DCacheEnable();xil_printf("\r\nFreeRTOS I/O controller\r\n");if(configTICK_RATE_HZ!=1000)fail();/* CHANGE: explicit GPIO directions and check every allocation */Xil_Out32(GPIO0_BASE+4,0xffff);Xil_Out32(GPIO0_BASE+12,0);g_print_mx=xSemaphoreCreateMutex();g_q=xQueueCreate(16,sizeof(event_t));g_log=pvPortMalloc(LOG_ENTRIES*sizeof(event_t));if(!g_print_mx||!g_q||!g_log)fail();if(xTaskCreate(input_task,"input",256,NULL,3,&h_input)!=pdPASS||xTaskCreate(display_task,"display",256,NULL,3,&h_display)!=pdPASS||xTaskCreate(logger_task,"logger",256,NULL,2,&h_logger)!=pdPASS||xTaskCreate(shell_task,"shell",768,NULL,2,&h_shell)!=pdPASS||xTaskCreate(monitor_task,"monitor",512,NULL,1,&h_monitor)!=pdPASS)fail();TimerHandle_t hb=xTimerCreate("hb",pdMS_TO_TICKS(500),pdTRUE,NULL,heartbeat_cb);if(!hb||xTimerStart(hb,0)!=pdPASS)fail();vTaskStartScheduler();for(;;){}}
