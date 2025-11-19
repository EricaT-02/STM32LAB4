/*
 * software_timer.h
 *
 *  Created on: Oct 8, 2025
 *      Author: pc
 */

#ifndef INC_SOFTWARE_TIMER_H_
#define INC_SOFTWARE_TIMER_H_

#define MAX_TIMER	3
#define TIMER_CYCLE	10

extern int timer_counter[MAX_TIMER];
extern int timer_flag[MAX_TIMER];
extern int timer1_flag;
void setTimer1(int duration);

void setTimer(int index, int duration);
int isTimerExpired(int index);

void timer_run();


#endif /* INC_SOFTWARE_TIMER_H_ */
