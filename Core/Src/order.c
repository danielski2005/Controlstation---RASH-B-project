/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    order.c
  * @brief   Liam Danielski
  ******************************************************************************
*/



#include "variables.h"
#include "main.h"

#include "order.h"
#include "lcd.h"
#include "joystick.h"


//private variables 
volatile int order_option = 0;

char* order_msg[] = {"0\n", "1\n", "2\n", "3\n", "4\n", "5\n", "6\n"};


/*********************************************************************/


void print_order_menu(){

  lcd_write(0x01, 0);

  lcd_write(RAD_1, 0);
  lcd_print(" EXIT");
   lcd_print("<-");

  lcd_write(RAD_2, 0);
  lcd_print(" 1A    4A");

  lcd_write(RAD_3, 0);
  lcd_print(" 2A    5A");

  lcd_write(RAD_4, 0);
  lcd_print(" 3A    6A");
}


/*********************************************************************/


void order(){

  print_order_menu();
  order_option = 0;

  while(running_flag){
    
    read_JS();
    JS_check();
    order_flag_handler();

    if(update_arrow) {
      print_order_arrow();
      update_arrow = false;
    }

    if(update_select) {
      running_flag = false;
    }
  }


  read_option();
  update_select = false;
}


/*********************************************************************/


void order_flag_handler() {

  if(down_flag) {
    order_option--;

    if(order_option < 0){
      order_option = 6;
    }
    down_flag = false;
    update_arrow = true;
  }

  if(up_flag) {
    order_option++;

    if(order_option > 6) {
      order_option = 0;
    }
    up_flag = false;
    update_arrow = true;
  }
}


/*********************************************************************/


void print_order_arrow(){

    clear_order_arrow();

  switch(order_option){

    case 0: set_arrow(RAD_1, 5); break;

    case 1: set_arrow(RAD_2, 3); break;

    case 2: set_arrow(RAD_3, 3); break;

    case 3: set_arrow(RAD_4, 3); break;

    case 4: set_arrow(RAD_2, 9); break;

    case 5: set_arrow(RAD_3, 9); break;

    case 6: set_arrow(RAD_4, 9); break;
    
    default: break;
  }
}


/*********************************************************************/


void clear_order_arrow(){
  delete_arrow(RAD_1, 5);

  delete_arrow(RAD_2, 3);
  delete_arrow(RAD_2, 9);

  delete_arrow(RAD_3, 3);
  delete_arrow(RAD_3, 9);

  delete_arrow(RAD_4, 3);
  delete_arrow(RAD_4, 9);
}


/*********************************************************************/


void read_option(){

  if(order_option != 0){
    transmit(order_msg[order_option]);
  }
  update_select = false;
  function_option = 0;
}









