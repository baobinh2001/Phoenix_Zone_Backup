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
void ut_doorlight_init(void);
void ut_doorlight_blink(door_light_id_e id);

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

// Emeter variables
int index_channel_emeter = 0;
bool flag_start_trans_spi = false;

// CAN variables
bool flag_start_trans_can = false;

// HW Unit Test variables
door_light_id_e ut_doorlight_id = DOOR_LIGHT_1;     // Door light ID for hardware unit testing

gpio_id_e ut_relay_id = GPIO_CTRL_RL_L1;            // Relay GPIO ID for hardware unit testing

uint8_t ut_can_tx_buffer = 3;                       // CAN transmit data for Gateway Module communication
uint8_t ut_can_iso_tx_buffer = 3;                   // CAN transmit data for Charger & Battery Module communication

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
    peri_init();

    ut_doorlight_init();
    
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
    indi_process(INDI_LED1);
    
    // Measurement module
    meas_get_adc_value();
    meas_get_emeter_value();
    meas_process();
    meas_export_to_state(&state_inst.data.meas);


    if (cnt_sample_10ms++ >= 100)
    {
        cnt_sample_10ms = 0;
        flag_start_trans_spi = true;
    }

    if (cnt_sample_1s++ >= CNT_1S) {
        gpio_toggle_pin(ut_relay_id);
        ut_doorlight_blink(ut_doorlight_id);
        cnt_sample_1s = 0;
    }

    if (cnt_sample_2s++ >= CNT_2S) {
        cnt_sample_2s = 0;
        flag_start_trans_can = true;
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
    // Monitor system through UART
    snprintf(debug_buffer, sizeof(debug_buffer), "%u,%u ,%u ,%u ,%ld ,%ld ,%ld ,%ld\r\n", 
        emeter_inst.obj[EMETER_CUR_1].value,
        emeter_inst.obj[EMETER_CUR_1].recv_msg[0],
        emeter_inst.obj[EMETER_CUR_1].recv_msg[1],
        emeter_inst.obj[EMETER_CUR_1].recv_msg[2],
        adc_inst[ADC_TEMP1].ctx.sw_data.value,
        adc_inst[ADC_TEMP2].ctx.sw_data.value,
        adc_inst[ADC_TEMP3].ctx.sw_data.value,
        adc_inst[ADC_TEMP4].ctx.sw_data.value);

    for (uint8_t i = 0; debug_buffer[i] != '\0'; i++)
    {
        DL_UART_Main_transmitData(UART_DEBUG_INST, debug_buffer[i]);
        delay_cycles(100000);
    }

    if (flag_start_trans_spi == true)
    {
        emeter_update_value(index_channel_emeter);
        if (index_channel_emeter++ > EMETER_CHANNEL_ID_MAX - 2) {
            index_channel_emeter = 0;
        }
        flag_start_trans_spi = false;
    }

    if (flag_start_trans_can == true)
    {
        can_transmit_msg(CAN_ID_GATEWAY, ut_can_tx_buffer);
        can_transmit_msg(CAN_ID_CHG_BATT, ut_can_iso_tx_buffer);
        flag_start_trans_can = false;
    }
    
    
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
void ut_doorlight_init(void)
{
    gpio_set_pin(GPIO_DL_1_G);
    gpio_set_pin(GPIO_DL_2_G);
    gpio_set_pin(GPIO_DL_3_G);
    gpio_set_pin(GPIO_DL_4_G);
}

void ut_doorlight_blink(door_light_id_e id)
{
    switch (id)
    {
    case DOOR_LIGHT_1:
        gpio_toggle_pin(GPIO_DL_1_R);
        gpio_toggle_pin(GPIO_DL_1_G);
        break;

    case DOOR_LIGHT_2:
        gpio_toggle_pin(GPIO_DL_2_R);
        gpio_toggle_pin(GPIO_DL_2_G);
        break;

    case DOOR_LIGHT_3:
        gpio_toggle_pin(GPIO_DL_3_R);
        gpio_toggle_pin(GPIO_DL_3_G);
        break;

    case DOOR_LIGHT_4:
        gpio_toggle_pin(GPIO_DL_4_R);
        gpio_toggle_pin(GPIO_DL_4_G);
        break;
    
    default:
        break;
    }
}
/***************************************************************************************************
 * End of file
 **************************************************************************************************/
