/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    lcd.c
  * @brief   Liam Danielski
  ******************************************************************************
*/


#include "variables.h"
#include "main.h"

#include "lcd.h"
#include "dac.h"



void lcd_init(void) {
  HAL_Delay(50);

  for(int i=0; i<3; i++) {
      HAL_GPIO_WritePin(RS_GPIO_Port, RS_Pin, 0);

      HAL_GPIO_WritePin(D4_GPIO_Port, D4_Pin, 1); 
      HAL_GPIO_WritePin(D5_GPIO_Port, D5_Pin, 1);
      HAL_GPIO_WritePin(D6_GPIO_Port, D6_Pin, 0); 
      HAL_GPIO_WritePin(D7_GPIO_Port, D7_Pin, 0);

      HAL_GPIO_WritePin(E_GPIO_Port, E_Pin, 1); 
      HAL_Delay(5); 
      HAL_GPIO_WritePin(E_GPIO_Port, E_Pin, 0);
       HAL_Delay(5); 

  }

  HAL_GPIO_WritePin(D4_GPIO_Port, D4_Pin, 0); 
  HAL_GPIO_WritePin(D5_GPIO_Port, D5_Pin, 1);

  HAL_GPIO_WritePin(E_GPIO_Port, E_Pin, 1); 
  HAL_Delay(5);
  HAL_GPIO_WritePin(E_GPIO_Port, E_Pin, 0);
   HAL_Delay(5); 

  //AI genererade standardinställningar
  lcd_write(0x28, 0); // 2 rader, 5x8 font
  lcd_write(0x0C, 0); // Display ON, Cursor OFF
  lcd_write(0x06, 0); // Auto-increment
  lcd_write(0x01, 0); // Clear
  HAL_Delay(5);

  HAL_DAC_Start(&hdac1, DAC1_CHANNEL_2);
  uint32_t contrast_val = 0; 
  HAL_DAC_SetValue(&hdac1, DAC_CHANNEL_2, DAC_ALIGN_12B_R, contrast_val);
}


//lcd_write()


void lcd_write(uint8_t val, uint8_t mode) {

  HAL_GPIO_WritePin(RS_GPIO_Port, RS_Pin, mode);
  uint8_t nibbles[2] = {val >> 4, val & 0x0F};
    
  for (int i = 0; i < 2; i++) {
    HAL_GPIO_WritePin(D4_GPIO_Port, D4_Pin, (nibbles[i] >> 0) & 1);
    HAL_GPIO_WritePin(D5_GPIO_Port, D5_Pin, (nibbles[i] >> 1) & 1);
    HAL_GPIO_WritePin(D6_GPIO_Port, D6_Pin, (nibbles[i] >> 2) & 1);
    HAL_GPIO_WritePin(D7_GPIO_Port, D7_Pin, (nibbles[i] >> 3) & 1);
    
    HAL_GPIO_WritePin(E_GPIO_Port, E_Pin, 1);
    HAL_Delay(1);
    HAL_GPIO_WritePin(E_GPIO_Port, E_Pin, 0);
    //HAL_Delay(1);
  }
}


//lcd_print()


void lcd_print(char *str) {
  int i = 0;
  while (i < strlen(str)) {
    lcd_write(str[i], 1);
    i++;
  }
}




void delete_arrow(uint8_t row, int placement){

    lcd_write(row + placement, 0);
    lcd_print("  ");
}

void set_arrow(uint8_t row, int placement){

    lcd_write(row + placement, 0);
    lcd_print("<-");
}






