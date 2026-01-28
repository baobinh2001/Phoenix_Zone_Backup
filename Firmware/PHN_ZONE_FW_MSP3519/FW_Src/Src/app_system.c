/**
 *******************************************************************************
 * @file    app_system.c
 * @brief   Implementation of system module.
 *
 * @defgroup system_group system
 * @ingroup  layer_group
 *
 * @details This file implements the initialization and main process logic of
 *          the system module. It provides the core functions for
 *          module operation, state management, and interaction with other
 *          layers.
 *
 * @version 1.0.0
 * @date    24/12/2025
 * @author  QuocUy
 *******************************************************************************
 */

 
/*==================================================================================================
 *                                      INCLUDE FILES
 ==================================================================================================*/
/**
 * @brief Include public and private headers.
 */
#include "app_system.h"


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
#define DEBUG_MODE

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
uint32_t begin = 0;
uint32_t end = 0;
uint32_t elapsed = 0;
uint32_t elapsed_max = 0;
uint16_t cnt_sample_10ms = 0;
uint16_t cnt_sample_1s = 0;
uint16_t cnt_sample_2s = 0;
uint16_t cnt_sample_5s = 0;

// Emeter variables
int index_channel_emeter = 0;


// CAN variables
bool flag_start_trans_spi = false;
bool flag_start_trans_can = false;
bool flag_start_trans_can_iso = false;
uint8_t can_tx_buffer = 3;
uint8_t can_iso_tx_buffer = 5;

bool flag_enable_check_fault = false;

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
 * @brief   Function description
 * @param   parameter description
 * @return  return value description
 */
void sys_initialization(void)
{
    gpio_init();
    adc_init();
    pwm_init();
    spi_init();
    can_init();

    indi_init();
    emeter_init();
    meas_init();
    faultmgt_init();
    peri_init();
    gw_init();
    chg_init();
    bat_init();

    state_init();
    
    DL_Timer_startCounter(TIMER_INST);
    isr_init();
}

/*
    Total time = 80M / 10kHz = 8000 cycles
    

    Additional time execute when using for loop: 3.5 cycle/statement
*/
void sys_interrupt_service_routine(void)
{
     // Get counter to measure time execute
    begin = DL_TimerG_getTimerCount(TIMER_INST);
    
    // Heart beat LED
    indi_process(INDI_ID_LED_1);
    
    // Measurement module
    meas_get_adc_value();
    meas_get_emeter_value();
    meas_process();
    meas_export_to_state(&state_inst.data.meas);

    // Fault Management module
    if (flag_enable_check_fault == true) {
        // faultmgt_process(&state_inst.data.meas);
        // faultmgt_export_to_state(&state_inst.data.fault);
    }

    // State management module
    state_update_state(&state_inst);

    gw_inst.tx_msg = state_inst.data.gw.chg_pms;
    
    if (cnt_sample_10ms++ >= 100)
    {
        cnt_sample_10ms = 0;
        flag_start_trans_spi = true;
    }

    if (cnt_sample_1s++ >= CNT_1S) {
        cnt_sample_1s = 0;
        flag_enable_check_fault = true;
    }

    if (cnt_sample_2s++ >= CNT_2S)
    {
        state_inst.data.flag_trans_to_gw = true;
        cnt_sample_2s = 0;
    }

    // Get counter to measure time execute
    end = DL_TimerG_getTimerCount(TIMER_INST);
    elapsed = end - begin;
    if ((elapsed > elapsed_max) && (end > begin)) {
        elapsed_max = elapsed;
    }
}

void sys_infinite_loop(void)
{
    #ifdef DEBUG_MODE
    // Monitor system through UART
    snprintf(debug_buffer, sizeof(debug_buffer),
        "F: %lu|"
        "1:I=%u-%.2f;V=%u-%.2f|"
        "2:I=%u-%.2f;V=%u-%.2f|"
        "3:I=%u-%.2f;V=%u-%.2f|"
        "4:I=%u-%.2f;V=%u-%.2f\r\n",
        fault_inst.status, 
        emeter_inst.obj[EMETER_ID_CUR_1].value,
        meas_inst.obj[MEAS_ID_CUR_1_BATT].value_f32,
        emeter_inst.obj[EMETER_ID_VOL_1].value,
        meas_inst.obj[MEAS_ID_VOL_1_BATT].value_f32,
        emeter_inst.obj[EMETER_ID_CUR_2].value,
        meas_inst.obj[MEAS_ID_CUR_2_BATT].value_f32,
        emeter_inst.obj[EMETER_ID_VOL_2].value,
        meas_inst.obj[MEAS_ID_VOL_2_BATT].value_f32,
        emeter_inst.obj[EMETER_ID_CUR_3].value,
        meas_inst.obj[MEAS_ID_CUR_3_BATT].value_f32,
        emeter_inst.obj[EMETER_ID_VOL_3].value,
        meas_inst.obj[MEAS_ID_VOL_3_BATT].value_f32,
        emeter_inst.obj[EMETER_ID_CUR_4].value,
        meas_inst.obj[MEAS_ID_CUR_4_BATT].value_f32,
        emeter_inst.obj[EMETER_ID_VOL_4].value,
        meas_inst.obj[MEAS_ID_VOL_4_BATT].value_f32);

    for (uint8_t i = 0; debug_buffer[i] != '\0'; i++)
    {
        DL_UART_Main_transmitData(UART_DEBUG_INST, debug_buffer[i]);
        delay_cycles(100000);
    }

    meas_update_values_f32();
    #endif

    // Handle emeter communication
    if (flag_start_trans_spi == true)
    {
        emeter_update_value(index_channel_emeter);
        if (index_channel_emeter++ > EMETER_ID_MAX - 2) {
            index_channel_emeter = 0;
        }
        flag_start_trans_spi = false;
    }

    // Handle gateway communication
    if (state_inst.data.flag_trans_to_gw == true)
    {
        gw_transmit_msg();
        state_inst.data.flag_trans_to_gw = false;
    }
    gw_recv_msg();

    // Handle charger communication
    if (state_inst.data.flag_trans_to_chg == true)
    {
        chg_transmit_msg();
        state_inst.data.flag_trans_to_chg = false;
    }
    chg_recv_msg();

    // Handle battery communication
    if (state_inst.data.flag_trans_to_chg == true)
    {
        bat_transmit_msg();
        state_inst.data.flag_trans_to_chg = false;
    }
    bat_recv_msg();


    // ! Develop area
    
}

void sys_restart(void)
{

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


/***************************************************************************************************
 * End of file
 **************************************************************************************************/
