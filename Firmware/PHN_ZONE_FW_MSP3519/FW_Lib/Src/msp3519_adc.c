/**
 *******************************************************************************
 * @file    msp3519_adc.c
 * @brief   Implementation of adc module.
 *
 * @defgroup adc_group adc
 * @ingroup  layer_group
 *
 * @details This file implements the initialization and main process logic of
 *          the adc module. It provides the core functions for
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
#include "msp3519_adc.h"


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
static void msp3519_adc_init(adc_ctx_t *ctx);
static void msp3519_adc_start_cnv(adc_ctx_t *ctx);
static void msp3519_adc_get_value(adc_ctx_t *ctx);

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
static adc_method_t adc_std_method = {
    .init           = msp3519_adc_init,
    .start_cnv      = msp3519_adc_start_cnv,
    .get_value      = msp3519_adc_get_value,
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
 * @brief   Create adc object with standard method
 * @details Assigns standard adc methods to the adc object
 * @param   p_adc_obj  Pointer to the adc object
 * @return  void
 */
void adc_create_method(adc_obj_t *p_adc_obj)
{
    p_adc_obj->method = &adc_std_method;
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
 * @brief   Set adc pin to HIGH
 * @details Sets the specified adc pin to logic HIGH level
 * @param   ctx  Pointer to adc context containing port and pin information
 * @return  void
 */
static void msp3519_adc_init(adc_ctx_t *ctx)
{
    ctx->sw_data.value = 0;
}

/**
 * @brief   Clear adc pin to LOW
 * @details Clears the specified adc pin to logic LOW level
 * @param   ctx  Pointer to adc context containing port and pin information
 * @return  void
 */
static void msp3519_adc_start_cnv(adc_ctx_t *ctx)
{
    // EPWM_setTimeBaseCounterMode(p_ctx->hw_cfg.base_trigger,EPWM_COUNTER_MODE_UP);
    DL_ADC12_startConversion(ctx->hw_cfg.adc_reg);
}

/**
 * @brief   Read adc pin state
 * @details Reads the current state of the specified adc pin and stores in context
 * @param   ctx  Pointer to adc context containing port and pin information
 * @return  void
 */
static void msp3519_adc_get_value(adc_ctx_t *ctx)
{
//    p_ctx->sw_data.value = ADC_readResult(p_ctx->hw_cfg.base, p_ctx->hw_cfg.soc_number);
    ctx->sw_data.value = DL_ADC12_getMemResult(ctx->hw_cfg.adc_reg, ctx->hw_cfg.mem_index);
}


/***************************************************************************************************
 * End of file
 **************************************************************************************************/
