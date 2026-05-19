/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    variables.h
  * @brief   Liam Danielski
  ******************************************************************************
*/

#ifndef __VARIABLES_H
#define __VARIABLES_H


//standard includes
#include "stdio.h"
#include "stdbool.h"
#include "string.h"
#include "stdint.h"


//lcd adresses
extern const uint8_t RAD_1;
extern const uint8_t RAD_2;
extern const uint8_t RAD_3;
extern const uint8_t RAD_4;


//converted values from Joystick data
extern volatile int vertical;
extern volatile int horizontal;
extern volatile int select;


//function selection variables
extern volatile int function_option;
extern volatile bool running_flag;


//menu flags
extern volatile bool update_select;
extern volatile bool update_arrow;


//Joystick movement flags
extern volatile bool down_flag;
extern volatile bool up_flag;


#endif

