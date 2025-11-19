/*
 * global.c
 *
 *  Created on: Nov 1, 2025
 *      Author: pc
 */

#include "global.h"

int status = INIT;
int index_led = 0;
int red_duration = 5;
int green_duration = 3;
int amber_duration = 2;
int light_traffic1_duration = 5;
int light_traffic2_duration = 3;

int led_buffer[MAX_LED];

uint8_t segment_digits[10][7] = {
	{0,0,0,0,0,0,1}, // 0
	{1,0,0,1,1,1,1}, // 1
	{0,0,1,0,0,1,0}, // 2
	{0,0,0,0,1,1,0}, // 3
	{1,0,0,1,1,0,0}, // 4
	{0,1,0,0,1,0,0}, // 5
	{0,1,0,0,0,0,0}, // 6
	{0,0,0,1,1,1,1}, // 7
	{0,0,0,0,0,0,0}, // 8
	{0,0,0,0,1,0,0}  // 9
};

void display7SEG(int num) {
	if (num > 9)	return;
	HAL_GPIO_WritePin(SEG0_GPIO_Port, SEG0_Pin, segment_digits[num][0] ? SET : RESET);
	HAL_GPIO_WritePin(SEG1_GPIO_Port, SEG1_Pin, segment_digits[num][1] ? SET : RESET);
	HAL_GPIO_WritePin(SEG2_GPIO_Port, SEG2_Pin, segment_digits[num][2] ? SET : RESET);
	HAL_GPIO_WritePin(SEG3_GPIO_Port, SEG3_Pin, segment_digits[num][3] ? SET : RESET);
	HAL_GPIO_WritePin(SEG4_GPIO_Port, SEG4_Pin, segment_digits[num][4] ? SET : RESET);
	HAL_GPIO_WritePin(SEG5_GPIO_Port, SEG5_Pin, segment_digits[num][5] ? SET : RESET);
	HAL_GPIO_WritePin(SEG6_GPIO_Port, SEG6_Pin, segment_digits[num][6] ? SET : RESET);
}
void update7SEG(int index) {
	switch(index) {
	case 0:
		HAL_GPIO_WritePin(EN0_GPIO_Port, EN0_Pin, RESET);
		HAL_GPIO_WritePin(EN1_GPIO_Port, EN1_Pin, SET);
		HAL_GPIO_WritePin(EN2_GPIO_Port, EN2_Pin, SET);
		HAL_GPIO_WritePin(EN3_GPIO_Port, EN3_Pin, SET);
		display7SEG(led_buffer[0]);
		break;
	case 1:
		HAL_GPIO_WritePin(EN0_GPIO_Port, EN0_Pin, SET);
		HAL_GPIO_WritePin(EN1_GPIO_Port, EN1_Pin, RESET);
		HAL_GPIO_WritePin(EN2_GPIO_Port, EN2_Pin, SET);
		HAL_GPIO_WritePin(EN3_GPIO_Port, EN3_Pin, SET);
		display7SEG(led_buffer[1]);
		break;
	case 2:
		HAL_GPIO_WritePin(EN0_GPIO_Port, EN0_Pin, SET);
		HAL_GPIO_WritePin(EN1_GPIO_Port, EN1_Pin, SET);
		HAL_GPIO_WritePin(EN2_GPIO_Port, EN2_Pin, RESET);
		HAL_GPIO_WritePin(EN3_GPIO_Port, EN3_Pin, SET);
		display7SEG(led_buffer[2]);
		break;
	case 3:
		HAL_GPIO_WritePin(EN0_GPIO_Port, EN0_Pin, SET);
		HAL_GPIO_WritePin(EN1_GPIO_Port, EN1_Pin, SET);
		HAL_GPIO_WritePin(EN2_GPIO_Port, EN2_Pin, SET);
		HAL_GPIO_WritePin(EN3_GPIO_Port, EN3_Pin, RESET);
		display7SEG(led_buffer[3]);
		break;
	default:
		break;
	}
}

void updateLedBuffer(int light_traffic1_duration, int light_traffic2_duration){
	led_buffer[0] = light_traffic1_duration/10;
	led_buffer[1] = light_traffic1_duration%10;
	led_buffer[2] = light_traffic2_duration/10;
	led_buffer[3] = light_traffic2_duration%10;
}
