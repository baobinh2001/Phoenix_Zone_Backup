/**
 *******************************************************************************
 * @file    msp3519_pwm.c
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
#include "msp3519_pwm.h"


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
static void msp3519_pwm_enable(pwm_ctx_t *ctx);
static void msp3519_pwm_disable(pwm_ctx_t *ctx);
static void msp3519_pwm_set_fre(pwm_ctx_t *ctx, uint32_t fre);
static void msp3519_pwm_set_duty(pwm_ctx_t *ctx, uint16_t duty);
static void msp3519_pwm_set_deadtime(pwm_ctx_t *ctx, uint32_t deadtime);
void pwm_create_method(pwm_obj_t *p_pwm_obj);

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
static pwm_method_t pwm_std_method = {
    .enable         = msp3519_pwm_enable,
    .disable        = msp3519_pwm_disable,
    .set_duty       = msp3519_pwm_set_duty,
    .set_freq       = msp3519_pwm_set_fre,
    .set_deadtime   = msp3519_pwm_set_deadtime
};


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
 * @brief   Create pwm object with standard method
 * @details Assigns standard pwm methods to the pwm object
 * @param   p_pwm_obj  Pointer to the pwm object
 * @return  void
 */
void pwm_create_method(pwm_obj_t *p_pwm_obj)
{
    p_pwm_obj->method = &pwm_std_method;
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
 * @brief   Enable PWM output
 * @details Enables the GPTimer counter to start PWM signal generation.
 * @param   ctx  Pointer to PWM context containing hardware configuration
 *              and software state information
 * @return  void
 */
static void msp3519_pwm_enable(pwm_ctx_t *ctx)
{
    ctx->hw_cfg.pwm_reg->COUNTERREGS.CTRCTL |= (GPTIMER_CTRCTL_EN_ENABLED);
}

/**
 * @brief   Disable PWM output
 * @details Disables the GPTimer counter, stopping PWM signal generation.
 * @param   ctx  Pointer to PWM context containing hardware configuration
 *              and software state information
 * @return  void
 */
static void msp3519_pwm_disable(pwm_ctx_t *ctx)
{
    ctx->hw_cfg.pwm_reg->COUNTERREGS.CTRCTL  &= ~(GPTIMER_CTRCTL_EN_ENABLED);
}

/**
 * @brief   Set PWM frequency
 * @details Updates the PWM frequency by recalculating and loading
 *          the timer period value. The duty cycle is re-applied
 *          after frequency change.
 * @param   ctx  Pointer to PWM context containing hardware configuration
 *              and software state information
 * @param   fre  Desired PWM frequency in Hz
 * @return  void
 */
static void msp3519_pwm_set_fre(pwm_ctx_t *ctx, uint32_t fre)
{
    ctx->sw_data.freq  = fre;
	ctx->hw_cfg.period = FREQ_CLK / fre;
    ctx->hw_cfg.pwm_reg->COUNTERREGS.LOAD = ctx->hw_cfg.period;

    msp3519_pwm_set_duty(ctx,ctx->sw_data.duty);
}

/**
 * @brief   Set PWM duty cycle
 * @details Configures the capture/compare value based on the desired
 *          duty cycle percentage.
 * @param   ctx   Pointer to PWM context containing hardware configuration
 *               and software state information
 * @param   duty  Duty cycle in percentage (0–100)
 * @return  void
 */
static void msp3519_pwm_set_duty(pwm_ctx_t *ctx, uint16_t duty)
{
    ctx->sw_data.duty = duty;
    if (ctx->sw_data.duty != 50)   {ctx->hw_cfg.compare  = (ctx->hw_cfg.period* ctx->sw_data.duty) / 100;}
    else                           {ctx->hw_cfg.compare  = ctx->hw_cfg.period>>1;}
    DL_Timer_setCaptureCompareValue(ctx->hw_cfg.pwm_reg, ctx->hw_cfg.compare , ctx->hw_cfg.capture_compare_idx);
}

/**
 * @brief   Configure PWM dead-time
 * @details Sets rising and falling edge dead-time to prevent shoot-through.
 *          Dead-time value is scaled by DEADTIME_FACTOR before being
 *          written to the timer dead-band control register.
 * @param   ctx       Pointer to PWM context containing hardware configuration
 *                   and software state information
 * @param   deadtime  Dead-time value in time units defined by DEADTIME_FACTOR
 * @return  void
 */
static void msp3519_pwm_set_deadtime(pwm_ctx_t *ctx, uint32_t deadtime)
{
    ctx->sw_data.deadtime = deadtime;
	ctx->hw_cfg.cnt_deadtime = ctx->sw_data.deadtime * DEADTIME_FACTOR;
    ctx->hw_cfg.pwm_reg->COUNTERREGS.DBCTL =
               (((uint32_t) ctx->hw_cfg.cnt_deadtime << GPTIMER_DBCTL_FALLDELAY_OFS) |
                   (uint32_t) ctx->hw_cfg.cnt_deadtime | 0);
}


/***************************************************************************************************
 * End of file
 **************************************************************************************************/
