/*
 * CFile1.c
 *
 * Created: 7/1/2020 3:45:29 PM
 *  Author: youngerr
 */ 

#include <avr/io.h>
#include "board.h"
#include "SPI.h"
#include "GPIO_Outputs.h"
#include <avr/pgmspace.h>
#include "OLED.h"


/* The initialization command codes for the OLED display (128x32 display). */
const  uint8_t OLED_Init_Commands[24] PROGMEM = 
   {0xAE, // Display is switched off 
   0xD5, 0x80, //Osc Freq 0b1000, Clock divide set to 1 (0xD4 might be needed)
   0xA8, (OLED_PIXEL_ROW_MAX-1), // Multiplex Ratio set to number of pixels rows
   0xD3, 0x00,  // Display offset set to 0
   0x40, // Display start address set to 0
   0x8D, 0x14, // Set charge pump, 0x14 Internal or 0x10 external
   0xA1, // Remap 127 to SEG0
   0xC8, // Remap scan from COMn to COM0
   0xDA, 0x02,  // Sequential COM pin, Disable COM left/right remap 
   0x81, 0x8F,  // Set the contrast (0 to 255), default 0x7F
   0xD9, 0xF1,  // Set precharge period Phase 1=1, Phase 2=15
   0xDB, 0x40,  // VCOM Vreg output level 0.9*Vcc
   0xA4, // Display will show display RAM content
   0xA6, // Normal display, 0xA7 for inverse display
   0xAF, // Display is switched on in normal mode
   0xFF}; // 0xFF is used to terminate the array of values

/* Refers to the character map file "OLED_Char_Map.c" */
extern const uint8_t OLED_ASCII[127][5];

/* Private Definitions and Function for the OLED control pins */
typedef enum {PIN_ON=0,PIN_OFF} oled_pin_state_t;
typedef enum {PIN_ACTIVE_LOW=0,PIN_ACTIVE_HIGH} oled_pin_polarity_t;

//*** Defines the OLED PIN object
typedef struct
{
    gpio_inst_t super;
    oled_pin_polarity_t oled_pin_polarity;
}oled_pin_t;

oled_pin_t oled_reset, oled_cmd, oled_cs;

void OLED_PIN_ctor(oled_pin_t * const me, volatile GPIO_output_t * _port_addr, 
                                  uint8_t _pin_mask, oled_pin_state_t _state,
                                  oled_pin_polarity_t _polarity);

void OLED_PIN_set_value(oled_pin_t * const me, oled_pin_state_t _state);



/**************************************************************
*   OLED_PIN_ctor (LED constructor)
*   Inputs: 
*    pointer to an OLED PIN instance
*    pointer to a GPIO port struct, 
*    pin_mask to select GPIO pin(s),
*    _state determines the initial state of the OLED PIN (PIN_ON or PIN_OFF)
*    _polarity determines OLED PIN polarity (PIN_ACTIVE_HIGH or PIN_ACTIVE_LOW)
*   Output: None
**************************************************************
*   Function: Sets the data for the LED instance
*             Switches the LED to its initial state
*             Enables the GPIO pin(s) as output(s)
*   Caution: Must use the defined constants: 
*            oled_pin_state_t: PIN_OFF or PIN_ON
*            oled_pin_polarity_t: PIN_ACTIVE_HIGH or PIN_ACTIVE_LOW
***************************************************************/
void OLED_PIN_ctor(oled_pin_t * const me, volatile GPIO_output_t * _port_addr, 
                                  uint8_t _pin_mask, oled_pin_state_t _state,
                                  oled_pin_polarity_t _polarity)
{
    GPIO_output_ctor(&me->super, _port_addr, _pin_mask, (_state^_polarity));
    me->oled_pin_polarity=_polarity;
}


/**************************************************************
*   OLED_PIN_set_value
*   Inputs: pointer to an OLED PIN instance
*           _state sets the state of the OLED PIN (PIN_ON or (PIN_OFF)
*   Output: None
**************************************************************
*   Function: Switches the OLED PIN to the specified state
*
*   Caution: Must use the defined constants: 
*            oled_pin_state_t: PIN_OFF or PIN_ON
***************************************************************/
void OLED_PIN_set_value(oled_pin_t * const me, oled_pin_state_t _state)
{
        GPIO_output_set_value(&me->super,((_state)^(me->oled_pin_polarity)));
}


/* Public Functions for OLED ASCII String Display */

