/*
 * scheduler.c
 *
 *  Created on: Nov 12, 2025
 *      Author: pc
 */

#include "scheduler.h"
//sTasks SCH_tasks_G[SCH_MAX_TASKS];
//uint8_t current_index_task = 0;
//
//#define TIMER_CYCLE	10
//
//void SCH_Init(void){
//	current_index_task = 0;
//}
//
//void SCH_Add_Task ( void (*pFunction)() , uint32_t DELAY, uint32_t PERIOD){
//	if(current_index_task < SCH_MAX_TASKS){
//		SCH_tasks_G[current_index_task].pTask = pFunction;
//		SCH_tasks_G[current_index_task].Delay = DELAY;
//		SCH_tasks_G[current_index_task].Period = PERIOD;
//		SCH_tasks_G[current_index_task].RunMe = 0;
//
//		SCH_tasks_G[current_index_task].TaskID = current_index_task;
//
//		current_index_task++;
//	}
//}
//
//void SCH_Update(void){
//	for (int i=0; i<current_index_task;i++){
//		if(SCH_tasks_G[i].Delay > 0) {
//			SCH_tasks_G[i].Delay--;
//		}else{
//			SCH_tasks_G[i].Delay = SCH_tasks_G[i].Period;
//			SCH_tasks_G[i].RunMe += 1;
//		}
//	}
//}
//
//void SCH_Dispatch_Tasks(void){
//	for(int i=0; i<current_index_task; i++){
//		if(SCH_tasks_G[i].RunMe > 0){
//			SCH_tasks_G[i].RunMe--;
//			(*SCH_tasks_G[i].pTask)();
//		}
//	}
//}


sTasks SCH_tasks_G[SCH_MAX_TASKS];
static int heap_size = 0;
static uint32_t current_tick = 0;
static uint32_t next_task_id = 1;


static void swap(int i, int j) {
    sTasks tmp = SCH_tasks_G[i];
    SCH_tasks_G[i] = SCH_tasks_G[j];
    SCH_tasks_G[j] = tmp;
}


static void reheapUp(int position) {
	if (position <= 0) return;
	int parent = (position - 1)/2;
	if ((SCH_tasks_G[position].Delay < SCH_tasks_G[parent].Delay)){
		swap(position, parent);
		position = parent;
	}
}


static void reheapDown(int position) {
	int leftChild = position*2 + 1;
	int rightChild = position*2 + 2;
	int topPosition = position;

	if (leftChild < heap_size && SCH_tasks_G[leftChild].Delay < SCH_tasks_G[topPosition].Delay) {
		topPosition = leftChild;
	}

	if (rightChild < heap_size && SCH_tasks_G[rightChild].Delay < SCH_tasks_G[topPosition].Delay) {
		topPosition = rightChild;
	}
	if (topPosition != position) {
		swap(position, topPosition);
		reheapDown(topPosition);
	}
}

void SCH_Init(void) {
    memset(SCH_tasks_G, 0, sizeof(sTasks));
    heap_size = 0;
    current_tick = 0;
    next_task_id = 1;
}

uint32_t SCH_Add_Task(void (*pFunction)(void), uint32_t DELAY, uint32_t PERIOD) {
    if (heap_size >= SCH_MAX_TASKS) return 0xFFFF;

    SCH_tasks_G[heap_size].pTask = pFunction;
    SCH_tasks_G[heap_size].Delay = current_tick + DELAY;
    SCH_tasks_G[heap_size].Period = PERIOD;
    SCH_tasks_G[heap_size].taskID = heap_size;

    reheapUp(heap_size);
    heap_size++;

    return SCH_tasks_G[heap_size-1].taskID;
}

void SCH_Update(void) {
    current_tick++;
}

void SCH_Dispatch_Tasks(void) {
    while (heap_size > 0 && SCH_tasks_G[0].Delay <= current_tick) {
        sTasks task = SCH_tasks_G[0];

        if (task.pTask) task.pTask();

        SCH_tasks_G[0] = SCH_tasks_G[heap_size - 1];
		heap_size--;
		reheapDown(0);

        if (task.Period > 0) {
        	SCH_tasks_G[heap_size].pTask = task.pTask;
        	SCH_tasks_G[heap_size].Delay = current_tick + task.Period;
        	SCH_tasks_G[heap_size].Period = task.Period;
        	SCH_tasks_G[heap_size].taskID = task.taskID;
            reheapUp(heap_size);
            heap_size++;
        }
    }
}

uint8_t SCH_Delete_Task(uint32_t taskID) {
    if (taskID == 0) return 0;

//    DISABLE_INTERRUPTS();

    int idx = -1;
    for (int i = 0; i < heap_size; i++) {
        if (SCH_tasks_G[i].taskID == taskID) {
            idx = i;
            break;
        }
    }

    if (idx == -1) {
//        ENABLE_INTERRUPTS();
        return 0;
    }

    SCH_tasks_G[idx] = SCH_tasks_G[heap_size - 1];
    heap_size--;

    if (idx < heap_size) {
        uint32_t parent_time = (idx > 0) ? SCH_tasks_G[(idx-1)/2].Delay : 0;

        if (idx > 0 && SCH_tasks_G[idx].Delay < parent_time) {
            reheapUp(idx);
        } else {
            reheapDown(idx);
        }
    }

//    ENABLE_INTERRUPTS();
    return 1;
}




