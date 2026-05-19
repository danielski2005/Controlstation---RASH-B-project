/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    menu.h
  * @brief   Liam Danielski
  ******************************************************************************
*/
 
#ifndef __MENU_H
#define __MENU_H

/* =====================================================================
*  NAME:        print_menu()
*  Description: Prints the gui for the starting menu with all the options
*               available.
*///=====================================================================


void print_menu();


/* =====================================================================
*  NAME:        menu()
*  Description: Reads values from joystick and handles them, for example
*               if pushed up the arrow which points at your current option
*               will move up one step. This is within a  while loop which
*               stops when the select button is pushed.
*///=====================================================================


void menu();


/* =====================================================================
*  NAME:        menu_flag_handler()
*  Description: Handles how the menu_option should navigate by reading 
*               joystick flags. Since there are three options it will only 
*               move between 1 to 3. It also turns on the arrow flag each 
*               time menu_option changesso that the arrow points at the 
*               correct option.
*///=====================================================================


void menu_flag_handler();


/* =====================================================================
*  NAME:        print_menu_arrow()
*  Description: Is the function that deletes and writes arrows to the lcd. 
*               It uses a switch statement with the value of the menu_option.
*///=====================================================================


void print_menu_arrow();


#endif