/**************************************************************
*   OLED_init
*   Inputs: SPI_port connected to the OLED 
*   
*   Output: None
**************************************************************
*   Function: Performs all the steps needed to initialize and
*       clear the display, so it is ready to use.
* 
*   Caution: Assumes a 128x32 pixel OLED display
***************************************************************/									
void OLED_init(volatile SPI_t *OLED_port)
{
	uint16_t index;
	//uint8_t * commands_p;
	uint8_t command;
	OLED_PIN_ctor(&oled_reset, OLED_Reset_Port,OLED_Reset_Pin, PIN_ON, PIN_ACTIVE_LOW);
    OLED_PIN_ctor(&oled_cmd, OLED_CMD_Port,OLED_CMD_Pin, PIN_ON, PIN_ACTIVE_LOW);
    OLED_PIN_ctor(&oled_cs, OLED_SS_Port,OLED_SS_Pin, PIN_OFF, PIN_ACTIVE_LOW);
	// Reset
	//OLED_Reset_Co
    OLED_PIN_set_value(&oled_reset, PIN_ON); //OLED_Reset_Control(0);
	for(index=0;index<500;index++);
	OLED_PIN_set_value(&oled_reset, PIN_OFF); //OLED_Reset_Control(1);
	// loop to send initialization commands
	OLED_PIN_set_value(&oled_cmd, PIN_ON); // All SPI values send will be commands
	index=0;
	command=pgm_read_byte(&OLED_Init_Commands[index]);//*commands_p;
	
	while(command!=0xFF)
	{
		OLED_PIN_set_value(&oled_cs, PIN_ON);  //OLED_SS_Control(0);
		SPI_transmit(OLED_port, command);
		OLED_PIN_set_value(&oled_cs, PIN_OFF);  //OLED_SS_Control(1);
		index++;
		command=pgm_read_byte(&OLED_Init_Commands[index]);//*(commands_p+index);
	}
	// Clear Display by filling each line (page) with all 0x00's
	OLED_PIN_set_value(&oled_cs, PIN_ON); //OLED_SS_Control(0);
	SPI_transmit(OLED_port, 0x40);            //Set cursor to home
	OLED_PIN_set_value(&oled_cs, PIN_OFF); //OLED_SS_Control(1);
	OLED_clear_display(OLED_port);
	OLED_set_line(OLED_port,OLED_LINE_0);  //Set cursor at start of line 0
	
}

/******************************************************************************
*    The display is 128x32 pixel display.  The display memory layout is set to
*    look like four lines that are 8 pixels high.  A companion source code file
*    defines 5x7 pixel characters (OLED_Char_Map.c) that can be used display
*    ASCII characters on the four lines of the display. 
******************************************************************************/
/******************************************************************************
*    The following functions are used to position the cursor
*    The OLED_Set_Line_X functions are used to place the cursor
*    at the start of the specified line (page).  If only the line (page)
*    number is sent, then the cursor moves to that line, but does not
*    reset back to the start of the line (like a LF without a CR).
*
*    The OLED_Set_Cursor function can be used to place the cursor at any point
*      (in pixels) within a line (page).  The character width is 6 pixels.
*       Setting the cursor to position 0 is the same as a CR without a LF. 
*****************************************************************************/ 


/******************************************************************************
*          Sets the cursor to the start of a line in page mode 
*          defined values: OLED_LINE_0, OLED_LINE_1, OLED_LINE2, OLED_LINE_3
*****************************************************************************/
void OLED_set_line (volatile SPI_t *OLED_port, uint8_t line_number)
{
	// All SPI values send will be commands
    //OLED_CMD_Control(0);
	OLED_PIN_set_value(&oled_cmd, PIN_ON);   
	//Sets to line 0 (page 0)
	OLED_PIN_set_value(&oled_cs, PIN_ON); //OLED_SS_Control(0);
	SPI_transmit(OLED_port, line_number);  // Page 0
	OLED_PIN_set_value(&oled_cs, PIN_OFF); //OLED_SS_Control(1);
	//Sets the cursor address to 0x00 (start of line (page))  
	OLED_PIN_set_value(&oled_cs, PIN_ON); //OLED_SS_Control(0);
	SPI_transmit(OLED_port, 0x00);// least significant nibble of cursor address
	OLED_PIN_set_value(&oled_cs, PIN_OFF); //OLED_SS_Control(1);
	OLED_PIN_set_value(&oled_cs, PIN_ON); //OLED_SS_Control(0);
	SPI_transmit(OLED_port, 0x10);// most significant nibble of cursor address
	OLED_PIN_set_value(&oled_cs, PIN_OFF);//OLED_SS_Control(1);
}

