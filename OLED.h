/*
 * OLED.h
 *
 * Created: 7/1/2020 4:30:27 PM
 *  Author: youngerr
 */ 


#ifndef OLED_H_
#define OLED_H_

/*****************************************************************
 *   Description:  The OLED functions provide the ability to send 
 *   ASCII strings to an OLED display.  The size of the OLED display
 *   in pixels is defined by OLED_PIXEL_COL_MAX and OLED_PIXEL_ROW_MAX
 *   There is a companion Character Map file that define 8x5 bit 
 *   character for the ASCII characters.
 ******************************************************************/

#define OLED_PIXEL_COL_MAX (128)
#define OLED_PIXEL_ROW_MAX (32)
#define OLED_TEXT_COL_MAX (OLED_PIXEL_COL_MAX/6)
#define OLED_TEXT_ROW_MAX (OLED_PIXEL_ROW_MAX/8)

/********************************************************************
 *   Requirements:  The OLED functions require a pointer to a struct
 *   overlay of the SPI SFR's defined as SPI_t.
 *   The OLED functions call an SPI_transmit function with prototype:
 *   uint8_t SPI_transmit(volatile SPI_t *SPI_addr, uint8_t data_input);
 *   where: *SPI_addr is a pointer to SPI struct overlay and
 *   data_input is the data to send. 
 * 
 *   The SPI port must be initialized first with a maximum SPI Clock
 *   frequency 25MHz and CPOL=0 and CPHA=0
 *********************************************************************
 * The following definitions are needed in the board support file:
 *
 * #define OLED_SPI_Port   (SPI0)  // Defines which SPI port is used
 * #define OLED_SS_Port    (PB)  // Defines the GPIO Port for OLED Slave Select
 * #define OLED_SS_Pin     (1<<0) // Defines the GPIO Pin for OLED Slave Select
 * #define OLED_Reset_Port (PD)  // Defines the GPIO Port for OLED Reset
 * #define OLED_Reset_Pin  (1<<7) // Defines the GPIO Pin for OLED Reset
 * #define OLED_CMD_Port   (PA)  // Defines the GPIO Port for OLED Slave Select
 * #define OLED_CMD_Pin    (1<<6) // Defines the GPIO Pin for OLED Slave Select
 *    
 * The values given are for the ATMEGA324PB with OLED connected to EXT4
 ********************************************************************/

/******* OLED Line Number Definitions ******/
#define OLED_LINE_0 (0xB0)
#define OLED_LINE_1 (0xB1)
#define OLED_LINE_2 (0xB2)
#define OLED_LINE_3 (0xB3)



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
void OLED_init(volatile SPI_t *OLED_port);

/*****************************************************************************
*   The display is 128x32 pixel display.  The display memory layout is set to
*   look like four lines that are 8 pixels high.  A companion source code file
*   defines 5x7 pixel characters (OLED_Char_Map.c) that can be used display
*   ASCII characters on the four lines of the display.
*****************************************************************************/
/******************************************************************************
*      The following functions are used to position the cursor
*      The OLED_Set_Line_X functions are used to place the cursor
*      at the start of the specified line (page).  If only the line (page)
*      number is sent, then the cursor moves to that line, but does not
*      reset back to the start of the line (like a LF without a CR).
*
*     The OLED_Set_Cursor function can be used to place the cursor at any point
*     (in pixels) within a line (page).  The character width is 6 pixels.
*     Setting the cursor to position 0 is the same as a CR without a LF.
*****************************************************************************/


/******************************************************************************
*     Sets the cursor to the start of a line in page mode
*     defined values: OLED_LINE_0, OLED_LINE_1, OLED_LINE2, OLED_LINE_3
******************************************************************************/
void OLED_set_line (volatile SPI_t *OLED_port, uint8_t line_number);

/******************************************************************************
*      Sets the cursor to the specified position (0 to 127) in a page (line).
*****************************************************************************/
void OLED_set_cursor (volatile SPI_t *OLED_port, uint8_t position);

/******************************************************************************
*  Sends one ASCII character to the OLED display connected to the specified SPI
*  The pixels for a character are defined in the file "OLED_Char_Map.c"
*  A '1' is on, a '0' is off.  The pixels are numbered, msb bottom to lsb top.
*  The character map defines 5x7 characters to leave a space at the top 
*  (lsb is '0').
*  One column of pixels is placed after the character for spacing.
******************************************************************************/
void OLED_send_char (volatile SPI_t *OLED_port, char ASCII_input);

/*****************************************************************************
*        Clears the specified line of the display.  Use the defined values,
*        OLED_LINE_0, OLED_LINE_1, OLED_LINE2, OLED_LINE_3
*****************************************************************************/
void OLED_clear_line(volatile SPI_t *OLED_port, uint8_t line_number);

/******************************************************************************
*         Clears all four lines of the display.
******************************************************************************/
void OLED_clear_display(volatile SPI_t *OLED_port);

/******************************************************************************
*   Transmits a string of characters to the OLED display using the 
*   OLED_Send_Char function.  The SPI port for the OLED display must be 
*   specified as a volatile pointer.  If the number of bytes to print is 0, 
*   then the string is printed until a NULL is found, otherwise the specified 
*   number of bytes is printed.
******************************************************************************/
void OLED_transmit_string(volatile SPI_t *OLED_port, 
                          char string_name[], 
                          uint8_t num_bytes);


#endif /* OLED_H_ */