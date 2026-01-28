/**
 *******************************************************************************
 * @file    mid_indicator.c
 * @brief   Implementation of indi module.
 *
 * @defgroup indi_group indi
 * @ingroup  layer_group
 *
 * @details This file implements the initialization and main process logic of
 *          the indi module. It provides the core functions for
 *          module operation, state management, and interaction with other
 *          layers.
 *
 * @version 1.0.0
 * @date    12/01/2026
 * @author  QuocUy
 *******************************************************************************
 */

 
/*==================================================================================================
 *                                      INCLUDE FILES
 ==================================================================================================*/
/**
 * @brief Include public and private headers.
 */
#include "mid_indicator.h"


/***************************************************************************************************
* Naming Conventions for INCLUDES:
* --------------------------------
* - Always include own header first
* - Group includes by layer: standard library -> driver -> middleware -> application
* - Use "" for project headers, <> for system headers
**************************************************************************************************/

/*==================================================================================================
 *                                      LOCAL DEFINES
 ==================================================================================================*/
/**
 * @brief Local constant definitions.
 */


/***************************************************************************************************
* Naming Conventions for LOCAL DEFINES:
* -------------------------------------
* - Private constants: K_<MODULE>_<NAME>_ with static scope
* - Use UPPER_SNAKE_CASE
* - Prefix with module name
**************************************************************************************************/

/*==================================================================================================
 *                                      LOCAL MACROS
 ==================================================================================================*/
/**
 * @brief Local macro definitions.
 */


/***************************************************************************************************
* Naming Conventions for LOCAL MACROS:
* ------------------------------------
* - Private macros: M_<MODULE>_<NAME>_()
* - Use for internal calculations only
**************************************************************************************************/

/*==================================================================================================
 *                                      LOCAL TYPEDEFS
 ==================================================================================================*/
/**
 * @brief Private data types and enumerations.
 */


/***************************************************************************************************
* Naming Conventions for LOCAL TYPEDEFS:
* --------------------------------------
* - Private types: <module>_<name>_priv_t
* - Use for internal state management
**************************************************************************************************/

/*==================================================================================================
 *                                   LOCAL FUNCTION PROTOTYPES
 ==================================================================================================*/
/**
 * @brief Static helper function prototypes.
 */
void indi_config(indicator_id_e id, gpio_id_e id_gpio, led_status_e status);

/***************************************************************************************************
* Naming Conventions for LOCAL FUNCTIONS:
* ---------------------------------------
* - Private functions: static <module>_<action>_<object>()
* - Always declare as static
* - Use lower_snake_case
* - Examples:
*   static void sensor_process_raw_data(sensor_inst_t *p_inst);
*   static bool sensor_validate_reading(uint16_t raw_value);
**************************************************************************************************/

/*==================================================================================================
 *                                        VARIABLES
 ==================================================================================================*/
/**
 * @brief Module-scope variables.
 */
led_obj_t led_inst[INDI_ID_MAX];

/***************************************************************************************************
* Naming Conventions for VARIABLES:
* ---------------------------------
* - Module-scope: static <type> <module>_<name>;
* - Global (extern in .h): <type> <module>_<name>;
* - Local: <type> <name>;
* - Use lower_snake_case
* - Always initialize at declaration when possible
* - Examples:
*   static sensor_inst_t sensor_inst = {0};
*   static uint32_t sensor_sample_count = 0U;
**************************************************************************************************/

/*==================================================================================================
 *                                    FUNCTION DEFINITIONS
 ==================================================================================================*/
/**
 * @brief   Initialize the indi module
 * @details Detailed description of initialization process
 * @return  void
 */
void indi_init(void)
{
    indi_config(INDI_ID_LED_1, GPIO_ID_LED_MCU_1, LED_BLINK_FAST);
    indi_config(INDI_ID_LED_2, GPIO_ID_LED_MCU_2, LED_BLINK_SLOW);
}

void indi_process(indicator_id_e id)
{
    switch (led_inst[id].status)
    {
    case LED_OFF:
        gpio_clear_pin(led_inst[id].id_gpio);
        break;
    
    case LED_ON:
        gpio_set_pin(led_inst[id].id_gpio);
        break;

    case LED_BLINK_SLOW:
        if (led_inst[id].blink_cnt.counter++ >= led_inst[id].blink_cnt.threshold) {
            led_inst[id].blink_cnt.counter = 0;
            gpio_toggle_pin(led_inst[id].id_gpio);
        }
        break;

    case LED_BLINK_FAST:
        if (led_inst[id].blink_cnt.counter++ >= led_inst[id].blink_cnt.threshold) {
            led_inst[id].blink_cnt.counter = 0;
            gpio_toggle_pin(led_inst[id].id_gpio);
        }
        break;

    default:
        break;
    }
}

void indi_update_stt(indicator_id_e id, led_status_e status)
{
    led_inst[id].status = status;

    if (status == LED_BLINK_SLOW)
    {
        led_inst[id].blink_cnt.threshold = BLINK_LED_SLOW_CYCLES_THRESHOLD; 
    } else if (status == LED_BLINK_FAST)
    {
        led_inst[id].blink_cnt.threshold = BLINK_LED_FAST_CYCLES_THRESHOLD; 
    }
}

/**
 * @brief   Function description
 * @param   parameter description
 * @return  return value description
 */


/***************************************************************************************************
* Function Implementation Guidelines:
* -----------------------------------
* - Document each function with Doxygen comments
* - Use lower_snake_case for function names
* - Keep functions focused on single responsibility
* - Validate input parameters at function entry
* - Use early returns for error conditions
* - Add comments for complex logic
* - Follow module naming convention: <module>_<action>_<object>()
**************************************************************************************************/

/*==================================================================================================
 *                               LOCAL FUNCTION DEFINITIONS
 ==================================================================================================*/
void indi_config(indicator_id_e id, gpio_id_e id_gpio, led_status_e status)
{
    led_inst[id].id_gpio           = id_gpio;
    led_inst[id].status            = status;
    led_inst[id].blink_cnt.counter = 0;

    if (status == LED_BLINK_SLOW)
    {
        led_inst[id].blink_cnt.threshold = BLINK_LED_SLOW_CYCLES_THRESHOLD; 
    } else if (status == LED_BLINK_FAST)
    {
        led_inst[id].blink_cnt.threshold = BLINK_LED_FAST_CYCLES_THRESHOLD; 
    }
}

/***************************************************************************************************
 * End of file
 **************************************************************************************************/
