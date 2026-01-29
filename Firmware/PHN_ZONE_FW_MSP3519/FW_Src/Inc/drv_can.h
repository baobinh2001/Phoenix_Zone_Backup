/**
 *******************************************************************************
 * @file    drv_can.h
 * @brief   Header file for CAN driver module.
 *
 * @defgroup can_group can
 * @ingroup  layer_group
 * @brief    CAN driver layer for application interface.
 * 
 * @details This module provides high-level CAN driver interface for application,
 *          managing CAN instances, message transmission/reception, and error
 *          handling.
 *
 * @version 1.0.0
 * @date    22/01/2026
 * @author  QuocUy
 * @{
 *******************************************************************************
 */

#ifndef DRV_CAN_H_
#define DRV_CAN_H_

/*==================================================================================================
 *                                        INCLUDES
 ==================================================================================================*/
/**
 * @brief Include required header files.
 */
#include "interface_can.h"
#include "drv_config.h"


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
* - Constants: K_<MODULE>_<NAME>_ (e.g. K_CAN_MAX_BUFFER_)
* - Expressions: M_<MODULE>_<NAME>_ (e.g. M_CAN_TIMEOUT_MS_)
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
* - Function-like macros: M_<MODULE>_<ACTION>_() (e.g. M_CAN_GET_ID_(), M_CAN_SET_DLC_())
* - Conditional macros: M_<MODULE>_<CONDITION>_() (e.g. M_CAN_IS_ERROR_(), M_CAN_CHECK_BUS_())
* - Multi-statement macros: Use do-while(0) pattern for safety
* - Use UPPER_SNAKE_CASE for all macro names
* - Prefix macros with module name to avoid conflicts
* - Examples:
*   #define M_CAN_IS_VALID_DLC_(dlc) ((dlc) <= 8)
*   #define M_CAN_ID_TO_REG_(id) ((id) << 18)
**************************************************************************************************/

/*==================================================================================================
 *                                   TYPE DEFINITIONS
 ==================================================================================================*/
/**
 * @brief Public data types and enumerations for CAN driver.
 */
typedef struct
{
    can_obj_t obj[CAN_ID_MAX];
} can_inst_t;


/***************************************************************************************************
* Naming Conventions for TYPE DEFINITIONS:
* ----------------------------------------
* - Enum: <module>_<name>_e (e.g. can_mode_e, can_state_e)
* - Enum values: <MODULE>_<NAME> (e.g. CAN_MODE_NORMAL, CAN_STATE_IDLE)
* - Struct: <module>_<name>_t (e.g. can_message_t, can_filter_t)
* - Struct fields: <name> (e.g. id, dlc, data, timestamp)
* - Typedef: <module>_<name>_t (e.g. can_callback_t)
* - Use lower_snake_case for struct fields, UPPER_SNAKE_CASE for enum values
**************************************************************************************************/

/*==================================================================================================
 *                                   FUNCTION PROTOTYPES
 ==================================================================================================*/
/**
 * @brief Public function declarations for CAN driver.
 */
void can_init(void);
void can_transmit_msg(can_id_e id, uint8_t data);
void can_receive_msg(can_id_e id, uint8_t *p_data);
bool can_has_msg(can_id_e id);
void can_clear_rx_stt(can_id_e id);

/***************************************************************************************************
* Naming Conventions for FUNCTION PROTOTYPES:
* -------------------------------------------
* - Public APIs: <module>_<action>_<object>() (e.g. can_send_message(), can_read_status())
* - Use lower_snake_case for function names
* - Parameter names: p_<name> for pointers (e.g. p_data, p_msg)
* - Examples:
*   void can_init_instance(can_id_e id);
*   bool can_send_data(can_id_e id, uint32_t can_id, uint8_t* p_data, uint8_t dlc);
*   uint32_t can_get_error_count(can_id_e id);
**************************************************************************************************/
extern can_inst_t can_inst;

#endif /* DRV_CAN_H_ */

/** @} */

/***************************************************************************************************
 * End of file
 **************************************************************************************************/
