/**
 *******************************************************************************
 * @file    drv_isr.c
 * @brief   Implementation of isr module.
 *
 * @defgroup isr_group isr
 * @ingroup  layer_group
 *
 * @details This file implements the initialization and main process logic of
 *          the isr module. It provides the core functions for
 *          module operation, state management, and interaction with other
 *          layers.
 *
 * @version 1.0.0
 * @date    09/01/2026
 * @author  QuocUy
 *******************************************************************************
 */

 
/*==================================================================================================
 *                                      INCLUDE FILES
 ==================================================================================================*/
/**
 * @brief Include public and private headers.
 */
#include "drv_isr.h"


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
void isr_config_hw(isr_obj_t* p_isr_obj, GPTIMER_Regs* timer_base, IRQn_Type timer_isr_int_irqn);
void isr_config_fw(isr_obj_t* p_isr_obj, isr_id_e id, uint16_t freq_sample);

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
isr_obj_t isr_inst[ISR_ID_MAX];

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
 * @brief   Initialize the isr module
 * @details Detailed description of initialization process
 * @return  void
 */

void isr_init(void)
{
    // Create method and context for isr object
    isr_create_obj(&isr_inst[ISR_ID_TIMER]);
    isr_config_hw(&isr_inst[ISR_ID_TIMER], TIMER_ISR_INST, TIMER_ISR_INST_INT_IRQN);
    isr_config_fw(&isr_inst[ISR_ID_TIMER], ISR_ID_TIMER, SAMPLE_FREQ);

    isr_inst[ISR_ID_TIMER].method->init(&isr_inst[ISR_ID_TIMER].ctx);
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
void isr_config_hw(isr_obj_t* p_isr_obj, GPTIMER_Regs* timer_base, IRQn_Type timer_isr_int_irqn)
{
    p_isr_obj->ctx.hw_cfg.timer_base         = timer_base;
    p_isr_obj->ctx.hw_cfg.timer_isr_int_irqn = timer_isr_int_irqn;
}

void isr_config_fw(isr_obj_t* p_isr_obj, isr_id_e id, uint16_t freq_sample)
{
    p_isr_obj->ctx.id                  = id;
    p_isr_obj->ctx.sw_data.freq_sample = freq_sample;
}

/***************************************************************************************************
 * End of file
 **************************************************************************************************/
