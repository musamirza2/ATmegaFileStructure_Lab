/*
 * GPIO_Outputs.h
 *
 * Created: 6/30/2020 11:42:34 AM
 *  Author: youngerr
 */ 


#ifndef _GPIO_OUTPUTS_H_
#define _GPIO_OUTPUTS_H_

#include "board.h"

typedef enum {GPIO_CLEAR=0,GPIO_SET} GPIO_PIN_STATE_t;

typedef struct
{
    volatile GPIO_output_t * port_addr;
    uint8_t pin_mask;
}gpio_inst_t;

/**************************************************************
*   GPIO_output_ctor
*   Inputs: pointer to a GPIO object (gpio_inst_t)
*           pointer to a GPIO port struct,
*           pin_mask to select GPIO pin(s)
*           initial state of the GPIO pin GPIO_CLEAR, or GPIO_SET
*   Output: None
**************************************************************
*   Function: Pin set to be an output by setting that bit in the DDR
*
*   Caution: Odd naming due to multiple versions of similar functions
***************************************************************/

void GPIO_output_ctor(gpio_inst_t * const me, volatile GPIO_output_t * _port_addr, uint8_t _pin_mask, GPIO_PIN_STATE_t _state);


/**************************************************************
*   GPIO_output_set_value
*   Inputs: pointer to a GPIO object
*           state of the GPIO pin GPIO_CLEAR, or GPIO_SET
*   Output: None
**************************************************************
*   Function: Sets or clears a GPIO pin based on input value
*             Port and pin_mask stored in the object data
*   Caution: Can change any PORT reg. bit, not just outputs
***************************************************************/

static inline void GPIO_output_set_value(gpio_inst_t * const me, GPIO_PIN_STATE_t _state)
{
    if(GPIO_CLEAR==_state)
    {
       (me->port_addr->GPIO_PORT)&=(~(me->pin_mask));    // Clear pin on PORTx to make '0' 
    }
    else
    {
       (me->port_addr->GPIO_PORT)|=(me->pin_mask);    // Set pin on PORTx to make '1' 
    }
}

/**************************************************************
*   GPIO_output_get_value
*   Inputs: pointer to a GPIO object
*
*   Output: state of GPIO pin, GPIO_SET or GPIO_CLEAR 
**************************************************************
*   Function: Reads a GPIO pin and returns GPIO_SET or GPIO_CLEAR
*             Port and pin_mask stored in the object data
*  Caution: Expects to read only one GPIO pin, but no restriction on pin mask
***************************************************************/

static inline GPIO_PIN_STATE_t GPIO_output_get_value(gpio_inst_t * const me)
{
    uint8_t temp8;
    GPIO_PIN_STATE_t return_value=GPIO_CLEAR;
    temp8=(me->port_addr->GPIO_PIN)&(me->pin_mask);
    if(0!=temp8)
    {
        return_value=GPIO_SET;
    }
    return return_value;
}

/**************************************************************
*   GPIO_output_toggle_in
*   Inputs: pointer to a GPIO object
*           
*   Output: None
**************************************************************
*   Function: Changes the state of a GPIO pin
*             Port and pin_mask stored in the object data
*   Caution: Can change any PORT reg. bit, not just outputs
***************************************************************/

static inline void GPIO_output_toggle_value(gpio_inst_t * const me)
{
    (me->port_addr->GPIO_PORT)^=(me->pin_mask);   
}



#endif /* _GPIO_OUTPUTS_H_ */