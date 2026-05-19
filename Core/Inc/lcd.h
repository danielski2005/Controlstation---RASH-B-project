/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    lcd.h
  * @brief   Liam Danielski
  ******************************************************************************
*/
 

#ifndef __LCD_H
#define __LCD_H


#include "stdint.h"


void lcd_init();

void lcd_write(uint8_t val, uint8_t mode);

void lcd_print(char *str);

void delete_arrow(uint8_t row, int placement);

void set_arrow(uint8_t row, int placement);


#endif
