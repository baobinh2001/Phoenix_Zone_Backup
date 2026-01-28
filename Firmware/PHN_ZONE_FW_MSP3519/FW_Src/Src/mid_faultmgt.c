/**
 *******************************************************************************
 * @file    mid_faultmgt.c
 * @brief   Implementation of faultmgt module.
 *
 * @defgroup faultmgt_group faultmgt
 * @ingroup  layer_group
 *
 * @details This file implements the initialization and main process logic of
 *          the faultmgt module. It provides the core functions for
 *          module operation, state management, and interaction with other
 *          layers.
 *
 * @version 1.0.0
 * @date    20/01/2026
 * @author  QuocUy
 *******************************************************************************
 */

 
/*==================================================================================================
 *                                      INCLUDE FILES
 ==================================================================================================*/
/**
 * @brief Include public and private headers.
 */
#include "mid_faultmgt.h"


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
void faultmgt_get_status(state_meas_t *p_state_meas);
void faultmgt_get_mode(void);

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
fault_inst_t fault_inst;
uint32_t     temp_fault_stt;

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
 * @brief   Initialize the faultmgt module
 * @details Detailed description of initialization process
 * @return  void
 */
void faultmgt_init(void)
{
    fault_inst.status = FAULT_STT_INIT_VALUE;
    fault_inst.mode   = FAULT_NONE;
}

void faultmgt_process(state_meas_t *p_state_meas)
{
    faultmgt_get_status(p_state_meas);
    faultmgt_get_mode();
}

void faultmgt_export_to_state(state_fault_t *p_state_fault)
{
    p_state_fault->mode = fault_inst.mode;
}

void faultmgt_log_error(void)
{
    // Implementation here
}

