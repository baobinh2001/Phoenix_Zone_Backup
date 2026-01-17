/**
 *******************************************************************************
 * @file    mid_peripherals.h
 * @brief   Header file for peri module.
 *
 * @defgroup peri_group peri
 * @ingroup  layer_group
 * @brief    Brief description of this module.
 * 
 * @details Detailed description if needed.
 *
 * @version 1.0.0
 * @date    17/01/2026
 * @author  QuocUy
 * @{
 *******************************************************************************
 */

#ifndef MID_PERIPHERALS_H_
#define MID_PERIPHERALS_H_

/*==================================================================================================
 *                                        INCLUDES
 ==================================================================================================*/
/**
 * @brief Include required header files.
 */
#include "drv_gpio.h"
#include "drv_pwm.h"

#include "mid_config.h"

/***************************************************************************************************
* Naming Conventions for INCLUDES:
* --------------------------------
* - Use format: <layer>_<module>_<role>.h (e.g. drv_spi_core.h, mid_comm_handler.h)
* - Layer: drv (driver), mid (middleware), app (application), util (utility), test (test)
* - Include only headers necessary for declarations in this file to minimize dependencies.
**************************************************************************************************/

/*==================================================================================================
 *                                        DEFINES
 ==================================================================================================*/
/**
 * @brief Public constant definitions.
 */


/***************************************************************************************************
* Naming Conventions for DEFINES:
* ------------------------------
* - Constants: K_<MODULE>_<NAME>_ (e.g. K_SENSOR_MAX_TEMP_)
* - Expressions: M_<MODULE>_<NAME>_ (e.g. M_SENSOR_MAX_SIZE_)
* - Use UPPER_SNAKE_CASE for all macro names
* - Prefix macros with module name to avoid conflicts
**************************************************************************************************/

/*==================================================================================================
 *                                        MACROS
 ==================================================================================================*/
/**
 * @brief Public macro definitions.
 */


/***************************************************************************************************
* Naming Conventions for MACROS:
* ------------------------------
* - Function-like macros: M_<MODULE>_<ACTION>_() (e.g. M_SENSOR_READ_TEMP_(), M_MATH_MAX_())
* - Conditional macros: M_<MODULE>_<CONDITION>_() (e.g. M_UTIL_IS_VALID_(), M_COMM_CHECK_CRC_())
* - Multi-statement macros: Use do-while(0) pattern for safety
* - Use UPPER_SNAKE_CASE for all macro names
* - Prefix macros with module name to avoid conflicts
* - Examples:
*   #define M_SENSOR_CONVERT_TO_CELSIUS_(raw) ((raw * 3.3 / 4096 - 0.5) * 100)
*   #define M_UTIL_CLAMP_(val, min, max) ((val) < (min) ? (min) : ((val) > (max) ? (max) : (val)))
**************************************************************************************************/

/*==================================================================================================
 *                                   TYPE DEFINITIONS
 ==================================================================================================*/
/**
 * @brief Public data types and enumerations for peri.
 */
typedef enum {
    FAN_SPD_ZERO       = 0,         // In 100% duty
    FAN_SPD_SLOW       = 25,        // In 100% duty
    FAN_SPD_FAST       = 50,        // In 100% duty
    FAN_SPD_ULTRA_FAST = 100        // In 100% duty
} fan_speed_level_e;

typedef enum {
    LCK_STT_OPEN       = 0,         
    LCK_STT_CLOSE      = 1
} locker_stt_e;

typedef struct {
    locker_id_e     id;
    gpio_id_e       id_gpio_open;
    gpio_id_e       id_gpio_stt;
    locker_stt_e    stt;
} locker_obj_t;

typedef struct {
    fan_id_e            id;
    pwm_id_e            id_pwm;
    fan_speed_level_e   spd_lvl;
} fan_obj_t;

typedef struct {
    relay_id_e          id;
    gpio_id_e           id_gpio;
} relay_obj_t;

typedef struct {
    door_light_id_e     id;
    gpio_id_e           id_gpio_red;
    gpio_id_e           id_gpio_green;
} door_light_obj_t;

typedef struct {
    locker_obj_t     locker[LOCKER_ID_MAX];
    fan_obj_t        fan[FAN_ID_MAX];
    relay_obj_t      relay[RELAY_ID_MAX];
    door_light_obj_t door_light[DOOR_LIGHT_ID_MAX];
} peri_inst_t;

/***************************************************************************************************
* Naming Conventions for TYPE DEFINITIONS:
* ----------------------------------------
* - Enum: <module>_<name>_e (e.g. charger_protection_mode_e)
* - Enum values: <MODULE>_<NAME> (e.g. CHARGER_PROTECT_OCP1)
* - Struct: <module>_<name>_t (e.g. charger_battery_t)
* - Struct fields: <name> (e.g. current, voltage, max_voltage_adc)
* - Typedef: <module>_<name>_t (e.g. charger_state_t)
* - Use lower_snake_case for struct fields, UPPER_SNAKE_CASE for enum values
**************************************************************************************************/

/*==================================================================================================
 *                                   FUNCTION PROTOTYPES
 ==================================================================================================*/
/**
 * @brief Function prototypes for peri.
 */

/**
 * @brief   Initialize the peri module
 * @details Detailed description of initialization process
 * @return  void
 */
void peri_init(void);
void peri_open_locker(locker_id_e id);
void peri_get_locker_stt(locker_id_e id);
void peri_update_fan_speed(fan_id_e id, fan_speed_level_e speed_lvl);
void peri_turn_on_relay(relay_id_e id);
void peri_turn_off_relay(relay_id_e id);
void peri_turn_on_red_doorlight(door_light_id_e id);
void peri_turn_on_green_doorlight(door_light_id_e id);
void peri_turn_off_doorlight(door_light_id_e id);

/**
 * @brief   Function description
 * @param   parameter description
 * @return  return value description
 */


/***************************************************************************************************
* Naming Conventions for FUNCTION PROTOTYPES:
* -------------------------------------------
* - Format: <module>_<action>_<object>()
* - Use lower_snake_case for all function names
* - Always use void for functions with no parameters
* - Examples:
*   void sensor_init(void);
*   float sensor_read_temperature(sensor_id_t id);
*   void sensor_calibrate(sensor_id_t id, float offset, float gain);
**************************************************************************************************/

/*==================================================================================================
 *                                   GLOBAL VARIABLES
 ==================================================================================================*/
/**
 * @brief Extern global variables for peri.
 */



/** @} */ // End of peri_group
/** @} */ // End of layer_group

#endif /* MID_PERIPHERALS_H_ */

/***************************************************************************************************
 * End of file
 **************************************************************************************************/
