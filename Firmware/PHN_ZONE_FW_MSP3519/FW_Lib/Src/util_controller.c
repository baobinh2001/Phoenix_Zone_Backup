/**
 *******************************************************************************
 * @file    util_controller.c
 * @brief   Implementation of controller module.
 *
 * @defgroup controller_group controller
 * @ingroup  layer_group
 *
 * @details This file implements the initialization and main process logic of
 *          the controller module. It provides the core functions for
 *          module operation, state management, and interaction with other
 *          layers.
 *
 * @version 1.0.0
 * @date    22/12/2025
 * @author  QuocUy
 *******************************************************************************
 */

 
/*==================================================================================================
 *                                      INCLUDE FILES
 ==================================================================================================*/
/**
 * @brief Include public and private headers.
 */
#include "util_controller.h"


/*==================================================================================================
 *                                      LOCAL DEFINES
 ==================================================================================================*/
/**
 * @brief Local constant definitions.
 */


/*==================================================================================================
 *                                      LOCAL MACROS
 ==================================================================================================*/
/**
 * @brief Local macro definitions.
 */


/*==================================================================================================
 *                                      LOCAL TYPEDEFS
 ==================================================================================================*/
/**
 * @brief Private data types and enumerations.
 */


/*==================================================================================================
 *                                   LOCAL FUNCTION PROTOTYPES
 ==================================================================================================*/
/**
 * @brief Static helper function prototypes.
 */


/*==================================================================================================
 *                                        VARIABLES
 ==================================================================================================*/
/**
 * @brief Module-scope variables.
 */


/*==================================================================================================
 *                                    FUNCTION DEFINITIONS
 ==================================================================================================*/
#ifdef NON_FPU
/**
 * @brief   Configures the PI controller with specified parameters
 * @param   p_controller Pointer to PI controller structure
 * @param   kp Proportional gain (Kp)
 * @param   ki Integral gain (Ki)
 * @param   ki_x_tz Integral gain scaled by sampling time (Ki * Ts)
 * @param   ref Reference input value
 * @param   high_limit Upper limit for output
 * @param   low_limit Lower limit for output
 * @return  None
 */
void controller_config_pi(controller_pi_t *p_controller, 
                          q31_t kp, 
                          q31_t ki, 
                          q31_t ki_x_tz, 
                          uq15_t ref, 
                          uq15_t high_limit, 
                          uq15_t low_limit)
{
    /* Configure controller parameters */
    p_controller->kp         = kp;
    p_controller->ki         = ki;
    p_controller->ki_x_tz    = ki_x_tz;
    p_controller->high_limit = high_limit;
    p_controller->low_limit  = low_limit;

    /* Initialize pre-processing parameters */
    p_controller->ref      = ref;
    p_controller->feedback = 0U;

    /* Initialize processing parameters */
    p_controller->output       = 0;
    p_controller->error        = 0;
    p_controller->proportional = 0;
    p_controller->integral     = 0;

    /* Initialize post-processing parameters */
    p_controller->status = CONTROLLER_STATUS_DISABLE;
}

/**
 * @brief   Processes the PI controller calculation
 * @param   p_controller Pointer to PI controller structure
 * @param   status Controller state (ENABLE/DISABLE)
 * @return  None
 * @note    This function should be called periodically to update control output
 */
void controller_process_pi(controller_pi_t *p_controller, controller_stt_e status)
{
    p_controller->status = status;
    
    if (p_controller->status == CONTROLLER_STATUS_DISABLE)
    {
        /* Reset controller when disabled */
        p_controller->error        = 0;
        p_controller->proportional = 0;
        p_controller->integral     = 0;
        p_controller->output       = 0;
    }
    else if (p_controller->status == CONTROLLER_STATUS_ENABLE)
    {
        /* Calculate error */
        p_controller->error = _q15_sub(p_controller->ref, p_controller->feedback);

        /* Calculate proportional term */
        p_controller->proportional = _q15_mul(p_controller->error, p_controller->kp);

        /* Calculate integral term */
        p_controller->integral += _q15_mul(p_controller->error, p_controller->ki_x_tz);

        /* Calculate total output */
        p_controller->output = _q15_add(p_controller->proportional, p_controller->integral);
    }
}

/**
 * @brief   Applies anti-windup mechanism to the PI controller
 * @param   p_controller Pointer to PI controller structure
 * @return  None
 * @note    Limits output and adjusts integral term to prevent windup
 */
