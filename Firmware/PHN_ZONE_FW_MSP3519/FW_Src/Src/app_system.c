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
void spi_test(void);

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
uint16_t cnt_1s = 0;
uint32_t cnt_5s = 0;

bool    flag_enable_spi_tx = false;
volatile uint8_t gRxData[3];
volatile uint8_t gTxData[3];
volatile uint8_t debug[10];
uint8_t index;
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
    peri_init();

    

    DL_Timer_startCounter(TIMER_INST);

    // Transmit msg through SPI


    isr_init();
}

void sys_interrupt_service_routine(void)
{
    begin = DL_TimerG_getTimerCount(TIMER_INST);
    // Heart beat LED
    indi_process(INDI_LED1);

    adc_get_value();




    if (cnt_1s++ >= 10000) {
        cnt_1s         = 0;
   
    }

    if (cnt_5s++ >= 50000) {
        cnt_5s         = 0;
        flag_enable_spi_tx = true;
        // DL_GPIO_setPins(GPIO_SPI_PORT, GPIO_SPI_CS_PIN);
    }

    end = DL_TimerG_getTimerCount(TIMER_INST);
    elapsed = end - begin; 
}

void sys_infinite_loop(void)
{
    // Monitor system through UART
    // snprintf(debug_buffer, sizeof(debug_buffer), "%ld ,%ld ,%ld ,%ld ,%ld ,%ld ,%ld ,%ld\r\n", 
    // adc_inst[ADC_HUMI1].ctx.sw_data.value,
    // adc_inst[ADC_HUMI2].ctx.sw_data.value,
    // adc_inst[ADC_HUMI3].ctx.sw_data.value,
    // adc_inst[ADC_HUMI4].ctx.sw_data.value,
    // adc_inst[ADC_TEMP1].ctx.sw_data.value,
    // adc_inst[ADC_TEMP2].ctx.sw_data.value,
    // adc_inst[ADC_TEMP3].ctx.sw_data.value,
    // adc_inst[ADC_TEMP4].ctx.sw_data.value);

    snprintf(debug_buffer, sizeof(debug_buffer), "%u, %u, %u\r\n", 
        gRxData[0],
        gRxData[1],
        gRxData[2]);

    for (uint8_t i = 0; debug_buffer[i] != '\0'; i++) {
        DL_UART_Main_transmitData(UART_DEBUG_INST, debug_buffer[i]);
        delay_cycles(100000);
    }

    if (flag_enable_spi_tx == true) {
        // DL_GPIO_setPins(GPIO_SPI_PORT, GPIO_SPI_CS_PIN);
        // gRxData = DL_SPI_receiveDataBlocking8(SPI_COMM_INST);
        // // /* Toggle LED and USER_TEST pin */
        // DL_GPIO_togglePins(MCU_LED_PORT, MCU_LED_MCU_LED_1_PIN);

        /* Pause code execution to allow user to check value of gRxData */
        // __BKPT(0);
        spi_test();
        flag_enable_spi_tx = false;
    }
    
    // gRxData = DL_SPI_receiveDataBlocking8(SPI_COMM_INST);
    // if ((gRxData != 0)&&(index < 10)) {
    //     debug[index] = gRxData;
    //     index++;
    // }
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
void spi_test(void)
{
    gTxData[0] = 1;
    gTxData[1] = 192;
    gTxData[2] = 85;
    DL_GPIO_clearPins(GPIO_SPI_PORT, GPIO_SPI_CS_PIN);

    // DL_SPI_transmitData8(SPI_COMM_INST, gTxData[0]);
    // DL_SPI_transmitData8(SPI_COMM_INST, gTxData[1]);
    // DL_SPI_transmitData8(SPI_COMM_INST, gTxData[2]);

    spi_transmit_msg(SPI_E_METER, gTxData[0]);
    spi_transmit_msg(SPI_E_METER, gTxData[1]);
    spi_transmit_msg(SPI_E_METER, gTxData[2]);

    // delay_cycles(8000);
    for (uint8_t i = 0; i < 3; i++) {
        // gRxData[i] = DL_SPI_receiveDataBlocking8(SPI_COMM_INST);
        spi_receive_msg(SPI_E_METER, &gRxData[i]);
    }

    DL_GPIO_setPins(GPIO_SPI_PORT, GPIO_SPI_CS_PIN);
    gpio_toggle_pin(GPIO_MCU_LED2);
}

/***************************************************************************************************
 * End of file
 **************************************************************************************************/
