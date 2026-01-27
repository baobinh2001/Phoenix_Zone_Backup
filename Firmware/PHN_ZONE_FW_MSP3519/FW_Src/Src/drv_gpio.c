/**
 *******************************************************************************
 * @file    drv_gpio.c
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
#include "drv_gpio.h"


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
void gpio_config_hw(gpio_obj_t* p_gpio_obj, GPIO_Regs* port_base, uint32_t pin_number);
void gpio_config(gpio_id_e id, GPIO_Regs* port_base, uint32_t pin_number);
void gpio_config_fw(gpio_obj_t* p_gpio_obj, gpio_id_e id);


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
gpio_obj_t gpio_inst[GPIO_ID_MAX];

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
 * @brief   Initialize the gpio module
 * @details Detailed description of initialization process
 * @return  void
 */
void gpio_init(void)
{
    // Create method and context for gpio object
	for (int i = 0; i < GPIO_ID_MAX; i++) {
		gpio_create_method(&gpio_inst[i]);
	}

    gpio_config(GPIO_ID_RL_LOCKER_1, CTRL_RL_CTRL_RL_L1_PORT, CTRL_RL_CTRL_RL_L1_PIN);
    gpio_config(GPIO_ID_RL_LOCKER_2, CTRL_RL_CTRL_RL_L2_PORT, CTRL_RL_CTRL_RL_L2_PIN);
    gpio_config(GPIO_ID_RL_LOCKER_3, CTRL_RL_CTRL_RL_L3_PORT, CTRL_RL_CTRL_RL_L3_PIN);
    gpio_config(GPIO_ID_RL_LOCKER_4, CTRL_RL_CTRL_RL_L4_PORT, CTRL_RL_CTRL_RL_L4_PIN);
    gpio_config(GPIO_ID_LED_MCU_1, MCU_LED_PORT, MCU_LED_MCU_LED_1_PIN);
    gpio_config(GPIO_ID_LED_MCU_2, MCU_LED_PORT, MCU_LED_MCU_LED_2_PIN);
    gpio_config(GPIO_ID_LED_1_R, DL_DL_1_R_PORT, DL_DL_1_R_PIN);
    gpio_config(GPIO_ID_LED_2_R, DL_DL_2_R_PORT, DL_DL_2_R_PIN);
    gpio_config(GPIO_ID_LED_3_R, DL_DL_3_R_PORT, DL_DL_3_R_PIN);
    gpio_config(GPIO_ID_LED_4_R, DL_DL_4_R_PORT, DL_DL_4_R_PIN);
    gpio_config(GPIO_ID_LED_1_G, DL_DL_1_G_PORT, DL_DL_1_G_PIN);
    gpio_config(GPIO_ID_LED_2_G, DL_DL_2_G_PORT, DL_DL_2_G_PIN);
    gpio_config(GPIO_ID_LED_3_G, DL_DL_3_G_PORT, DL_DL_3_G_PIN);
    gpio_config(GPIO_ID_LED_4_G, DL_DL_4_G_PORT, DL_DL_4_G_PIN);
    gpio_config(GPIO_ID_RL_CHG_1, MCU_RL_MCU_RL1_PORT, MCU_RL_MCU_RL1_PIN);
    gpio_config(GPIO_ID_RL_CHG_2, MCU_RL_MCU_RL2_PORT, MCU_RL_MCU_RL2_PIN);
    gpio_config(GPIO_ID_RL_CHG_3, MCU_RL_MCU_RL3_PORT, MCU_RL_MCU_RL3_PIN);
    gpio_config(GPIO_ID_RL_CHG_4, MCU_RL_MCU_RL4_PORT, MCU_RL_MCU_RL4_PIN);
    gpio_config(GPIO_ID_RS485_RE, RS485_PORT, RS485_GPIO_RE_PIN);
    gpio_config(GPIO_ID_RS485_DE, RS485_PORT, RS485_GPIO_DE_PIN);
    gpio_config(GPIO_ID_LOCK_STATUS_1, LOCK_STT_LOCK_STT_01_PORT, LOCK_STT_LOCK_STT_01_PIN);
    gpio_config(GPIO_ID_LOCK_STATUS_2, LOCK_STT_LOCK_STT_02_PORT, LOCK_STT_LOCK_STT_02_PIN);
    gpio_config(GPIO_ID_LOCK_STATUS_3, LOCK_STT_LOCK_STT_03_PORT, LOCK_STT_LOCK_STT_03_PIN);
    gpio_config(GPIO_ID_LOCK_STATUS_4, LOCK_STT_LOCK_STT_04_PORT, LOCK_STT_LOCK_STT_04_PIN);
    gpio_config(GPIO_ID_SPI_CS, GPIO_SPI_PORT, GPIO_SPI_CS_PIN);

    // gpio_set_pin(GPIO_ID_LED_MCU_2);
}

void gpio_set_pin(gpio_id_e id)
{
    gpio_inst[id].method->set(&gpio_inst[id].ctx);
}

void gpio_clear_pin(gpio_id_e id)
{
    gpio_inst[id].method->clear(&gpio_inst[id].ctx);
}

void gpio_toggle_pin(gpio_id_e id)
{
    gpio_inst[id].method->toggle(&gpio_inst[id].ctx);
}

uint16_t gpio_read_pin(gpio_id_e id)
{
    gpio_inst[id].method->read(&gpio_inst[id].ctx);
    if (gpio_inst[id].ctx.sw_data.value != 0) {
        return 1;
    } else return 0;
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
void gpio_config_hw(gpio_obj_t* p_gpio_obj, GPIO_Regs* port_base, uint32_t pin_number)
{
    p_gpio_obj->ctx.hw_cfg.port_base  = port_base;
    p_gpio_obj->ctx.hw_cfg.pin_number = pin_number;
}

void gpio_config(gpio_id_e id, GPIO_Regs* port_base, uint32_t pin_number)
{
    gpio_inst[id].ctx.id = id;
    gpio_inst[id].ctx.hw_cfg.port_base  = port_base;
    gpio_inst[id].ctx.hw_cfg.pin_number = pin_number;    
}

void gpio_config_fw(gpio_obj_t* p_gpio_obj, gpio_id_e id)
{
    p_gpio_obj->ctx.id = id;
}

/***************************************************************************************************
 * End of file
 **************************************************************************************************/
