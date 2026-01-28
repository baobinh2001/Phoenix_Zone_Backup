/**
 *******************************************************************************
 * @file    drv_adc.c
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
#include "drv_adc.h"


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
// void adc_config_hw(adc_obj_t* p_adc_obj, adc_Regs* port_base, uint32_t pin_number);
void adc_config(adc_id_e id, ADC12_Regs* adc_reg , DL_ADC12_MEM_IDX mem_index);
// void adc_config_fw(adc_obj_t* p_adc_obj, adc_id_e id);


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
adc_obj_t adc_inst[ADC_ID_MAX];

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
 * @brief   Initialize the adc module
 * @details Detailed description of initialization process
 * @return  void
 */
void adc_init(void)
{
    // Create method and context for adc object
	for (int i = 0; i < ADC_ID_MAX; i++) {
		adc_create_method(&adc_inst[i]);
	}

    adc_config(ADC_ID_TEMP_1, ADC1, ADC1_ADCMEM_TEMP1_MCU);
    adc_config(ADC_ID_TEMP_2, ADC0, ADC0_ADCMEM_TEMP2_MCU);
    adc_config(ADC_ID_TEMP_3, ADC0, ADC0_ADCMEM_TEMP3_MCU);
    adc_config(ADC_ID_TEMP_4, ADC0, ADC0_ADCMEM_TEMP4_MCU);
    adc_config(ADC_ID_HUMIDITY_1, ADC1, ADC1_ADCMEM_HUM1_MCU);
    adc_config(ADC_ID_HUMIDITY_2, ADC1, ADC1_ADCMEM_HUM2_MCU);
    adc_config(ADC_ID_HUMIDITY_3, ADC1, ADC1_ADCMEM_HUM3_MCU);
    adc_config(ADC_ID_HUMIDITY_4, ADC1, ADC1_ADCMEM_HUM4_MCU);

    adc_start_conversion();
}

void adc_start_conversion(void)
{
    for (int i = 0; i < ADC_ID_MAX; i++) {
		adc_inst[i].method->start_cnv(&adc_inst[i].ctx);
	}
}

void adc_get_value(void)
{
    for (int i = 0; i < ADC_ID_MAX; i++) {
		adc_inst[i].method->get_value(&adc_inst[i].ctx);
	}
}

void adc_export_to_meas(meas_adc_t *p_meas_adc)
{
    for (int i = 0; i < ADC_ID_MAX; i++) {
        p_meas_adc->value[i] = adc_inst[i].ctx.sw_data.value;
	}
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
// void adc_config_hw(adc_obj_t* p_adc_obj, adc_Regs* port_base, uint32_t pin_number)
// {
//     p_adc_obj->ctx.hw_cfg.port_base  = port_base;
//     p_adc_obj->ctx.hw_cfg.pin_number = pin_number;
// }

void adc_config(adc_id_e id, ADC12_Regs* adc_reg , DL_ADC12_MEM_IDX mem_index)
{
    adc_inst[id].ctx.id = id;
    adc_inst[id].ctx.hw_cfg.adc_reg = adc_reg;
    adc_inst[id].ctx.hw_cfg.mem_index = mem_index;
}

// void adc_config_fw(adc_obj_t* p_adc_obj, adc_id_e id)
// {
//     p_adc_obj->ctx.id = id;
// }

/***************************************************************************************************
 * End of file
 **************************************************************************************************/