void faultmgt_clear_fault(void)
{
    fault_inst.status = FAULT_STT_INIT_VALUE;
    fault_inst.mode   = FAULT_NONE;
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
void faultmgt_get_status(state_meas_t *p_state_meas)
{
    // if (debounce_condition(FAULT_IS_TEMP1_OTP(p_state_meas->value_15[MEAS_ID_TEMP_1_MCU]), OTP_DEBOUNCE_CYCLES, &fault_inst.obj[FAULT_ID_TEMP_1_OTP].cnt_debounce)) {
    //     temp_fault_stt |= FAULT_OTP_TEMP1;
    // }

    // if (debounce_condition(FAULT_IS_TEMP2_OTP(p_state_meas->value_15[MEAS_ID_TEMP_2_MCU]), OTP_DEBOUNCE_CYCLES, &fault_inst.obj[MEAS_ID_TEMP_2_MCU].cnt_debounce)) {
    //     temp_fault_stt |= FAULT_OTP_TEMP2;
    // }
    
    // if (debounce_condition(FAULT_IS_TEMP3_OTP(p_state_meas->value_15[MEAS_ID_TEMP_3_MCU]), OTP_DEBOUNCE_CYCLES, &fault_inst.obj[MEAS_ID_TEMP_3_MCU].cnt_debounce)) {
    //     temp_fault_stt |= FAULT_OTP_TEMP3;
    // }
    
    // if (debounce_condition(FAULT_IS_TEMP4_OTP(p_state_meas->value_15[MEAS_ID_TEMP_4_MCU]), OTP_DEBOUNCE_CYCLES, &fault_inst.obj[MEAS_ID_TEMP_4_MCU].cnt_debounce)) {
    //     temp_fault_stt |= FAULT_OTP_TEMP4;
    // }

    // if (debounce_condition(FAULT_IS_HUM1_OHP(p_state_meas->value_15[MEAS_ID_HUM_1_MCU]), OHP_DEBOUNCE_CYCLES, &fault_inst.obj[MEAS_ID_HUM_1_MCU].cnt_debounce)) {
    //     temp_fault_stt |= FAULT_OHP_HUM1;
    // }
    
    // if (debounce_condition(FAULT_IS_HUM2_OHP(p_state_meas->value_15[MEAS_ID_HUM_2_MCU]), OHP_DEBOUNCE_CYCLES, &fault_inst.obj[MEAS_ID_HUM_2_MCU].cnt_debounce)) {
    //     temp_fault_stt |= FAULT_OHP_HUM2;
    // }
    
    // if (debounce_condition(FAULT_IS_HUM3_OHP(p_state_meas->value_15[MEAS_ID_HUM_3_MCU]), OHP_DEBOUNCE_CYCLES, &fault_inst.obj[MEAS_ID_HUM_3_MCU].cnt_debounce)) {
    //     temp_fault_stt |= FAULT_OHP_HUM3;
    // }
    
    // if (debounce_condition(FAULT_IS_HUM4_OHP(p_state_meas->value_15[MEAS_ID_HUM_4_MCU]), OHP_DEBOUNCE_CYCLES, &fault_inst.obj[MEAS_ID_HUM_4_MCU].cnt_debounce)) {
    //     temp_fault_stt |= FAULT_OHP_HUM4;
    // }

    if (debounce_condition(FAULT_IS_CURR1_OCP(p_state_meas->value_15[MEAS_ID_CUR_1_BATT]), OCP_DEBOUNCE_CYCLES, &fault_inst.obj[MEAS_ID_CUR_1_BATT].cnt_debounce)) {
        temp_fault_stt |= FAULT_OCP_CURR1;
    }
    
    if (debounce_condition(FAULT_IS_CURR2_OCP(p_state_meas->value_15[MEAS_ID_CUR_2_BATT]), OCP_DEBOUNCE_CYCLES, &fault_inst.obj[MEAS_ID_CUR_2_BATT].cnt_debounce)) {
        temp_fault_stt |= FAULT_OCP_CURR2;
    }
    
    if (debounce_condition(FAULT_IS_CURR3_OCP(p_state_meas->value_15[MEAS_ID_CUR_3_BATT]), OCP_DEBOUNCE_CYCLES, &fault_inst.obj[MEAS_ID_CUR_3_BATT].cnt_debounce)) {
        temp_fault_stt |= FAULT_OCP_CURR3;
    }
    
    if (debounce_condition(FAULT_IS_CURR4_OCP(p_state_meas->value_15[MEAS_ID_CUR_4_BATT]), OCP_DEBOUNCE_CYCLES, &fault_inst.obj[MEAS_ID_CUR_4_BATT].cnt_debounce)) {
        temp_fault_stt |= FAULT_OCP_CURR4;
    }

    if (debounce_condition(FAULT_IS_VOLT1_OVP(p_state_meas->value_15[MEAS_ID_VOL_1_BATT]), OVP_DEBOUNCE_CYCLES, &fault_inst.obj[MEAS_ID_VOL_1_BATT].cnt_debounce)) {
        temp_fault_stt |= FAULT_OVP_VOLT1;
    }
    
    if (debounce_condition(FAULT_IS_VOLT2_OVP(p_state_meas->value_15[MEAS_ID_VOL_2_BATT]), OVP_DEBOUNCE_CYCLES, &fault_inst.obj[MEAS_ID_VOL_2_BATT].cnt_debounce)) {
        temp_fault_stt |= FAULT_OVP_VOLT2;
    }
    
    if (debounce_condition(FAULT_IS_VOLT3_OVP(p_state_meas->value_15[MEAS_ID_VOL_3_BATT]), OVP_DEBOUNCE_CYCLES, &fault_inst.obj[MEAS_ID_VOL_3_BATT].cnt_debounce)) {
        temp_fault_stt |= FAULT_OVP_VOLT3;
    }
    
    if (debounce_condition(FAULT_IS_VOLT4_OVP(p_state_meas->value_15[MEAS_ID_VOL_4_BATT]), OVP_DEBOUNCE_CYCLES, &fault_inst.obj[MEAS_ID_VOL_4_BATT].cnt_debounce)) {
        temp_fault_stt |= FAULT_OVP_VOLT4;
    }

    fault_inst.status = temp_fault_stt;
}


void faultmgt_get_mode(void)
{
    if ((fault_inst.status) & FAULT_LATCH_BITS)
    {
        fault_inst.mode = FAULT_SHUT_DOWN;
    } else if ((fault_inst.status) & FAULT_AUTO_RECOVERY_BITS) {
        fault_inst.mode = FAULT_AUTO_RECOVERY;
    } else fault_inst.mode = FAULT_NONE;
}

/***************************************************************************************************
 * End of file
 **************************************************************************************************/
