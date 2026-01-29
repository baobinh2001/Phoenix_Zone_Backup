/**
 *******************************************************************************
 * @file    mid_gateway.h
 * @brief   Header file for gw module.
 *
 * @defgroup gw_group gw
 * @ingroup  layer_group
 * @brief    Brief description of this module.
 * 
 * @details Detailed description if needed.
 *
 * @version 1.0.0
 * @date    27/01/2026
 * @author  QuocUy
 * @{
 *******************************************************************************
 */

#ifndef MID_GATEWAY_H_
#define MID_GATEWAY_H_

/*==================================================================================================
 *                                        INCLUDES
 ==================================================================================================*/
/**
 * @brief Include required header files.
 */
#include "drv_can.h"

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
 * @brief Public data types and enumerations for gw.
 */
typedef struct
{
    uint8_t rx_msg;
    uint8_t tx_msg;
    uint8_t chg_pms;
} gw_inst_t;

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
 * @brief Function prototypes for gw.
 */

/**
 * @brief   Initialize the gw module
 * @details Detailed description of initialization process
 * @return  void
 */
void gw_init(void);
void gw_recv_msg(void);
void gw_process_msg(void);
void gw_export_to_state(state_gw_t *p_state_gw);
void gw_transmit_msg(void);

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
 * @brief Extern global variables for gw.
 */
extern gw_inst_t gw_inst;


/** @} */ // End of gw_group
/** @} */ // End of layer_group

#endif /* MID_GATEWAY_H_ */

/***************************************************************************************************
 * End of file
 **************************************************************************************************/