void controller_anti_windup(controller_pi_t *p_controller)
{
    if (p_controller->output > p_controller->high_limit)
    {
        /* Limit output to high limit */
        p_controller->output = p_controller->high_limit;
        
        /* Back-calculate integral term */
        p_controller->integral = _q15_sub(p_controller->high_limit, p_controller->proportional);
    }
    else if (p_controller->output < p_controller->low_limit)
    {
        /* Limit output to low limit */
        p_controller->output = p_controller->low_limit;
        
        /* Back-calculate integral term */
        p_controller->integral = _q15_sub(p_controller->low_limit, p_controller->proportional);
    }
}
#else
/**
 * @brief   Configures the PI controller with specified parameters (float version)
 * @param   p_controller Pointer to PI controller structure
 * @param   kp Proportional gain (Kp)
 * @param   ki Integral gain (Ki)
 * @param   ki_x_tz Integral gain scaled by sampling time (Ki * Ts)
 * @param   ref Reference input value
 * @param   high_limit Upper limit for output
 * @param   low_limit Lower limit for output
 * @return  None
 */
void controller_config_pi(controller_pi_t *p_controller,
                                float kp,
                                float ki,
                                float ki_x_tz,
                                float ref,
                                float high_limit,
                                float low_limit)
{
    /* Configure controller parameters */
    p_controller->kp         = kp;
    p_controller->ki         = ki;
    p_controller->ki_x_tz    = ki_x_tz;
    p_controller->high_limit = high_limit;
    p_controller->low_limit  = low_limit;

    /* Initialize pre-processing parameters */
    p_controller->ref      = ref;
    p_controller->feedback = 0.0f;

    /* Initialize processing parameters */
    p_controller->output       = 0.0f;
    p_controller->error        = 0.0f;
    p_controller->proportional = 0.0f;
    p_controller->integral     = 0.0f;

    /* Initialize post-processing parameters */
    p_controller->status = CONTROLLER_STATUS_DISABLE;
}

/**
 * @brief   Updates feedback value for PI controller (float version)
 * @param   p_controller Pointer to PI controller structure
 * @param   feedback Feedback value to update
 * @return  None
 */
/**
 * @brief   Processes the PI controller calculation (float version)
 * @param   p_controller Pointer to PI controller structure
 * @param   status Controller state (ENABLE/DISABLE)
 * @return  None
 * @note    This function should be called periodically to update control output
 */
void controller_process_pi(controller_pi_t *p_controller, controller_stt_e status)
{
    p_controller->status = status;
    
    if (p_controller->status == CONTROLLER_STATUS_DISABLE)
    {
        /* Reset controller when disabled */
        p_controller->error        = 0.0f;
        p_controller->proportional = 0.0f;
        p_controller->integral     = 0.0f;
        p_controller->output       = 0.0f;
    }
    else if (p_controller->status == CONTROLLER_STATUS_ENABLE)
    {
        /* Calculate error */
        p_controller->error = p_controller->ref - p_controller->feedback;

        /* Calculate proportional term */
        p_controller->proportional = p_controller->kp * p_controller->error;

        /* Calculate integral term */
        p_controller->integral += p_controller->ki_x_tz * p_controller->error;

        /* Calculate total output */
        p_controller->output = p_controller->proportional + p_controller->integral;
    }
}

/**
 * @brief   Applies anti-windup mechanism to the PI controller (float version)
 * @param   p_controller Pointer to PI controller structure
 * @return  None
 * @note    Limits output and adjusts integral term to prevent windup
 */
void controller_anti_windup(controller_pi_t *p_controller)
{
    if (p_controller->output > p_controller->high_limit)
    {
        /* Limit output to high limit */
        p_controller->output = p_controller->high_limit;
        
        /* Back-calculate integral term */
        p_controller->integral = p_controller->high_limit - p_controller->proportional;
    }
    else if (p_controller->output < p_controller->low_limit)
    {
        /* Limit output to low limit */
        p_controller->output = p_controller->low_limit;
        
        /* Back-calculate integral term */
        p_controller->integral = p_controller->low_limit - p_controller->proportional;
    }
}
#endif
/*==================================================================================================
 *                               LOCAL FUNCTION DEFINITIONS
 ==================================================================================================*/


/***************************************************************************************************
 * End of file
 **************************************************************************************************/
