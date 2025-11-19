/*
 * fsm_manual.c
 *
 *  Created on: Nov 3, 2025
 *      Author: pc
 */

#include "fsm_manual.h"

int temp_red_duration = 0;
int temp_green_duration = 0;
int temp_amber_duration = 0;

void fsm_manual_run(){
	switch(status){
	case MAN_RED:
		if (isTimerExpired(0) == 1) {
			setTimer(0, 25);
			index_led = (index_led + 1)%4;
			update7SEG(index_led);
			HAL_GPIO_TogglePin(LED_RED0_GPIO_Port, LED_RED0_Pin);
			HAL_GPIO_TogglePin(LED_RED1_GPIO_Port, LED_RED1_Pin);
		}

		if(isButtonPressed(1) == 1){
			if(temp_red_duration < 99) temp_red_duration++;
			updateLedBuffer(temp_red_duration, status);
		}

		if(isButtonPressed(2) == 1){
			red_duration = temp_red_duration;
			updateLedBuffer(red_duration, status);
			//auto update green & yellow
			amber_duration = (temp_red_duration/3);
			green_duration = (temp_red_duration - temp_red_duration/3);
		}

		if(isButtonPressed(0) == 1){
			status = MAN_AMBER;
			light_traffic1_color(AMBER);
			light_traffic2_color(AMBER);
			updateLedBuffer(amber_duration, status);
			temp_red_duration = 0;
			temp_amber_duration = 0;
			setTimer(0,25); //toggle 2Hz
		}

		break;
	case MAN_AMBER:
		if(isTimerExpired(0) == 1){
			setTimer(0, 25);
			index_led = (index_led + 1)%4;
			update7SEG(index_led);
			HAL_GPIO_TogglePin(LED_AMBER0_GPIO_Port, LED_AMBER0_Pin);
			HAL_GPIO_TogglePin(LED_AMBER1_GPIO_Port, LED_AMBER1_Pin);
		}

		if(isButtonPressed(1) == 1){
			if(temp_amber_duration < 99) temp_amber_duration++;
			updateLedBuffer(temp_amber_duration, status);
			setTimer(0, 25);
		}

		if(isButtonPressed(2) == 1){
			amber_duration = temp_amber_duration;
			updateLedBuffer(amber_duration, status);
			//auto update green & yellow
			if (temp_amber_duration*3 < 99){
				red_duration = (temp_amber_duration*3);
				green_duration = (temp_amber_duration*3 - temp_amber_duration);
			}else{
				red_duration = 99;
				green_duration = (99 - temp_amber_duration);
			}
		}

		if(isButtonPressed(0) == 1){
			status = MAN_GREEN;
			light_traffic1_color(GREEN);
			light_traffic2_color(GREEN);
			updateLedBuffer(green_duration,status);
			temp_green_duration = 0;
			setTimer(0,25); //toggle 2Hz
		}
		break;
	case MAN_GREEN:
		if (isTimerExpired(0) == 1) {
			setTimer(0, 25);
			index_led = (index_led + 1)%4;
			update7SEG(index_led);
			HAL_GPIO_TogglePin(LED_GREEN0_GPIO_Port, LED_GREEN0_Pin);
			HAL_GPIO_TogglePin(LED_GREEN1_GPIO_Port, LED_GREEN1_Pin);
		}

		if(isButtonPressed(1) == 1){
			if(temp_green_duration < 99) temp_green_duration++;
			updateLedBuffer(temp_green_duration, status);
			setTimer(0, 25);
		}

		if(isButtonPressed(2) == 1){
			green_duration = temp_green_duration;
			//auto update green & yellow
			updateLedBuffer(green_duration, status);
			if (temp_green_duration*2 < 99){
				red_duration = temp_green_duration*2;
				amber_duration = (temp_green_duration*2 - temp_green_duration);
			}else{
				red_duration = 99;
				amber_duration = (99 - temp_green_duration);
			}
		}

		if(isButtonPressed(0) == 1){
			light_traffic1_duration = red_duration;
			light_traffic2_duration = green_duration;
			updateLedBuffer(light_traffic1_duration, light_traffic2_duration);
			index_led = 0;
			update7SEG(index_led);
			status = AUTO_RED_GREEN;
			setTimer(1,green_duration*100);
			setTimer(2,100);
			setTimer(0, 25);
		}
		break;
	default:
		break;
	}
}
