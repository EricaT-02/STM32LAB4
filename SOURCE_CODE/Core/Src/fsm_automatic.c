/*
 * fsm_automatic.c
 *
 *  Created on: Nov 1, 2025
 *      Author: pc
 */
#include "fsm_automatic.h"

void fsm_automatic_run(){
	switch(status){
	case INIT:
		light_traffic1_duration = red_duration;
		light_traffic2_duration = green_duration;
		updateLedBuffer(red_duration, green_duration);
		index_led = 0;
		update7SEG(0);
		status = AUTO_RED_GREEN;
		setTimer(1,green_duration*100);
		setTimer(2,100);
		setTimer(0, 25);
		break;
	case AUTO_RED_GREEN:
		light_traffic1_color(RED);
		light_traffic2_color(GREEN);
		if (isTimerExpired(0) == 1) {
			index_led = (index_led+1)%4;
			update7SEG(index_led);
			setTimer(0, 25);
		}
		if (isTimerExpired(2)==1) {
			light_traffic1_duration--;
			light_traffic2_duration--;
			updateLedBuffer(light_traffic1_duration, light_traffic2_duration);
			setTimer(2,100);
		}
		if(isTimerExpired(1)==1){
			status = AUTO_RED_AMBER;
			light_traffic2_duration = amber_duration;
			light_traffic1_duration = amber_duration;
			updateLedBuffer(amber_duration, amber_duration);
			index_led = 0;
			update7SEG(index_led);
			setTimer(0,25);
			setTimer(1, amber_duration*100);
			setTimer(2, 100);

		}
		if(isButtonPressed(0)==1){
			status = MAN_RED;
			light_traffic1_color(RED);
			light_traffic2_color(RED);
			updateLedBuffer(red_duration,status);
			index_led = 0;
			update7SEG(index_led);
			setTimer(0,25); //toggle 2Hz
		}
		break;
	case AUTO_RED_AMBER:
		light_traffic1_color(RED);
		light_traffic2_color(AMBER);
		if (isTimerExpired(0) == 1) {
			index_led = (index_led+1)%4;
			update7SEG(index_led);
			setTimer(0, 25);
		}
		if (isTimerExpired(2)==1) {
			light_traffic1_duration--;
			light_traffic2_duration--;
			updateLedBuffer(light_traffic1_duration, light_traffic2_duration);
			setTimer(2, 100);
		}

		if(isTimerExpired(1)==1){
			light_traffic1_duration = green_duration;
			light_traffic2_duration = red_duration;
			updateLedBuffer(green_duration, red_duration);
			index_led = 0;
			update7SEG(index_led);
			status = AUTO_GREEN_RED;
			setTimer(1, green_duration*100);
			setTimer(0,25);
			setTimer(2, 100);
		}

		if(isButtonPressed(0)==1){
			status = MAN_RED;
			light_traffic1_color(RED);
			light_traffic2_color(RED);
			updateLedBuffer(red_duration,status);
			index_led = 0;
			update7SEG(index_led);
			setTimer(0,25); //toggle 2Hz
		}
		break;
	case AUTO_GREEN_RED:
		light_traffic1_color(GREEN);
		light_traffic2_color(RED);
		if (isTimerExpired(0) == 1) {
			index_led = (index_led+1)%4;
			update7SEG(index_led);
			setTimer(0, 25);
		}
		if (isTimerExpired(2)==1) {
			light_traffic1_duration--;
			light_traffic2_duration--;
			updateLedBuffer(light_traffic1_duration, light_traffic2_duration);
			setTimer(2, 100);
		}

		if(isTimerExpired(1)==1){
			light_traffic1_duration = amber_duration;
			light_traffic2_duration = amber_duration;
			updateLedBuffer(amber_duration, amber_duration);
			index_led = 0;
			update7SEG(index_led);
			status = AUTO_AMBER_RED;
			setTimer(1, amber_duration*100);
			setTimer(0,25);
			setTimer(2, 100);
		}

		if(isButtonPressed(0)==1){
			status = MAN_RED;
			light_traffic1_color(RED);
			light_traffic2_color(RED);
			updateLedBuffer(red_duration,status);
			index_led = 0;
			update7SEG(index_led);
			setTimer(0,25); //toggle 2Hz
		}
		break;
	case AUTO_AMBER_RED:
		light_traffic1_color(AMBER);
		light_traffic2_color(RED);
		if (isTimerExpired(0) == 1) {
			index_led = (index_led+1)%4;
			update7SEG(index_led);
			setTimer(0, 25);
		}
		if (isTimerExpired(2)==1) {
			light_traffic1_duration--;
			light_traffic2_duration--;
			updateLedBuffer(light_traffic1_duration, light_traffic2_duration);
			setTimer(2, 100);
		}

		if(isTimerExpired(1)==1){
			light_traffic1_duration = red_duration;
			light_traffic2_duration = green_duration;
			updateLedBuffer(red_duration, green_duration);
			index_led = 0;
			update7SEG(0);
			status = AUTO_RED_GREEN;
			setTimer(1,green_duration*100);
			setTimer(2,100);
			setTimer(0, 25);
		}

		if(isButtonPressed(0)==1){
			status = MAN_RED;
			light_traffic1_color(RED);
			light_traffic2_color(RED);
			updateLedBuffer(red_duration,status);
			index_led = 0;
			update7SEG(index_led);
			setTimer(0,25); //toggle 2Hz
		}
		break;
	default:
		break;
	}
}

