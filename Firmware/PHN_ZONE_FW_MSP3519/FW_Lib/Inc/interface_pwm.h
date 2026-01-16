/**
 *******************************************************************************
 * @file    interface_pwm.h
 * @brief   Header file for interface pwm module.
 *
 * @defgroup interface pwm_group interface pwm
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

#ifndef INTERFACE_PWM_H_
#define INTERFACE_PWM_H_

/*==================================================================================================
 *                                        INCLUDES
 ==================================================================================================*/
/**
 * @brief Include required header files.
 */
#include "_config_lib.h"

#ifdef ENABLE_PWM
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
 * @brief Public data types and enumerations for interface pwm.
 */
typedef struct {
    uint32_t freq;
    uint16_t duty;
    uint32_t deadtime;
} pwm_sw_data_t;

typedef struct {
    uint32_t base;
    DL_TIMER_CC_INDEX capture_compare_idx;
    GPTIMER_Regs* pwm_reg;
    uint32_t period;
    uint32_t compare;
    uint16_t cnt_deadtime;
} pwm_hw_cfg_t;

typedef struct {
    pwm_id_e      id;
    pwm_sw_data_t sw_data;
    pwm_hw_cfg_t  hw_cfg;
} pwm_ctx_t;

typedef struct {
    void (*init)(pwm_ctx_t *ctx);
    void (*enable)(pwm_ctx_t *ctx);
    void (*disable)(pwm_ctx_t *ctx);
    void (*set_duty)(pwm_ctx_t *ctx, uint16_t duty);
    void (*set_freq)(pwm_ctx_t *ctx, uint32_t freq);
    void (*set_deadtime)(pwm_ctx_t *ctx, uint32_t freq);
} pwm_method_t;

typedef struct {
    pwm_ctx_t    ctx;
    pwm_method_t *method;
} pwm_obj_t;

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
 * @brief Function prototypes for interface pwm.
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
 * @brief Extern global variables for interface pwm.
 */


/** @} */ // End of interface pwm_group
/** @} */ // End of layer_group
#endif
#endif /* INTERFACE_PWM_H_ */

/***************************************************************************************************
 * End of file
 **************************************************************************************************/
