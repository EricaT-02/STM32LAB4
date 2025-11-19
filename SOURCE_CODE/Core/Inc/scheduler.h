/*
 * scheduler.h
 *
 *  Created on: Nov 12, 2025
 *      Author: pc
 */

#ifndef INC_SCHEDULER_H_
#define INC_SCHEDULER_H_

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "global.h"
#include "fsm_automatic.h"
#include "fsm_manual.h"


typedef struct {
    void (*pTask)(void);
    uint32_t Delay;
    uint32_t Period;
    uint32_t taskID;
    uint8_t RunMe;
} sTasks;
//
#define SCH_MAX_TASKS 10

void SCH_Init(void);

uint32_t SCH_Add_Task ( void (*pFunction)(),
					uint32_t DELAY,
					uint32_t PERIOD);

void SCH_Update(void);

void SCH_Dispatch_Tasks(void);

uint8_t SCH_Delete_Task(uint32_t taskID);

#endif /* INC_SCHEDULER_H_ */
