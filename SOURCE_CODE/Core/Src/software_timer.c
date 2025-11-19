/*
 * software_timer.c
 *
 *  Created on: Oct 8, 2025
 *      Author: pc
 */
#include "software_timer.h"
#include "main.h"

int timer_counter[MAX_TIMER] = {0};
int timer_flag[MAX_TIMER] = {0};

void setTimer(int index, int duration) {
	if (index <0 || index >= MAX_TIMER) return;
	timer_counter[index] = duration;
	timer_flag[index] = 0;
}

int isTimerExpired(int index) {
	if (index < 0 || index >= MAX_TIMER) return 0;
	if (timer_flag[index] == 1) {
		timer_flag[index] = 0;
		return 1;
	}
	return 0;
}

void timer_run() {
	for (int i=0; i < MAX_TIMER; i++) {
		if (timer_counter[i] > 0) {
			timer_counter[i]--;
			if (timer_counter[i] <= 0) {
					timer_counter[i] = 0;
					timer_flag[i] = 1;
			}
		}
	}
}

