/*
 * button.h
 *
 *  Created on: Oct 5, 2023
 *      Author: KAI
 */

#ifndef INC_BUTTON_H_
#define INC_BUTTON_H_

#include "main.h"

#define NORMAL_STATE SET
#define PRESSED_STATE RESET
#define MAX_BUTTONS 3

extern int button_flag[MAX_BUTTONS];
int isButtonPressed(int index);
void getKeyInput();

#endif /* INC_BUTTON_H_ */

