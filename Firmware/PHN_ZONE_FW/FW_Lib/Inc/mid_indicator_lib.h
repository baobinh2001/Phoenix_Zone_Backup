/**
 *******************************************************************************
 * @file    mid_indicator_lib.h
 * @brief   Header file for indicator library module.
 *
 * @defgroup module_group indicator library
 * @ingroup  layer_group
 * @brief    Brief description of this module.
 * 
 * @details Detailed description if needed.
 *
 * @version 1.0.0
 * @date    29/10/2025
 * @author  EVSELab Co. Jsc.
 * @{
 *******************************************************************************
 */

#ifndef MID_INDICATOR_LIB_H_
#define MID_INDICATOR_LIB_H_

/*==================================================================================================
 *                                        INCLUDES
 ==================================================================================================*/
/**
 * @brief Include required header files.
 */
#include "_config_lib.h"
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
 * @brief Public data types and enumerations for indicator library.
 */
typedef enum {
    LED_OFF        = 0,
    LED_ON         = 1,
    LED_BLINK_SLOW = 2,
    LED_BLINK_FAST = 3
} led_status_e;

typedef struct {
    uint32_t        counter;
    uint32_t        threshold;
} led_blink_cnt_t;
/***************************************************************************************************
* Naming Conventions for TYPE DEFINITIONS:
* ----------------------------------------
* - Enum: E_<Module>_<Name>_t (e.g. E_Charger_ProtectionMode_t)
* - Enum values: <MODULE>_<NAME> (e.g. CHARGER_PROTECT_OCP1)
* - Struct: S_<Module>_<Name>_t (e.g. S_Charger_Battery_t)
* - Struct fields: <name> (e.g. current, voltage, max_voltage_adc)
* - Typedef: T_<Module>_<Name>_t (e.g. T_Charger_State_t)
* - Use lower_snake_case for struct fields, UPPER_SNAKE_CASE for enum values
**************************************************************************************************/

/*==================================================================================================
 *                                   FUNCTION PROTOTYPES
 ==================================================================================================*/
/**
 * @brief Function prototypes for indicator library.
 */

/***************************************************************************************************
* Naming Conventions for FUNCTION PROTOTYPES:
* -------------------------------------------
* - Format: <module>_<action>_ (e.g. sensor_read_temp_(), config_init_())
* - Use lower_snake_case with module prefix
* - Action verbs: init, read, write, set, get, start, stop, enable, disable
* - End function names with underscore (_) for consistency
**************************************************************************************************/

/*==================================================================================================
 *                                   GLOBAL VARIABLES
 ==================================================================================================*/
/**
 * @brief Extern global variables for indicator library.
 */

/***************************************************************************************************
* Naming Conventions for GLOBAL VARIABLES:
* ----------------------------------------
* - Global variables: g_<module>_<name>_ (e.g. g_sensor_temp_value_)
* - Static variables: s_<module>_<name>_ (e.g. s_config_max_attempts_)
* - Local variables: <module>_<name>_ (e.g. sensor_temp_value_)
* - Constants: K_<MODULE>_<NAME>_ (e.g. K_SENSOR_MAX_TEMP_)
* - Pointers: <type>_p_<name>_ (e.g. sensor_p_data_, int_p_buffer_)
* - Avoid defining variables in header; use extern declarations only
**************************************************************************************************/

/** @} */ // End of module_group
/** @} */ // End of layer_group

#endif /* MID_INDICATOR_LIB_H */

/***************************************************************************************************
 * End of file
 *************************************************************************************************/

