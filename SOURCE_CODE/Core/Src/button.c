/*
 * button.c
 *
 *  Created on: Nov 3, 2025
 *      Author: pc
 */


#include "button.h"
int KeyReg0[MAX_BUTTONS] = {NORMAL_STATE};
int KeyReg1[MAX_BUTTONS] = {NORMAL_STATE};
int KeyReg2[MAX_BUTTONS] = {NORMAL_STATE};
int KeyReg3[MAX_BUTTONS] = {NORMAL_STATE};

GPIO_TypeDef* ButtonPort[MAX_BUTTONS] = {BUTTON1_GPIO_Port, BUTTON2_GPIO_Port, BUTTON3_GPIO_Port};
uint16_t ButtonPin[MAX_BUTTONS] = {BUTTON1_Pin, BUTTON2_Pin, BUTTON3_Pin};

int TimeOutForKeyPress =  20;
int button_pressed[MAX_BUTTONS] = {0};
int button_long_pressed[MAX_BUTTONS] = {0};
int button_flag[MAX_BUTTONS] = {0};

int isButtonPressed(int index){
	if(button_flag[index] == 1){
		button_flag[index] = 0;
		return 1;
	}
	return 0;
}

int isButtonLongPressed(int index){
	if(button_long_pressed[index] == 1){
		button_long_pressed[index] = 0;
		return 1;
	}
	return 0;
}

void subKeyProcess(){
	//TODO
	//HAL_GPIO_TogglePin(LED1_GPIO_Port, LED1_Pin);
	button_flag[0] = 1;
}

void getKeyInput(){
//	for (int i=0; i < MAX_BUTTONS; i++){
//		KeyReg2[i] = KeyReg1[i];
//		  KeyReg1[i] = KeyReg0[i];
//		  KeyReg0[i] = HAL_GPIO_ReadPin(ButtonPort[i], ButtonPin[i]);
//
//		  if ((KeyReg1[i] == KeyReg0[i]) && (KeyReg1[i] == KeyReg2[i])){
//			if (KeyReg2[i] != KeyReg3[i]){
//				KeyReg3[i] = KeyReg2[i];
//
//				if (KeyReg3[i] == PRESSED_STATE){
//					button_flag[i] = 1;
//					TimeOutForKeyPress = 20;
//				}
//
//			}else{
//			   TimeOutForKeyPress --;
//				if (TimeOutForKeyPress == 0){
//					TimeOutForKeyPress = 20;
//					if (KeyReg3[i] == PRESSED_STATE){
//						//subKeyProcess();
//						button_flag[i] = 1;
//					}
//				}
//			}
//		  }
//	}

	 // -------- BUTTON 1 (short press) --------
	KeyReg0[0] = KeyReg1[0];
	KeyReg1[0] = KeyReg2[0];
	KeyReg2[0] = HAL_GPIO_ReadPin(BUTTON1_GPIO_Port, BUTTON1_Pin);

	if ((KeyReg0[0] == KeyReg1[0]) && (KeyReg1[0] == KeyReg2[0])) {
		if (KeyReg3[0] != KeyReg2[0]) {
			KeyReg3[0] = KeyReg2[0];
			if (KeyReg2[0] == PRESSED_STATE) button_flag[0] = 1;
		}
	}

	// -------- BUTTON 2 (short press) --------
	KeyReg0[1] = KeyReg1[1];
	KeyReg1[1] = KeyReg2[1];
	KeyReg2[1] = HAL_GPIO_ReadPin(BUTTON2_GPIO_Port, BUTTON2_Pin);

	if ((KeyReg0[1] == KeyReg1[1]) && (KeyReg1[1] == KeyReg2[1])) {
		if (KeyReg3[1] != KeyReg2[1]) {
			KeyReg3[1] = KeyReg2[1];
			if (KeyReg2[1] == PRESSED_STATE) button_flag[1] = 1;
		}
	}

	// -------- BUTTON 3 (short + long press) --------
	KeyReg0[2] = KeyReg1[2];
	KeyReg1[2] = KeyReg2[2];
	KeyReg2[2] = HAL_GPIO_ReadPin(BUTTON3_GPIO_Port, BUTTON3_Pin);

	if ((KeyReg0[2] == KeyReg1[2]) && (KeyReg1[2] == KeyReg2[2])) {
		if (KeyReg3[2] != KeyReg2[2]) {
			KeyReg3[2] = KeyReg2[2];

			if (KeyReg2[2] == PRESSED_STATE) button_flag[2] = 1;
		}
	}
}

