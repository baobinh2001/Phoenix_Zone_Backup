/**
 *******************************************************************************
 * @file    msp3519_gpio.c
 * @brief   Implementation of gpio module.
 *
 * @defgroup gpio_group gpio
 * @ingroup  layer_group
 *
 * @details This file implements the initialization and main process logic of
 *          the gpio module. It provides the core functions for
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
#include "msp3519_gpio.h"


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
static void msp3519_gpio_set(gpio_ctx_t *ctx);
static void msp3519_gpio_clear(gpio_ctx_t *ctx);
static void msp3519_gpio_read(gpio_ctx_t *ctx);
static void msp3519_gpio_toggle(gpio_ctx_t *ctx);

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
static gpio_method_t gpio_std_method = {
    .set    = msp3519_gpio_set,
    .clear  = msp3519_gpio_clear,
    .read   = msp3519_gpio_read,
    .toggle = msp3519_gpio_toggle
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
 * @brief   Create GPIO object with standard method
 * @details Assigns standard GPIO methods to the GPIO object
 * @param   p_gpio_obj  Pointer to the GPIO object
 * @return  void
 */
void gpio_create_method(gpio_obj_t *p_gpio_obj)
{
    p_gpio_obj->method = &gpio_std_method;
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
 * @brief   Set GPIO pin to HIGH
 * @details Sets the specified GPIO pin to logic HIGH level
 * @param   ctx  Pointer to GPIO context containing port and pin information
 * @return  void
 */
static void msp3519_gpio_set(gpio_ctx_t *ctx)
{
    DL_GPIO_setPins(ctx->hw_cfg.port_base, ctx->hw_cfg.pin_number);
}

/**
 * @brief   Clear GPIO pin to LOW
 * @details Clears the specified GPIO pin to logic LOW level
 * @param   ctx  Pointer to GPIO context containing port and pin information
 * @return  void
 */
static void msp3519_gpio_clear(gpio_ctx_t *ctx)
{
    DL_GPIO_clearPins(ctx->hw_cfg.port_base, ctx->hw_cfg.pin_number);
}

/**
 * @brief   Read GPIO pin state
 * @details Reads the current state of the specified GPIO pin and stores in context
 * @param   ctx  Pointer to GPIO context containing port and pin information
 * @return  void
 */
static void msp3519_gpio_read(gpio_ctx_t *ctx)
{
    ctx->sw_data.value = DL_GPIO_readPins(ctx->hw_cfg.port_base, ctx->hw_cfg.pin_number);
}

/**
 * @brief   Toggle GPIO pin state
 * @details Toggles the current state of the specified GPIO pin
 * @param   ctx  Pointer to GPIO context containing port and pin information
 * @return  void
 */
static void msp3519_gpio_toggle(gpio_ctx_t *ctx)
{
    DL_GPIO_togglePins(ctx->hw_cfg.port_base, ctx->hw_cfg.pin_number);
}


/***************************************************************************************************
 * End of file
 **************************************************************************************************/