/******************************************************************************
*     Sets the cursor to the specified position (0 to 127) in a page (line).
*****************************************************************************/
void OLED_set_cursor (volatile SPI_t *OLED_port, uint8_t position)
{
	uint8_t temp8;
    if(position<OLED_PIXEL_COL_MAX)
    {
	  // All SPI values send will be commands
      OLED_PIN_set_value(&oled_cmd, PIN_ON); //OLED_CMD_Control(0);  
	  temp8=(position&0x0F);
	  OLED_PIN_set_value(&oled_cs, PIN_ON); //OLED_SS_Control(0);
      // least significant nibble of cursor address
	  temp8=SPI_transmit(OLED_port, (0x00|temp8));    
	  OLED_PIN_set_value(&oled_cs, PIN_OFF); //OLED_SS_Control(1);
	  temp8=(position>>4);
	  OLED_PIN_set_value(&oled_cs, PIN_ON); //OLED_SS_Control(0);
      // most significant nibble of cursor address
	  temp8=SPI_transmit(OLED_port, (0x10|temp8));    
	  OLED_PIN_set_value(&oled_cs, PIN_OFF); //OLED_SS_Control(1);
    }
}

/******************************************************************************
*  Sends one ASCII character to the OLED display connected to the specified SPI
*  The pixels for a character are defined in the file "OLED_Char_Map.c"
*  A '1' is on, a '0' is off.  The pixels are numbered, msb bottom to lsb top.
*  The character map defines 5x7 characters to leave a space at the top 
* (lsb is '0').
*  One column of pixels is placed after the character for spacing. 
******************************************************************************/

void OLED_send_char (volatile SPI_t *OLED_port, char ASCII_input)
{
	uint8_t output;
	uint8_t index, i;
	index=(ASCII_input);
	OLED_PIN_set_value(&oled_cmd, PIN_OFF); //OLED_CMD_Control(1);  // Send Data
	for(i=0;i<5;i++)
	{
		output=pgm_read_byte(&OLED_ASCII[index][i]);
		OLED_PIN_set_value(&oled_cs, PIN_ON); //OLED_SS_Control(0);
		SPI_transmit(OLED_port, output);  // Write pixels
		OLED_PIN_set_value(&oled_cs, PIN_OFF); //OLED_SS_Control(1);
	}
	OLED_PIN_set_value(&oled_cs, PIN_ON); //OLED_SS_Control(0);
	SPI_transmit(OLED_port, 0x00); // One row of pixels following character
	OLED_PIN_set_value(&oled_cs, PIN_OFF); //OLED_SS_Control(1);
}

/*****************************************************************************
*        Clears the specified line of the display.  Use the defined values,
*        OLED_LINE_0, OLED_LINE_1, OLED_LINE2, OLED_LINE_3
*****************************************************************************/
void OLED_clear_line(volatile SPI_t *OLED_port, uint8_t line_number)
{
	uint8_t index;
	OLED_set_line(OLED_port,line_number);
	OLED_PIN_set_value(&oled_cmd, PIN_OFF);//OLED_CMD_Control(1);  // Write data
	for(index=0;index<OLED_PIXEL_COL_MAX;index++)
	{
		OLED_PIN_set_value(&oled_cs, PIN_ON); //OLED_SS_Control(0);
		SPI_transmit(OLED_port, 0x00);
		OLED_PIN_set_value(&oled_cs, PIN_OFF); //OLED_SS_Control(1);
	}
}

/*****************************************************************************
*         Clears all four lines of the display.
*****************************************************************************/
void OLED_clear_display(volatile SPI_t *OLED_port)
{
	OLED_clear_line(OLED_port,OLED_LINE_0); 
	OLED_clear_line(OLED_port,OLED_LINE_1);
	OLED_clear_line(OLED_port,OLED_LINE_2);
	OLED_clear_line(OLED_port,OLED_LINE_3);
}

/******************************************************************************
*  Transmits a string of characters to the OLED display using the 
*  OLED_Send_Char function.  The SPI port for the OLED display must be 
*  specified as a volatile pointer.  If the number of bytes to print is 0, 
*  then the string is printed until a NULL is found,
*  otherwise the specified number of bytes is printed.
*****************************************************************************/ 
void OLED_transmit_string(volatile SPI_t *OLED_port,
                          char string_name[], 
                          uint8_t num_bytes)
{
	int8_t temp8,index;
	if(num_bytes==0)
	{
		index=0;
		temp8=string_name[index];
		while ((temp8!=0)&&(index<OLED_TEXT_COL_MAX))
		{
			if((temp8>15)&&(temp8<128))  // ignores control characters
			{
			    OLED_send_char(OLED_port, temp8);
			}
			index++;
			temp8=string_name[index];
		}
	}
	else
	{
		if(num_bytes>OLED_TEXT_COL_MAX)
        {
            num_bytes=OLED_TEXT_COL_MAX;
        }
        for(index=0;index<num_bytes;index++)
		{
			temp8=string_name[index];
			if((temp8>15)&&(temp8<128))  // ignores control characters
			{
				OLED_send_char(OLED_port, temp8);
			}
			
		}
	}
}
	
	
	