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

// emeter variables
int index_channel_emeter = 0;
bool flag_start_trans_spi = false;

// Variable for developing CAN
volatile uint8_t gMsgCount;
DL_MCAN_TxBufElement txMsg;
DL_MCAN_RxBufElement rxMsg;
DL_MCAN_RxNewDataStatus newData;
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

    indi_init();
    emeter_init();
    meas_init();
    peri_init();

    // Init CAN Peripheral
    txMsg.id = ((uint32_t)(0x4)) << 18U;
    /* Transmit data frame. */
    txMsg.rtr = 0U;
    /* 11-bit standard identifier. */
    txMsg.xtd = 0U;
    /* ESI bit in CAN FD format depends only on gError passive flag. */
    txMsg.esi = 0U;
    /* Transmitting 4 bytes. */
    txMsg.dlc = 4U;
    /* CAN FD frames transmitted with bit rate switching. */
    txMsg.brs = 1U;
    /* Frame transmitted in CAN FD format. */
    txMsg.fdf = 1U;
    /* Store Tx events. */
    txMsg.efc = 1U;
    /* Message Marker. */
    txMsg.mm = 0xAAU;

    /* Data bytes. */
    txMsg.data[0] = 0x00;
    txMsg.data[1] = 0x34;
    txMsg.data[2] = 0x56;
    txMsg.data[3] = 0x78;

    
    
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
        cnt_sample_1s = 0;
    }

    if (cnt_sample_2s++ >= CNT_2S) {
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
    
    DL_MCAN_writeMsgRam(CAN_GW_INST, DL_MCAN_MEM_TYPE_BUF, 1U, &txMsg);

    /* Enable Transmission interrupt.*/
    // DL_MCAN_TXBufTransIntrEnable(MCAN0_INST, 1U, 1U);

    /* Add request for transmission. */
    DL_MCAN_TXBufAddReq(CAN_GW_INST, 1U);

    DL_MCAN_readMsgRam(CAN_GW_INST, DL_MCAN_MEM_TYPE_BUF, 0U, DL_MCAN_RX_FIFO_NUM_1, &rxMsg);

    DL_MCAN_getNewDataStatus(CAN_GW_INST, &newData);

    DL_MCAN_clearNewDataStatus(CAN_GW_INST, &newData);

    gMsgCount++;
    txMsg.data[0] = gMsgCount;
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
