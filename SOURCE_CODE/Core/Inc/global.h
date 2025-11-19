/*
 * global.h
 *
 *  Created on: Nov 1, 2025
 *      Author: pc
 */

#ifndef INC_GLOBAL_H_
#define INC_GLOBAL_H_

#include "software_timer.h"
#include "button.h"
#include "light_traffic.h"
#include "main.h"

#define INIT			0
#define AUTO_RED_GREEN	1
#define AUTO_RED_AMBER	5
#define AUTO_GREEN_RED	6
#define	AUTO_AMBER_RED	7
#define MAN_RED			2
#define	MAN_AMBER		3
#define	MAN_GREEN		4

#define MAX_LED			4

extern int status;
extern int index_led;
extern int red_duration;
extern int green_duration;
extern int amber_duration;
extern int light_traffic1_duration;
extern int light_traffic2_duration;

extern int led_buffer[MAX_LED];

void display7SEG(int index);
void update7SEG(int index);
void updateLedBuffer(int light_traffic1_duration, int light_traffic2_duration);

#endif /* INC_GLOBAL_H_ */
