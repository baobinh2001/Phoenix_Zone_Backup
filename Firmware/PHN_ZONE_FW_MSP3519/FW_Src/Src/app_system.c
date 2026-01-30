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
void test_update_fan_spd(fan_id_e id, uint8_t *p_index);
void test_update_doorlight(door_light_id_e id, uint8_t *p_index);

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
bool flag_start_trans_spi = false;

// CAN variables
bool flag_start_trans_can = false;
uint8_t can_tx_buffer = 3;
uint8_t can_iso_tx_buffer = 5;

// Fan variables
uint8_t index_fan_1 = 0;
uint8_t index_fan_2 = 0;
uint8_t index_fan_3 = 0;
uint8_t index_fan_4 = 0;

uint8_t index_dl_1 = 0;
uint8_t index_dl_2 = 0;
uint8_t index_dl_3 = 0;
uint8_t index_dl_4 = 0;

bool flag_test_all_relays = false;
bool flag_test_doorlight  = false;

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

    pwm_enable(PWM_ID_FAN_1);
    pwm_enable(PWM_ID_FAN_2);
    pwm_enable(PWM_ID_FAN_3);
    pwm_enable(PWM_ID_FAN_4);

    peri_turn_on_relay(RELAY_ID_CHG_1);
    peri_turn_on_relay(RELAY_ID_CHG_2);
    peri_turn_on_relay(RELAY_ID_CHG_3);
    peri_turn_on_relay(RELAY_ID_CHG_4);
    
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
    faultmgt_process(&state_inst.data.meas);
    faultmgt_export_to_state(&state_inst.data.fault);

    if (state_inst.data.fault.mode == FAULT_AUTO_RECOVERY) {
        peri_turn_off_relay(RELAY_ID_CHG_1);
        peri_turn_off_relay(RELAY_ID_CHG_2);
        peri_turn_off_relay(RELAY_ID_CHG_3);
        peri_turn_off_relay(RELAY_ID_CHG_4);
        gpio_set_pin(GPIO_ID_LED_2_R);
        gpio_set_pin(GPIO_ID_LED_MCU_2);
    }
    
    if (cnt_sample_10ms++ >= 100)
    {
        cnt_sample_10ms = 0;
        flag_start_trans_spi = true;
    }

    if (cnt_sample_1s++ >= CNT_1S) {
        cnt_sample_1s = 0;

        // Update duty of PWM for fan control
        test_update_fan_spd(FAN_ID_1, &index_fan_1);
        test_update_fan_spd(FAN_ID_2, &index_fan_2);
        test_update_fan_spd(FAN_ID_3, &index_fan_3);
        test_update_fan_spd(FAN_ID_4, &index_fan_4);

        if (flag_test_doorlight == true) {
            // Blink LED to test door light
            test_update_doorlight(DOOR_LIGHT_ID_1, &index_dl_1);
            test_update_doorlight(DOOR_LIGHT_ID_2, &index_dl_2);
            test_update_doorlight(DOOR_LIGHT_ID_3, &index_dl_3);
            test_update_doorlight(DOOR_LIGHT_ID_4, &index_dl_4);
        }

        // Blink GPIO relay to test relay
        if (flag_test_all_relays == true) {                 // Init value for flag_test_all_relays = true to test relay
            gpio_toggle_pin(GPIO_ID_RL_CHG_1);
            gpio_toggle_pin(GPIO_ID_RL_CHG_2);
            gpio_toggle_pin(GPIO_ID_RL_CHG_3);
            gpio_toggle_pin(GPIO_ID_RL_CHG_4);
        }
    }

    if (cnt_sample_2s++ >= CNT_2S) {
        cnt_sample_2s = 0;
        flag_start_trans_can = true;
    }

    if (cnt_sample_5s++ >= CNT_5S) {
        cnt_sample_5s = 0;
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
    snprintf(debug_buffer, sizeof(debug_buffer),
        "F:%lu|"
        "1:I=%u-%.2f;V=%u-%.2f|"
        "2:I=%u-%.2f;V=%u-%.2f|"
        "3:I=%u-%.2f;V=%u-%.2f|"
        "4:I=%u-%.2f;V=%u-%.2f|"
        "1:T=%u-%.2f;H=%u-%.2f|"
        "2:T=%u-%.2f;H=%u-%.2f|"
        "3:T=%u-%.2f;H=%u-%.2f|"
        "4:T=%u-%.2f;H=%u-%.2f\r\n",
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
        meas_inst.obj[MEAS_ID_VOL_4_BATT].value_f32,
        
        adc_inst[ADC_ID_TEMP_1].ctx.sw_data.value,
        meas_inst.obj[MEAS_ID_TEMP_1_MCU].value_f32,
        adc_inst[ADC_ID_TEMP_2].ctx.sw_data.value,
        meas_inst.obj[MEAS_ID_TEMP_2_MCU].value_f32,
        adc_inst[ADC_ID_TEMP_3].ctx.sw_data.value,
        meas_inst.obj[MEAS_ID_TEMP_3_MCU].value_f32,
        adc_inst[ADC_ID_TEMP_4].ctx.sw_data.value,
        meas_inst.obj[MEAS_ID_TEMP_4_MCU].value_f32,
        adc_inst[ADC_ID_HUMIDITY_1].ctx.sw_data.value,
        meas_inst.obj[MEAS_ID_HUM_1_MCU].value_f32,
        adc_inst[ADC_ID_HUMIDITY_2].ctx.sw_data.value,
        meas_inst.obj[MEAS_ID_HUM_2_MCU].value_f32,
        adc_inst[ADC_ID_HUMIDITY_3].ctx.sw_data.value,
        meas_inst.obj[MEAS_ID_HUM_3_MCU].value_f32,
        adc_inst[ADC_ID_HUMIDITY_4].ctx.sw_data.value,
        meas_inst.obj[MEAS_ID_HUM_4_MCU].value_f32);

    for (uint8_t i = 0; debug_buffer[i] != '\0'; i++)
    {
        DL_UART_Main_transmitData(UART_DEBUG_INST, debug_buffer[i]);
        delay_cycles(100000);
    }

    meas_update_values_f32();

    if (flag_start_trans_spi == true)
    {
        emeter_update_value(index_channel_emeter);
        if (index_channel_emeter++ > EMETER_ID_MAX - 2) {
            index_channel_emeter = 0;
        }
        flag_start_trans_spi = false;
    }

    if (flag_start_trans_can == true)
    {
        can_transmit_msg(CAN_ID_GATEWAY, can_tx_buffer);
        can_transmit_msg(CAN_ID_CHARGER_BATT, can_iso_tx_buffer);
        flag_start_trans_can = false;
    }
    can_receive_msg(CAN_ID_GATEWAY, &can_tx_buffer);
    can_receive_msg(CAN_ID_CHARGER_BATT, &can_iso_tx_buffer);
        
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
void test_update_fan_spd(fan_id_e id, uint8_t *p_index)
{
    if ((*p_index)++ >= 1) {
        *p_index = 0;
    }

    switch (*p_index)
    {
    case 0:
        peri_update_fan_speed(id, FAN_SPD_ZERO);
        break;

    case 1:
        peri_update_fan_speed(id, FAN_SPD_ULTRA_FAST);
        break;

    default:
        peri_update_fan_speed(id, FAN_SPD_ZERO);
        break;
    }
}

void test_update_doorlight(door_light_id_e id, uint8_t *p_index)
{
    if ((*p_index)++ >= 2) {
        *p_index = 0;
    }

    switch (*p_index)
    {
    case 0:
        peri_turn_off_doorlight(id);
        break;

    case 1:
        peri_turn_on_green_doorlight(id);
        break;

    case 2:
        peri_turn_on_red_doorlight(id);
        break;
    
    default:
        break;
    }
}

/***************************************************************************************************
 * End of file
 **************************************************************************************************/
