/**
 *******************************************************************************
 * @file    drv_pwm.c
 * @brief   Implementation of pwm module.
 *
 * @defgroup pwm_group pwm
 * @ingroup  layer_group
 *
 * @details This file implements the initialization and main process logic of
 *          the pwm module. It provides the core functions for
 *          module operation, state management, and interaction with other
 *          layers.
 *
 * @version 1.0.0
 * @date    10/01/2026
 * @author  QuocUy
 *******************************************************************************
 */

 
/*==================================================================================================
 *                                      INCLUDE FILES
 ==================================================================================================*/
/**
 * @brief Include public and private headers.
 */
#include "drv_pwm.h"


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
// void pwm_config_hw(pwm_obj_t* p_pwm_obj, GPTIMER_Regs* port_base, DL_TIMER_CC_INDEX cc_index);
void pwm_config(pwm_id_e id, GPTIMER_Regs* port_base, DL_TIMER_CC_INDEX cc_index);
// void pwm_config_fw(pwm_obj_t* p_pwm_obj, pwm_id_e id);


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
pwm_obj_t pwm_inst[PWM_ID_MAX];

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
 * @brief   Initialize the pwm module
 * @details Detailed description of initialization process
 * @return  void
 */
void pwm_init(void)
{
    // Create method and context for pwm object
	for (int i = 0; i < PWM_ID_MAX; i++) {
		pwm_create_method(&pwm_inst[i]);
	}

    pwm_config(PWM_ID_FAN_1, FAN1_INST, DL_TIMER_CC_1_INDEX);
    pwm_set_freq(PWM_ID_FAN_1, PWM_FRE_INIT);
    pwm_set_duty(PWM_ID_FAN_1, PWM_DUTY_INIT);

    pwm_config(PWM_ID_FAN_2, FAN2_INST, DL_TIMER_CC_0_INDEX);
    pwm_set_freq(PWM_ID_FAN_2, PWM_FRE_INIT);
    pwm_set_duty(PWM_ID_FAN_2, PWM_DUTY_INIT);

    pwm_config(PWM_ID_FAN_3, FAN3_4_INST, DL_TIMER_CC_0_INDEX);
    pwm_set_freq(PWM_ID_FAN_3, PWM_FRE_INIT);
    pwm_set_duty(PWM_ID_FAN_3, PWM_DUTY_INIT);

    pwm_config(PWM_ID_FAN_4, FAN3_4_INST, DL_TIMER_CC_1_INDEX);
    pwm_set_freq(PWM_ID_FAN_4, PWM_FRE_INIT);
    pwm_set_duty(PWM_ID_FAN_4, PWM_DUTY_INIT);

}

void pwm_enable(pwm_id_e id)
{
    pwm_inst[id].method->enable(&pwm_inst[id].ctx);
}

void pwm_disable(pwm_id_e id)
{
    pwm_inst[id].method->disable(&pwm_inst[id].ctx);
}

void pwm_set_freq(pwm_id_e id, uint32_t fre)
{
    pwm_inst[id].ctx.sw_data.freq = fre;
    pwm_inst[id].method->set_freq(&pwm_inst[id].ctx);
}

void pwm_set_duty(pwm_id_e id, uint16_t duty)
{
    pwm_inst[id].ctx.sw_data.duty = duty;
    pwm_inst[id].method->set_duty(&pwm_inst[id].ctx);
}

void pwm_set_deadtime(pwm_id_e id, uint32_t deadtime)
{
    pwm_inst[id].ctx.sw_data.deadtime = deadtime;
    pwm_inst[id].method->set_deadtime(&pwm_inst[id].ctx);
}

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
// void pwm_config_hw(pwm_obj_t* p_pwm_obj, GPTIMER_Regs* pwm_reg, DL_TIMER_CC_INDEX cc_index)
// {
//     p_pwm_obj->ctx.hw_cfg.pwm_reg  = pwm_reg;
//     p_pwm_obj->ctx.hw_cfg.capture_compare_idx = cc_index;
// }

void pwm_config(pwm_id_e id, GPTIMER_Regs* pwm_reg, DL_TIMER_CC_INDEX cc_index)
{
    pwm_inst[id].ctx.id = id;
    pwm_inst[id].ctx.hw_cfg.pwm_reg  = pwm_reg;
    pwm_inst[id].ctx.hw_cfg.capture_compare_idx = cc_index;    
}

// void pwm_config_fw(pwm_obj_t* p_pwm_obj, pwm_id_e id)
// {
//     p_pwm_obj->ctx.id = id;
// }

/***************************************************************************************************
 * End of file
 **************************************************************************************************/
