#include "state_machine.h"
#include "led.h"
#include "stm32h7xx_hal.h"

/*当前状态变量*/
static state_t current_state;

/*定义状态函数类型*无参*无返回值*/
typedef void(*state_func)(void);

/*状态函数声明*/
static void state_idle_run(void);

static void state_running_run(void);

static void state_alarm_run(void);

/*状态函数说明*/
static void static_idle_run(void);

static void state_running_run(void);

static void state_alarm_run(void);

/*状态表*状态编号--->对应函数*/
static const state_func state_table[STATE_COUNT]={
    [STATE_IDLE]=state_idle_run,
    [STATE_RUNNING]=state_running_run,
    [STATE_ALARM]=state_alarm_run
};


/*初始化状态机*/
void state_machine_init(void)
{
    current_state=STATE_IDLE;
}

/*状态机主函数*/
void state_machine_run(void)
{
    if(state_table[current_state]!=NULL)
    {
        state_table[current_state]();
    }
}

/*IDLE状态**LED全部关闭*/
static void state_idle_run(void)
{
    led_off(
        LED1_PIN|
        LED2_PIN|
        LED3_PIN|
        LED4_PIN
    );

    /*示例：收到启动指令*切换到运行状态*/
    current_state=STATE_RUNNING;
}
/*RUNNING状态*LED流水灯*/
static void state_running_run(void)
{
    static uint8_t index=0;
    /*关闭全部LED*/
    led_off(
        LED1_PIN|
        LED2_PIN|
        LED3_PIN|
        LED4_PIN
    );
    /*点亮LED*/
    switch(index)
    {
        case 0:
            led_on(LED1_PIN);
            break;

        case 1:
            led_on(LED2_PIN);
            break;
        
        case 2:
            led_on(LED3_PIN);
            break;


        case 3:
            led_on(LED4_PIN);
            break;

        default:
            break;
    }

    index++;

    if(index >= 4)
    {
        index = 0;
    }

    HAL_Delay(200);

}


/*ALARM状态*快速闪烁*/
static void state_alarm_run(void)
{

    led_on(
        LED1_PIN |
        LED2_PIN |
        LED3_PIN |
        LED4_PIN
    );

    HAL_Delay(100);

    led_off(
        LED1_PIN |
        LED2_PIN |
        LED3_PIN |
        LED4_PIN
    );

    HAL_Delay(100);
}
