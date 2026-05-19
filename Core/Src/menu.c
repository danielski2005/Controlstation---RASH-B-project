/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    menu.c
  * @brief   Liam Danielski
  ******************************************************************************
*/


#include "variables.h"
#include "main.h"

#include "menu.h"
#include "lcd.h"
#include "joystick.h"


//private functions
volatile int menu_option = 1;


/*********************************************************************/


void print_menu() {
  lcd_write(0x01, 0); // Clear 

  lcd_write(RAD_1, 0);
  lcd_print("--- MENU ---");

  lcd_write(RAD_2, 0);
  lcd_print("1. M0VE 0BJECT");
  lcd_print("<-");
  

  lcd_write(RAD_3, 0);
  lcd_print("2. TRANSP0RT");
  
  lcd_write(RAD_4, 0);
  lcd_print("3. MAN C0NTR0L");
}


/*********************************************************************/


void menu() {

  print_menu();

  while(running_flag){

    read_JS();
    JS_check();

    menu_flag_handler();

    if(update_arrow) {
      print_menu_arrow();
      update_arrow = false;
    }

    if(update_select) {

      function_option = menu_option;

      update_select = false;
      running_flag = false;
    }
  }

  HAL_Delay(50);
}


/*********************************************************************/


void menu_flag_handler() {

  if(down_flag) {
    menu_option--;

    if(menu_option < 1){
      menu_option = 3;
    }
    down_flag = false;
    update_arrow = true;
  }

  if(up_flag) {
    menu_option++;

    if(menu_option > 3) {
      menu_option = 1;
    }
    up_flag = false;
    update_arrow = true;
  }
}


/*********************************************************************/


void print_menu_arrow(){


  switch(menu_option){

  case 1:
    set_arrow(RAD_2 , 14);
    delete_arrow(RAD_3, 12);
    delete_arrow(RAD_4, 14);
    break;

  case 2:
    delete_arrow(RAD_2 , 14);
    set_arrow(RAD_3, 12);
    delete_arrow(RAD_4, 14);
    break;

  case 3: 
    delete_arrow(RAD_2 , 14);
    delete_arrow(RAD_3, 12);
    set_arrow(RAD_4, 14);
    break;

  }
}





