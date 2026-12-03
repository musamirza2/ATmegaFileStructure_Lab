#ifndef _Long_Serial_In_H
#define _Long_Serial_In_H


// ASCII characters
#define space (0x20)
#define CR (0x0D)
#define LF (0x0A)
#define BS (0x08)
#define DEL (0x7F)



// ------ Public function prototypes -------------------------------
/***********************************************************************
DESC:    Waits for user input of a 32-bit integer as ASCII characters
         received through the specified UART port.
         This code will block code execution until enter is pressed. 
        
INPUT: volatile UART_t * UART_addr - pointer to UART peripheral
RETURNS: unsigned long (32-bit value)
CAUTION: UART must be initialized first
************************************************************************/


uint32_t long_serial_input(volatile UART_t * UART_addr);


#endif