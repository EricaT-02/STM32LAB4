/*
 * traffic_light.h
 *
 *  Created on: Nov 2, 2025
 *      Author: pc
 */

#ifndef INC_LIGHT_TRAFFIC_H_
#define INC_LIGHT_TRAFFIC_H_

typedef enum {
	RED = 0,
	GREEN,
	AMBER
} COLOR;

void light_traffic1_color(COLOR c);
void light_traffic2_color(COLOR c);

#endif /* INC_LIGHT_TRAFFIC_H_ */
