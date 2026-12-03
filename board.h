/*
 * board.h
 *
 * Created: 9/4/2020 11:57:19 AM
 *  Author: youngerr
 */ 



// Microcontroller: ATMEGA324PB
#ifndef BOARD_H_
#define BOARD_H_

#include "peripherals.h"
#include "LEDS.h"
#include "OLED.h"

#define F_CPU (16000000UL)
#define F_DIV (1)
#define OSC_DIV (1)


/* LEDS */
#define LED0_PORT (PC)
#define LED0_PIN (1<<7)
/* Assumes the OLED board is connected to Connector EXT4 */
#define LED1_PORT (PB)
#define LED1_PIN (1<<3)
#define LED2_PORT (PE)
#define LED2_PIN (1<<4)
#define LED3_PORT (PA)
#define LED3_PIN (1<<7)
#define LED4_PORT (PD)
#define LED4_PIN (1<<5)

extern led_inst_t led0, led1, led2, led3, led4;

/* SPI pins */
/* SPI pins */
#define SPI0_SS_PORT (PB)
#define SPI0_SS_PIN (1<<4)
#define SPI0_MOSI_PORT (PB)
#define SPI0_MOSI_PIN (1<<5)
#define SPI0_MISO_PORT (PB)
#define SPI0_MISO_PIN (1<<6)
#define SPI0_SCK_PORT (PB)
#define SPI0_SCK_PIN (1<<7)

#define SPI1_SS_PORT (PD)
#define SPI1_SS_PIN (1<<6)
#define SPI1_MOSI_PORT (PE)
#define SPI1_MOSI_PIN (1<<3)
#define SPI1_MISO_PORT (PE)
#define SPI1_MISO_PIN (1<<2)
#define SPI1_SCK_PORT (PD)
#define SPI1_SCK_PIN (1<<7)

/****** SD Card IO Definitions ******/
#define SD_CS_Port (PB)
#define SD_CS_Pin  (1<<4)



/* OLED pins */
/****** OLED IO Definitions *******/
#define OLED_SPI_Port (SPI0)  // Defines which SPI port is used for SD Card communication
#define OLED_SS_Port (PB)  // Defines the GPIO Port for OLED Slave Select
#define OLED_SS_Pin (1<<0) // Defines the GPIO Pin for OLED Slave Select
#define OLED_Reset_Port (PD)  // Defines the GPIO Port for OLED Reset
#define OLED_Reset_Pin (1<<7) // Defines the GPIO Pin for OLED Reset
#define OLED_CMD_Port (PA)  // Defines the GPIO Port for OLED Slave Select
#define OLED_CMD_Pin (1<<6) // Defines the GPIO Pin for OLED Slave Select


#endif /* BOARD_H_ */