/**
 *******************************************************************************
 * @file    util_controller.h
 * @brief   Header file for PI controller utility module.
 *
 * @defgroup controller_group controller
 * @ingroup  layer_group
 * @brief    PI controller implementation with anti-windup.
 * 
 * @details Provides PI (Proportional-Integral) controller functionality with
 *          configurable parameters, output limits, and anti-windup mechanism.
 *
 * @version 1.0.0
 * @date    19/12/2025
 * @author  QuocUy
 * @{
 *******************************************************************************
 */

#ifndef UTIL_CONTROLLER_H_
#define UTIL_CONTROLLER_H_

/*==================================================================================================
 *                                        INCLUDES
 ==================================================================================================*/
/**
 * @brief Include required header files.
 */
#include "_config_lib.h"
#ifdef NON_FPU
    #include "util_iqmath.h"
#endif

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
 * @brief Controller state enumeration.
 */
typedef enum {
    CONTROLLER_STATUS_DISABLE = 0,    /**< Controller is disabled */
    CONTROLLER_STATUS_ENABLE  = 1     /**< Controller is enabled */
} controller_stt_e;

/**
 * @brief PI controller structure.
 * 
 * @details Contains all parameters and state variables for PI controller operation.
 */
typedef struct {
    #ifdef NON_FPU
        q31_t              kp;
        q31_t              ki;
        q31_t              ki_x_tz;
        uq15_t             high_limit;
        uq15_t             low_limit;
        uq15_t             ref;
        uq15_t             feedback;
        q31_t              error;
        q31_t              proportional;
        q31_t              integral;
        uq15_t             output;
        controller_stt_e   status;
    #else
        float              kp;
        float              ki;
        float              ki_x_tz;
        float              high_limit;
        float              low_limit;
        float              ref;
        float              feedback;
        float              error;
        float              proportional;
        float              integral;
        float              output;
        controller_stt_e   status;
    #endif
} controller_pi_t;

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


#ifdef NON_FPU
    void controller_config_pi(controller_pi_t *p_controller,
                              q31_t kp,
                              q31_t ki, 
                              q31_t ki_x_tz,
                              uq15_t ref, 
                              uq15_t high_limit,
                              uq15_t low_limit);
    void controller_process_pi(controller_pi_t *p_controller, controller_stt_e status);
    void controller_anti_windup(controller_pi_t *p_controller);
#else
    void controller_config_pi(controller_pi_t *p_controller,
                              float kp,
                              float ki, 
                              float ki_x_tz,
                              float ref, 
                              float high_limit,
                              float low_limit);
    void controller_process_pi(controller_pi_t *p_controller, controller_stt_e status);
    void controller_anti_windup(controller_pi_t *p_controller);
#endif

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
 * @brief Extern global variables for controller.
 */


/** @} */ // End of controller_group

#endif /* UTIL_CONTROLLER_H_ */

/***************************************************************************************************
 * End of file
 **************************************************************************************************/
