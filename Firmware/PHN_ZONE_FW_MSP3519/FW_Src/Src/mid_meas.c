/**
 *******************************************************************************
 * @file    mid_meas.c
 * @brief   Implementation of meas module.
 *
 * @defgroup meas_group meas
 * @ingroup  layer_group
 *
 * @details This file implements the initialization and main process logic of
 *          the meas module. It provides the core functions for
 *          module operation, state management, and interaction with other
 *          layers.
 *
 * @version 1.0.0
 * @date    31/12/2025
 * @author  QuocUy
 *******************************************************************************
 */

 
/*==================================================================================================
 *                                      INCLUDE FILES
 ==================================================================================================*/
/**
 * @brief Include public and private headers.
 */
#include "mid_meas.h"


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
void meas_update_raw_values(void);
void meas_update_values_q15(void);
void meas_update_values_f32(void);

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
meas_inst_t meas_inst;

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
 * @brief   Initialize the meas module
 * @details Detailed description of initialization process
 * @return  void
 */
void meas_init(void)
{
    meas_config_para_q15(&meas_inst.obj[MEAS_ID_VOL_1_BATT], VOL1_SCALE_FACTOR, VOL1_HIGH_LIMIT_SOFT, EMETER_ADC_RESOLUTION);
    meas_config_para_q15(&meas_inst.obj[MEAS_ID_VOL_2_BATT], VOL2_SCALE_FACTOR, VOL2_HIGH_LIMIT_SOFT, EMETER_ADC_RESOLUTION);
    meas_config_para_q15(&meas_inst.obj[MEAS_ID_VOL_3_BATT], VOL3_SCALE_FACTOR, VOL3_HIGH_LIMIT_SOFT, EMETER_ADC_RESOLUTION);
    meas_config_para_q15(&meas_inst.obj[MEAS_ID_VOL_4_BATT], VOL4_SCALE_FACTOR, VOL4_HIGH_LIMIT_SOFT, EMETER_ADC_RESOLUTION);

    meas_config_para_q15(&meas_inst.obj[MEAS_ID_CUR_1_BATT], CUR1_SCALE_FACTOR, CUR1_HIGH_LIMIT_SOFT, EMETER_ADC_RESOLUTION);
    meas_config_para_q15(&meas_inst.obj[MEAS_ID_CUR_2_BATT], CUR2_SCALE_FACTOR, CUR2_HIGH_LIMIT_SOFT, EMETER_ADC_RESOLUTION);
    meas_config_para_q15(&meas_inst.obj[MEAS_ID_CUR_3_BATT], CUR3_SCALE_FACTOR, CUR3_HIGH_LIMIT_SOFT, EMETER_ADC_RESOLUTION);
    meas_config_para_q15(&meas_inst.obj[MEAS_ID_CUR_4_BATT], CUR4_SCALE_FACTOR, CUR4_HIGH_LIMIT_SOFT, EMETER_ADC_RESOLUTION);

    meas_config_para_f32(&meas_inst.obj[MEAS_ID_TEMP_1_MCU], TEMP1_GAIN_F32, TEMP1_OFFSET_F32, ADC_RESOLUTION);
    meas_config_para_f32(&meas_inst.obj[MEAS_ID_TEMP_2_MCU], TEMP2_GAIN_F32, TEMP2_OFFSET_F32, ADC_RESOLUTION);
    meas_config_para_f32(&meas_inst.obj[MEAS_ID_TEMP_3_MCU], TEMP3_GAIN_F32, TEMP3_OFFSET_F32, ADC_RESOLUTION);
    meas_config_para_f32(&meas_inst.obj[MEAS_ID_TEMP_4_MCU], TEMP4_GAIN_F32, TEMP4_OFFSET_F32, ADC_RESOLUTION);

    meas_config_para_f32(&meas_inst.obj[MEAS_ID_HUM_1_MCU], HUM1_GAIN_F32, HUM1_OFFSET_F32, ADC_RESOLUTION);
    meas_config_para_f32(&meas_inst.obj[MEAS_ID_HUM_2_MCU], HUM2_GAIN_F32, HUM2_OFFSET_F32, ADC_RESOLUTION);
    meas_config_para_f32(&meas_inst.obj[MEAS_ID_HUM_3_MCU], HUM3_GAIN_F32, HUM3_OFFSET_F32, ADC_RESOLUTION);
    meas_config_para_f32(&meas_inst.obj[MEAS_ID_HUM_4_MCU], HUM4_GAIN_F32, HUM4_OFFSET_F32, ADC_RESOLUTION);    
}

