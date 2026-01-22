/**
 *******************************************************************************
 * @file    msp3519_can.h
 * @brief   Header file for CAN module.
 *
 * @defgroup can_group can
 * @ingroup  layer_group
 * @brief    Hardware abstraction layer for MCAN peripheral.
 * 
 * @details This module provides low-level hardware interface for CAN/MCAN
 *          peripheral on MSPM0G3519, including initialization, transmission,
 *          reception, and interrupt handling.
 *
 * @version 1.0.0
 * @date    22/01/2026
 * @author  QuocUy
 * @{
 *******************************************************************************
 */

#ifndef MSP3519_CAN_H_
#define MSP3519_CAN_H_

/*==================================================================================================
 *                                        INCLUDES
 ==================================================================================================*/
/**
 * @brief Include required header files.
 */
#include "interface_can.h"
#include "drv_config.h"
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
* - Constants: K_<MODULE>_<NAME>_ (e.g. K_CAN_MAX_DATA_LEN_)
* - Expressions: M_<MODULE>_<NAME>_ (e.g. M_CAN_TIMEOUT_)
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
* - Function-like macros: M_<MODULE>_<ACTION>_() (e.g. M_CAN_IS_VALID_ID_(), M_CAN_GET_DLC_())
* - Conditional macros: M_<MODULE>_<CONDITION>_() (e.g. M_CAN_IS_EXTENDED_(), M_CAN_CHECK_ERROR_())
* - Multi-statement macros: Use do-while(0) pattern for safety
* - Use UPPER_SNAKE_CASE for all macro names
* - Prefix macros with module name to avoid conflicts
* - Examples:
*   #define M_CAN_IS_STANDARD_ID_(id) ((id) <= 0x7FF)
*   #define M_CAN_DLC_TO_BYTES_(dlc) ((dlc) <= 8 ? (dlc) : can_dlc_to_bytes_table[(dlc)])
**************************************************************************************************/

/*==================================================================================================
 *                                   TYPE DEFINITIONS
 ==================================================================================================*/
/**
 * @brief Public data types and enumerations for CAN.
 */

/**
 * @brief CAN hardware configuration structure
 */


/***************************************************************************************************
* Naming Conventions for TYPE DEFINITIONS:
* ----------------------------------------
* - Enum: <module>_<name>_e (e.g. can_mode_e, can_bitrate_e)
* - Enum values: <MODULE>_<NAME> (e.g. CAN_MODE_NORMAL, CAN_BITRATE_500K)
* - Struct: <module>_<name>_t (e.g. can_config_t, can_message_t)
* - Struct fields: <name> (e.g. id, dlc, data, timestamp)
* - Typedef: <module>_<name>_t (e.g. can_state_t)
* - Use lower_snake_case for struct fields, UPPER_SNAKE_CASE for enum values
**************************************************************************************************/

/*==================================================================================================
 *                                   FUNCTION PROTOTYPES
 ==================================================================================================*/
/**
 * @brief Public function declarations for CAN.
 */


/***************************************************************************************************
* Naming Conventions for FUNCTION PROTOTYPES:
* -------------------------------------------
* - Public APIs: <module>_<action>_<object>() (e.g. gpio_set_pin(), sensor_read_temperature())
* - Use lower_snake_case for function names
* - Parameter names: p_<name> for pointers (e.g. p_data, p_config)
* - Examples:
*   void sensor_init(sensor_config_t* p_config);
*   uint16_t sensor_read_value(sensor_id_e id);
*   bool sensor_is_ready(void);
**************************************************************************************************/

#endif /* MSP3519_CAN_H_ */

/** @} */

/***************************************************************************************************
 * End of file
 **************************************************************************************************/
