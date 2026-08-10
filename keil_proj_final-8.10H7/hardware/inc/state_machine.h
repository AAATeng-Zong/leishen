#ifndef STATE_MACHINE_H
#define STATE_MACHINE_H
#include "stdint.h"

/*状态定义*/
typedef enum{
    STATE_IDLE=0,
    STATE_RUNNING,
    STATE_ALARM,
    STATE_COUNT
}state_t;

/*初始化状态机*/
void state_machine_init(void);

/*状态机运行*/
void state_machine_run(void);

#endif