/**
 *******************************************************************************
 * @file    interface_can.h
 * @brief   Header file for interface can module.
 *
 * @defgroup interface can_group interface can
 * @ingroup  layer_group
 * @brief    Brief description of this module.
 * 
 * @details Detailed description if needed.
 *
 * @version 1.0.0
 * @date    24/12/2025
 * @author  QuocUy
 * @{
 *******************************************************************************
 */

#ifndef INTERFACE_CAN_H_
#define INTERFACE_CAN_H_

/*==================================================================================================
 *                                        INCLUDES
 ==================================================================================================*/
/**
 * @brief Include required header files.
 */
#include "_config_lib.h"

#ifdef ENABLE_CAN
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
 * @brief Public data types and enumerations for interface CAN.
 */

/**
 * @brief CAN software data structure for runtime information
 */
typedef struct {
    uint8_t tx_msg;
    uint8_t rx_msg;
} can_sw_data_t;

/**
 * @brief CAN hardware configuration structure
 */
typedef struct {
    MCAN_Regs *              can_base;
    DL_MCAN_TxBufElement     can_tx_msg;
    DL_MCAN_RxBufElement     can_rx_msg;
    DL_MCAN_RxNewDataStatus  can_rx_stt;
} can_hw_cfg_t;

/**
 * @brief CAN context structure
 */
typedef struct {
    can_id_e        id;         /**< CAN instance ID */
    can_sw_data_t   sw_data;    /**< Software runtime data */
    can_hw_cfg_t    hw_cfg;     /**< Hardware configuration */
} can_ctx_t;

/**
 * @brief CAN method structure for function pointers
 */
typedef struct {
    void (*config)(can_ctx_t* ctx);
    void (*transmit)(can_ctx_t* ctx);
    void (*get_msg)(can_ctx_t* ctx);
    void (*get_rx_stt)(can_ctx_t* ctx);
    void (*clear_rx_stt)(can_ctx_t* ctx);
} can_method_t;

/**
 * @brief CAN object structure combining method and context
 */
typedef struct {
    can_ctx_t       ctx;        /**< Context data */
    can_method_t*   method;     /**< Pointer to method table */
} can_obj_t;

void can_create_method(can_obj_t *p_can_obj);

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
 * @brief Function prototypes for interface can.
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
 * @brief Extern global variables for interface can.
 */


/** @} */ // End of interface can_group
/** @} */ // End of layer_group
#endif
#endif /* INTERFACE_CAN_H_ */

/***************************************************************************************************
 * End of file
 **************************************************************************************************/
