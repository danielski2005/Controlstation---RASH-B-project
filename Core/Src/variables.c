/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    manual.c
  * @brief   Liam Danielski
  ******************************************************************************
*/


//header file
#include "variables.h"


//lcd adresses
const uint8_t RAD_1 = 0x80;
const uint8_t RAD_2 = 0xC0;
const uint8_t RAD_3 = 0x90;
const uint8_t RAD_4 = 0xD0;


//converted values from Joystick data
volatile int vertical;
volatile int horizontal;
volatile int select = 0;


//function selection variables
volatile int function_option = 0;
volatile bool running_flag = true;


//menu flags
volatile bool update_select = false;
volatile bool update_arrow = false;


//Joystick movement flags
volatile bool up_flag = false;
volatile bool down_flag = false;












