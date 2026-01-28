/**
 *******************************************************************************
 * @file    mid_peripherals.c
 * @brief   Implementation of peri module.
 *
 * @defgroup peri_group peri
 * @ingroup  layer_group
 *
 * @details This file implements the initialization and main process logic of
 *          the peri module. It provides the core functions for
 *          module operation, state management, and interaction with other
 *          layers.
 *
 * @version 1.0.0
 * @date    17/01/2026
 * @author  QuocUy
 *******************************************************************************
 */

 
/*==================================================================================================
 *                                      INCLUDE FILES
 ==================================================================================================*/
/**
 * @brief Include public and private headers.
 */
#include "mid_peripherals.h"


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
static void peri_config_locker(locker_id_e id, gpio_id_e id_gpio_open, gpio_id_e id_gpio_stt);
static void peri_config_fan(fan_id_e id, pwm_id_e id_pwm);
static void peri_config_relay(relay_id_e id, gpio_id_e id_gpio);
static void peri_config_doorlight(door_light_id_e id, gpio_id_e id_gpio_red, gpio_id_e id_gpio_green);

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
peri_inst_t peri_inst;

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
 * @brief   Initialize the peri module
 * @details Detailed description of initialization process
 * @return  void
 */
void peri_init(void)
{
    // Configure all lockers
    peri_config_locker(LOCKER_ID_1, GPIO_ID_RL_LOCKER_1, GPIO_ID_LOCK_STATUS_1);
    peri_config_locker(LOCKER_ID_2, GPIO_ID_RL_LOCKER_2, GPIO_ID_LOCK_STATUS_2);
    peri_config_locker(LOCKER_ID_3, GPIO_ID_RL_LOCKER_3, GPIO_ID_LOCK_STATUS_3);
    peri_config_locker(LOCKER_ID_4, GPIO_ID_RL_LOCKER_4, GPIO_ID_LOCK_STATUS_4);
    
    // Configure all fans
    peri_config_fan(FAN_ID_1, PWM_ID_FAN_1);
    peri_config_fan(FAN_ID_2, PWM_ID_FAN_2);
    peri_config_fan(FAN_ID_3, PWM_ID_FAN_3);
    peri_config_fan(FAN_ID_4, PWM_ID_FAN_4);
    
    // Configure all relays
    peri_config_relay(RELAY_ID_CHG_1, GPIO_ID_RL_CHG_1);
    peri_config_relay(RELAY_ID_CHG_2, GPIO_ID_RL_CHG_2);
    peri_config_relay(RELAY_ID_CHG_3, GPIO_ID_RL_CHG_3);
    peri_config_relay(RELAY_ID_CHG_4, GPIO_ID_RL_CHG_4);
    
    // Configure all door lights
    peri_config_doorlight(DOOR_LIGHT_ID_1, GPIO_ID_LED_1_R, GPIO_ID_LED_1_G);
    peri_config_doorlight(DOOR_LIGHT_ID_2, GPIO_ID_LED_2_R, GPIO_ID_LED_2_G);
    peri_config_doorlight(DOOR_LIGHT_ID_3, GPIO_ID_LED_3_R, GPIO_ID_LED_3_G);
    peri_config_doorlight(DOOR_LIGHT_ID_4, GPIO_ID_LED_4_R, GPIO_ID_LED_4_G);
}

void peri_open_locker(locker_id_e id)
{
    gpio_set_pin(peri_inst.locker[id].id_gpio_open);
}

void peri_get_locker_stt(locker_id_e id)
{
    peri_inst.locker[id].stt = gpio_read_pin(peri_inst.locker[id].id_gpio_stt);
}

void peri_update_fan_speed(fan_id_e id, fan_speed_level_e speed_lvl)
{
    pwm_set_duty(peri_inst.fan[id].id_pwm, speed_lvl);
}

void peri_turn_on_relay(relay_id_e id)
{
    gpio_set_pin(peri_inst.relay[id].id_gpio);
}

void peri_turn_off_relay(relay_id_e id)
{
    gpio_clear_pin(peri_inst.relay[id].id_gpio);
}

void peri_turn_on_red_doorlight(door_light_id_e id)
{
    gpio_clear_pin(peri_inst.door_light[id].id_gpio_green);
    gpio_set_pin(peri_inst.door_light[id].id_gpio_red);
}

void peri_turn_on_green_doorlight(door_light_id_e id)
{
    gpio_clear_pin(peri_inst.door_light[id].id_gpio_red);
    gpio_set_pin(peri_inst.door_light[id].id_gpio_green);
}

void peri_turn_off_doorlight(door_light_id_e id)
{
    gpio_clear_pin(peri_inst.door_light[id].id_gpio_green);
    gpio_clear_pin(peri_inst.door_light[id].id_gpio_red);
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
/**
 * @brief   Configure a locker peripheral
 * @param   id - Locker ID
 * @param   id_gpio_open - GPIO ID for open control
 * @param   id_gpio_stt - GPIO ID for status reading
 * @return  void
 */
static void peri_config_locker(locker_id_e id, gpio_id_e id_gpio_open, gpio_id_e id_gpio_stt)
{
    if (id < LOCKER_ID_MAX) {
        peri_inst.locker[id].id           = id;
        peri_inst.locker[id].id_gpio_open = id_gpio_open;
        peri_inst.locker[id].id_gpio_stt  = id_gpio_stt;
    }
}

/**
 * @brief   Configure a fan peripheral
 * @param   id - Fan ID
 * @param   id_pwm - PWM channel ID for speed control
 * @return  void
 */
static void peri_config_fan(fan_id_e id, pwm_id_e id_pwm)
{
    if (id < FAN_ID_MAX) {
        peri_inst.fan[id].id      = id;
        peri_inst.fan[id].id_pwm  = id_pwm;
        peri_inst.fan[id].spd_lvl = FAN_SPD_ZERO;
    }
}

/**
 * @brief   Configure a relay peripheral
 * @param   id - Relay ID
 * @param   id_gpio - GPIO ID for relay control
 * @return  void
 */
static void peri_config_relay(relay_id_e id, gpio_id_e id_gpio)
{
    if (id < RELAY_ID_MAX) {
        peri_inst.relay[id].id      = id;
        peri_inst.relay[id].id_gpio = id_gpio;
    }
}

/**
 * @brief   Configure a door light peripheral
 * @param   id - Door light ID
 * @param   id_gpio_red - GPIO ID for red LED
 * @param   id_gpio_green - GPIO ID for green LED
 * @return  void
 */
static void peri_config_doorlight(door_light_id_e id, gpio_id_e id_gpio_red, gpio_id_e id_gpio_green)
{
    if (id < DOOR_LIGHT_ID_MAX) {
        peri_inst.door_light[id].id            = id;
        peri_inst.door_light[id].id_gpio_red   = id_gpio_red;
        peri_inst.door_light[id].id_gpio_green = id_gpio_green;
    }
}
/***************************************************************************************************
 * End of file
 **************************************************************************************************/