void meas_get_adc_value(void)
{
    adc_get_value();
    adc_export_to_meas(&meas_inst.adc_value);
}

void meas_get_emeter_value(void)
{
    emeter_export_to_meas(&meas_inst.emeter_value);
}

void meas_process(void)
{
    meas_update_raw_values();
    meas_update_values_q15();
    // meas_update_values_f32();
}

void meas_export_to_state(state_meas_t *p_state_meas)
{
    // p_state_meas->value_15[MEAS_ID_TEMP_1_MCU] = meas_inst.obj[MEAS_ID_TEMP_1_MCU].value_q15;
    // p_state_meas->value_15[MEAS_ID_TEMP_2_MCU] = meas_inst.obj[MEAS_ID_TEMP_2_MCU].value_q15;
    // p_state_meas->value_15[MEAS_ID_TEMP_3_MCU] = meas_inst.obj[MEAS_ID_TEMP_3_MCU].value_q15;
    // p_state_meas->value_15[MEAS_ID_TEMP_4_MCU] = meas_inst.obj[MEAS_ID_TEMP_4_MCU].value_q15;  

    // p_state_meas->value_15[MEAS_ID_HUM_1_MCU]  = meas_inst.obj[MEAS_ID_HUM_1_MCU].value_q15;
    // p_state_meas->value_15[MEAS_ID_HUM_2_MCU]  = meas_inst.obj[MEAS_ID_HUM_2_MCU].value_q15;
    // p_state_meas->value_15[MEAS_ID_HUM_3_MCU]  = meas_inst.obj[MEAS_ID_HUM_3_MCU].value_q15;
    // p_state_meas->value_15[MEAS_ID_HUM_4_MCU]  = meas_inst.obj[MEAS_ID_HUM_4_MCU].value_q15;

    // p_state_meas->value_15[MEAS_ID_VOL_1_BATT] = meas_inst.obj[MEAS_ID_VOL_1_BATT].value_q15;
    // p_state_meas->value_15[MEAS_ID_VOL_2_BATT] = meas_inst.obj[MEAS_ID_VOL_2_BATT].value_q15;
    // p_state_meas->value_15[MEAS_ID_VOL_3_BATT] = meas_inst.obj[MEAS_ID_VOL_3_BATT].value_q15;
    // p_state_meas->value_15[MEAS_ID_VOL_4_BATT] = meas_inst.obj[MEAS_ID_VOL_4_BATT].value_q15;
    
    // p_state_meas->value_15[MEAS_ID_CUR_1_BATT] = meas_inst.obj[MEAS_ID_CUR_1_BATT].value_q15;
    // p_state_meas->value_15[MEAS_ID_CUR_2_BATT] = meas_inst.obj[MEAS_ID_CUR_2_BATT].value_q15;
    // p_state_meas->value_15[MEAS_ID_CUR_3_BATT] = meas_inst.obj[MEAS_ID_CUR_3_BATT].value_q15;
    // p_state_meas->value_15[MEAS_ID_CUR_4_BATT] = meas_inst.obj[MEAS_ID_CUR_4_BATT].value_q15;

    for (int i = 0; i < MEAS_ID_MAX; i++) {
        p_state_meas->value_15[i] = meas_inst.obj[i].value_q15;
	}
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
void meas_update_raw_values(void)
{
    meas_inst.obj[MEAS_ID_TEMP_1_MCU].raw = meas_inst.adc_value.value[ADC_ID_TEMP_1];
    meas_inst.obj[MEAS_ID_TEMP_2_MCU].raw = meas_inst.adc_value.value[ADC_ID_TEMP_2];
    meas_inst.obj[MEAS_ID_TEMP_3_MCU].raw = meas_inst.adc_value.value[ADC_ID_TEMP_3];
    meas_inst.obj[MEAS_ID_TEMP_4_MCU].raw = meas_inst.adc_value.value[ADC_ID_TEMP_4];

    meas_inst.obj[MEAS_ID_HUM_1_MCU].raw  = meas_inst.adc_value.value[ADC_ID_HUMIDITY_1];
    meas_inst.obj[MEAS_ID_HUM_2_MCU].raw  = meas_inst.adc_value.value[ADC_ID_HUMIDITY_2];
    meas_inst.obj[MEAS_ID_HUM_3_MCU].raw  = meas_inst.adc_value.value[ADC_ID_HUMIDITY_3];
    meas_inst.obj[MEAS_ID_HUM_4_MCU].raw  = meas_inst.adc_value.value[ADC_ID_HUMIDITY_4];

    meas_inst.obj[MEAS_ID_CUR_1_BATT].raw = meas_inst.emeter_value.value[EMETER_ID_CUR_1];
    meas_inst.obj[MEAS_ID_CUR_2_BATT].raw = meas_inst.emeter_value.value[EMETER_ID_CUR_2];
    meas_inst.obj[MEAS_ID_CUR_3_BATT].raw = meas_inst.emeter_value.value[EMETER_ID_CUR_3];
    meas_inst.obj[MEAS_ID_CUR_4_BATT].raw = meas_inst.emeter_value.value[EMETER_ID_CUR_4];

    meas_inst.obj[MEAS_ID_VOL_1_BATT].raw = meas_inst.emeter_value.value[EMETER_ID_VOL_1];
    meas_inst.obj[MEAS_ID_VOL_2_BATT].raw = meas_inst.emeter_value.value[EMETER_ID_VOL_2];
    meas_inst.obj[MEAS_ID_VOL_3_BATT].raw = meas_inst.emeter_value.value[EMETER_ID_VOL_3];
    meas_inst.obj[MEAS_ID_VOL_4_BATT].raw = meas_inst.emeter_value.value[EMETER_ID_VOL_4];
}

 void meas_update_values_q15(void)
{
    meas_get_value_q15(&meas_inst.obj[MEAS_ID_TEMP_1_MCU]);
    meas_get_value_q15(&meas_inst.obj[MEAS_ID_TEMP_2_MCU]);
    meas_get_value_q15(&meas_inst.obj[MEAS_ID_TEMP_3_MCU]);
    meas_get_value_q15(&meas_inst.obj[MEAS_ID_TEMP_4_MCU]);

    meas_get_value_q15(&meas_inst.obj[MEAS_ID_HUM_1_MCU]);
    meas_get_value_q15(&meas_inst.obj[MEAS_ID_HUM_2_MCU]);
    meas_get_value_q15(&meas_inst.obj[MEAS_ID_HUM_3_MCU]);
    meas_get_value_q15(&meas_inst.obj[MEAS_ID_HUM_4_MCU]);

    meas_get_value_q15(&meas_inst.obj[MEAS_ID_CUR_1_BATT]);
    meas_get_value_q15(&meas_inst.obj[MEAS_ID_CUR_2_BATT]);
    meas_get_value_q15(&meas_inst.obj[MEAS_ID_CUR_3_BATT]);
    meas_get_value_q15(&meas_inst.obj[MEAS_ID_CUR_4_BATT]);

    meas_get_value_q15(&meas_inst.obj[MEAS_ID_VOL_1_BATT]);
    meas_get_value_q15(&meas_inst.obj[MEAS_ID_VOL_2_BATT]);
    meas_get_value_q15(&meas_inst.obj[MEAS_ID_VOL_3_BATT]);
    meas_get_value_q15(&meas_inst.obj[MEAS_ID_VOL_4_BATT]);
}

void meas_update_values_f32(void)
{
    meas_get_value_f32(&meas_inst.obj[MEAS_ID_TEMP_1_MCU]);
    meas_get_value_f32(&meas_inst.obj[MEAS_ID_TEMP_2_MCU]);
    meas_get_value_f32(&meas_inst.obj[MEAS_ID_TEMP_3_MCU]);
    meas_get_value_f32(&meas_inst.obj[MEAS_ID_TEMP_4_MCU]);

    meas_get_value_f32(&meas_inst.obj[MEAS_ID_HUM_1_MCU]);
    meas_get_value_f32(&meas_inst.obj[MEAS_ID_HUM_2_MCU]);
    meas_get_value_f32(&meas_inst.obj[MEAS_ID_HUM_3_MCU]);
    meas_get_value_f32(&meas_inst.obj[MEAS_ID_HUM_4_MCU]);

    meas_get_value_f32(&meas_inst.obj[MEAS_ID_CUR_1_BATT]);
    meas_get_value_f32(&meas_inst.obj[MEAS_ID_CUR_2_BATT]);
    meas_get_value_f32(&meas_inst.obj[MEAS_ID_CUR_3_BATT]);
    meas_get_value_f32(&meas_inst.obj[MEAS_ID_CUR_4_BATT]);

    meas_get_value_f32(&meas_inst.obj[MEAS_ID_VOL_1_BATT]);
    meas_get_value_f32(&meas_inst.obj[MEAS_ID_VOL_2_BATT]);
    meas_get_value_f32(&meas_inst.obj[MEAS_ID_VOL_3_BATT]);
    meas_get_value_f32(&meas_inst.obj[MEAS_ID_VOL_4_BATT]);
}

/***************************************************************************************************
 * End of file
 **************************************************************************************************/
