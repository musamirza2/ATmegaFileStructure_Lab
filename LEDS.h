/*
 * LEDS.h
 *
 * Created: 6/30/2020 11:42:34 AM
 *  Author: youngerr
 */ 


#ifndef _LEDS_H_
#define _LEDS_H_

#include "GPIO_Outputs.h"


typedef enum {LED_ON=0,LED_OFF} led_state_t;
typedef enum {ACTIVE_LOW=0,ACTIVE_HIGH} led_polarity_t;

//*** Defines the LED object
typedef struct
{
    gpio_inst_t super;
    led_polarity_t led_polarity;
}led_inst_t;

/**************************************************************
*   LED_ctor (LED constructor)
*   Inputs: pointer to an LED instance
*           pointer to a GPIO port struct, 
*           pin_mask to select GPIO pin(s),
*           _state determines the initial state of the LED (LED_ON or LED_OFF)
*           _polarity determines LED polarity (ACTIVE_HIGH or ACTIVE_LOW)
*   Output: None
**************************************************************
*   Function: Sets the data for the LED instance
*             Switches the LED to its initial state
*             Enables the GPIO pin(s) as output(s)
*   Caution: Must use the defined constants: 
*            led_state_t: LED_OFF or LED_ON
*            led_polarity_t: ACTIVE_HIGH or ACTIVE_LOW
***************************************************************/

void LED_ctor(led_inst_t * const me, volatile GPIO_output_t * _port_addr, 
                                  uint8_t _pin_mask, led_state_t _state,
                                  led_polarity_t _polarity);


/**************************************************************
*   LED_set_value
*   Inputs: pointer to an LED instance
*           _state sets the state of the LED (LED_ON or LED_OFF)
*   Output: None
**************************************************************
*   Function: Switches the LED to the specified state
*
*   Caution: Must use the defined constants: 
*            led_state_t: LED_OFF or LED_ON
***************************************************************/
void LED_set_value(led_inst_t * const me, led_state_t _state);


/**************************************************************
*   LED_get_value
*   Inputs: pointer to an LED instance
*   Output: Current state of the LED (LED_OFF or LED_ON)
**************************************************************
*   Function: Reads the state for the LED instance
*             
*   Caution: Returns the defined constants: 
*            led_state_t: LED_OFF or LED_ON
***************************************************************/
led_state_t LED_get_value(led_inst_t * const me);


/**************************************************************
*   LED_toggle_value
*   Inputs: pointer to an LED instance
*        
*   Output: None
**************************************************************
*   Function: Toggles the current state to the opposite state
*
*   Caution: None
*      
***************************************************************/
void LED_toggle_value(led_inst_t * const me);





#endif /* _LEDS_H_ */