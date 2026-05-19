/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    manual.c
  * @brief   Liam Danielski
  ******************************************************************************
*/



#include "variables.h"
#include "main.h"

#include "manual.h"
#include "joystick.h"
#include "lcd.h"




volatile int man_option = 0;
char send[20];

volatile bool mode = false;



void manual_control(){
  
  print_manual_control();

  man_option = 0;
    
  while(running_flag){
    
    read_JS();
    JS_check();

    if(mode == false){
      sprintf(send, "0:%d:%d\n", vertical, horizontal);
      transmit(send);
      HAL_Delay(100);
    }else if(mode == true){
      manual_flag_handler();

      if(update_arrow){
        print_manual_arrow();
        update_arrow = false;
      }
    }

    if(update_select){
      
      if(mode == false){
        mode = true;
        man_option = 0;
        print_manual_arrow();
      }else{
        switch(man_option){
          case 0:
            mode = false;
            update_select = false;
            clear_manual_arrow();
            break;

          case 1:
            sprintf(send, "1:%d:%d\n", vertical, horizontal);
            running_flag = false;
            function_option = 0;
            break;

          case 2:
            sprintf(send, "2:%d:%d\n", vertical, horizontal);
          
          case 3: 
            sprintf(send, "3:%d:%d\n", vertical, horizontal);
        }
        transmit(send);
      }
      update_select = false;
    }
  }
}


void print_manual_control(){
  lcd_write(0x01, 0); // Clear 

  lcd_write(RAD_1, 0);
  lcd_print("MANUAL CONTROL");

   lcd_write(RAD_2, 0);
  lcd_print("EXIT");

   lcd_write(RAD_3, 0);
  lcd_print("PICK UP");

   lcd_write(RAD_4, 0);
  lcd_print("RELEASE");
}



void manual_flag_handler() {

  if(down_flag) {
    man_option--;

    if(man_option < 0){
      man_option = 3;
    }
    down_flag = false;
    update_arrow = true;
  }

  if(up_flag) {
    man_option++;

    if(man_option > 3) {
      man_option = 0;
    }
    up_flag = false;
    update_arrow = true;
  }
}



void print_manual_arrow() {
  
  
  switch(man_option){

    case 0:
      clear_manual_arrow();
      set_arrow(RAD_1, 14);
      break;

    case 1:
      clear_manual_arrow();
      set_arrow(RAD_2, 4);
      break;

     case 2:
      clear_manual_arrow();
      set_arrow(RAD_3, 7);
      break;

     case 3:
      clear_manual_arrow();
      set_arrow(RAD_4, 7);
      break;
  }

}


void clear_manual_arrow(){

  delete_arrow(RAD_1, 14);

  delete_arrow(RAD_2, 4);

  delete_arrow(RAD_3, 7);

  delete_arrow(RAD_4, 7);
}








