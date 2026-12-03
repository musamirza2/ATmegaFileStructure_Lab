/*
 * SD Card Example.c
 *
 * Created: 8/21/2020 5:26:08 PM
 * Author : Roger Younger
 */ 

/***********************************************************************************
*   This application initializes LEDs, UART1, and SPI0.  The SPI is used to
*   initialize and communicate with an SD Card.  The user can enter a block
*  mnumber of the SD Card and the contents will be printed using UART1. 
*
************************************************************************************/

#include "peripherals.h"
#include "board.h"
#include <util/delay.h>
#include "LEDS.h"
#include "UART.h"
#include "UART_Print.h"
#include "print_memory.h"
#include "Long_Serial_In.h"
#include "SPI.h"
#include "SDCard.h"
#include "OLED.h"
#include <avr/pgmspace.h>
#include <stdio.h>

const char SD_Header[28] PROGMEM = {"SD Initialization Program\n\r\0"};
const char LSI_Prompt[16] PROGMEM = {"Enter block #: "};
const char Complete[9] PROGMEM = {"  OK!\n\r\0"};
const char High_Cap[15] PROGMEM = {"High Capacity\0"};
const char Stnd_Cap[19] PROGMEM = {"Standard Capacity\0"};

uint8_t buffer1_g[512];
uint8_t buffer2_g[512];


int main(void)
{
    //uint8_t input,status,SD_type;
    uint32_t temp32;
    char *buffer;
	// Initialize the LED outputs
    LED_ctor(&led0, LED0_PORT, LED0_PIN, LED_OFF, ACTIVE_LOW);
    LED_ctor(&led1, LED1_PORT, LED1_PIN, LED_OFF, ACTIVE_LOW);
    LED_ctor(&led2, LED2_PORT, LED2_PIN, LED_OFF, ACTIVE_LOW);
    LED_ctor(&led3, LED3_PORT, LED3_PIN, LED_OFF, ACTIVE_LOW);
    LED_ctor(&led4, LED4_PORT, LED4_PIN, LED_OFF, ACTIVE_LOW);
   
    UART_init(UART1,9600);
    
    buffer=export_print_buffer();
    
    
    copy_string_to_buffer(SD_Header,buffer,0);
    UART_transmit_string(UART1,buffer,0);
    
    LED_set_value(&led4, LED_ON);
	_delay_ms(200);
	LED_set_value(&led4, LED_OFF);
    //*** SPI initialization for SD Card initialization (400KHz max)
	SPI_master_init(SPI0, 400000);
    //*** OLED initialization
    OLED_init(SPI0);
    OLED_transmit_string(SPI0,buffer,7);
    //*** SD Card initialization
    sd_card_error_t sd_error;
    sd_error=SD_Card_Init();
    if(sd_no_errors!=sd_error)
    {
        Print_Error(sd_error);
        while(1)
        {
            LED_set_value(&led4, LED_ON);
	        _delay_ms(50);
	        LED_set_value(&led4, LED_OFF);
            _delay_ms(50);
        }
    }
    else
    {
        copy_string_to_buffer(Complete,buffer,0);
        OLED_transmit_string(SPI0,buffer,0);
        OLED_set_line (SPI0, OLED_LINE_1);
        uint8_t sd_type;
        sd_type=Return_SD_Card_Type();
        if(High_Capacity==sd_type)
        {
           copy_string_to_buffer(High_Cap,buffer,0);
           OLED_transmit_string(SPI0,buffer,0); 
        }
        else
        {
            copy_string_to_buffer(Stnd_Cap,buffer,0);
            OLED_transmit_string(SPI0,buffer,0);
        }
    }
    //*** SPI initialization for SD Card communication (25MHHz max)
	SPI_master_init(SPI0, 25000000);
    
    while (1) 
    {
		copy_string_to_buffer(LSI_Prompt,buffer,0);
		UART_transmit_string(print_port,buffer,0);
		temp32=long_serial_input(print_port);
		sprintf(buffer," %lu \n\r",temp32);
		UART_transmit_string(print_port,buffer,0);
		LED_set_value(&led0, LED_ON);
		SD_Card_CS_set_value(&sd_cs, CS_ACTIVE);
		Send_Command(CMD17,temp32);
		Read_Block(512,buffer1_g);
		LED_set_value(&led0, LED_OFF);
		SD_Card_CS_set_value(&sd_cs, CS_INACTIVE);
		print_memory(buffer1_g,512);  

        
        
	
    }
}






