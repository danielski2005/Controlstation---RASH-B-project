/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    joystick.c
  * @brief   Liam Danielski
  ******************************************************************************
*/


#include "variables.h"
#include "main.h"

#include "joystick.h"
#include "adc.h"


//reiceves Joystick data through adc
volatile uint32_t JS_data[2];

//Joystick flags 
volatile bool down_ready_flag = true;
volatile bool up_ready_flag = true;
volatile bool select_ready_flag = true;




/* read_JS()
*
* reads data from Joystick and stores it in JS_data
* variable. Then calls upon the function JS_data_converter().
*
*/


void read_JS() {

  HAL_ADC_Start_DMA(&hadc1, JS_data, 2);

  if(HAL_GPIO_ReadPin(JS_SELECT_GPIO_Port, JS_SELECT_Pin) == GPIO_PIN_SET) {
    select = 0;
  }else {
    select = 1;
  }

  JS_data_converter();

  HAL_ADC_Stop_DMA(&hadc1);
}


/* JS_data_converter()
*
* converts the raw data from the adc into values between
* (-50 to 50). 
*
*/


void JS_data_converter() {

  int vertical_temp = (JS_data[0] * 100) / 4028;
  int horizontal_temp = (JS_data[1] * 100)/ 4032;

  horizontal_temp = horizontal_temp - 50;
  vertical_temp = vertical_temp - 50;

  horizontal = horizontal_temp * -2;
  vertical = vertical_temp * -2;
}






void JS_check() {

  if(horizontal > 80 && down_flag == false && down_ready_flag) {
    down_flag = true;
    down_ready_flag = false;
  }

  if(horizontal <  -80 && up_flag == false && up_ready_flag) {
    up_flag = true;
    up_ready_flag = false;
  }

  if(select == 1 && select_ready_flag){
    update_select = true;
    select_ready_flag = false;
  }

 

  if(horizontal < 10 && horizontal > -10) {
    up_ready_flag = true;
    down_ready_flag = true;  
  }

  if(select == 0){
    select_ready_flag = true;
  }
}




