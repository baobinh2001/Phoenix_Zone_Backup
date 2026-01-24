/**
 *******************************************************************************
 * @file    drv_config.h
 * @brief   Header file for driver configuration module.
 *
 * @defgroup driver_configuration_group driver configuration
 * @ingroup  layer_group
 * @brief    Brief description of this module.
 * 
 * @details Detailed description if needed.
 *
 * @version 1.0.0
 * @date    24/12/2025
 * @author  QuocUy
 * @{
 *******************************************************************************
 */

#ifndef DRV_CONFIG_H_
#define DRV_CONFIG_H_

/*==================================================================================================
 *                                        INCLUDES
 ==================================================================================================*/
/**
 * @brief Include required header files.
 */
#include "_config_lib.h"
#ifdef NON_FPU
    #include "util_iqmath.h"
#endif

#include <ti/driverlib/m0p/dl_interrupt.h>
#include "ti_msp_dl_config.h"

/***************************************************************************************************
* Naming Conventions for INCLUDES:
* --------------------------------
* - Use format: <layer>_<module>_<role>.h (e.g. drv_spi_core.h, mid_comm_handler.h)
* - Layer: drv (driver), mid (middleware), app (application), util (utility), test (test)
* - Include only headers necessary for declarations in this file to minimize dependencies.
**************************************************************************************************/

/*==================================================================================================
 *                                        DEFINES
 ==================================================================================================*/
/**
 * @brief Public constant definitions.
 */
#define SAMPLE_FREQ                 10000U                      // Unit: Hz
#define SAMPLE_TIME                 1.0f/SAMPLE_FREQ            // Unit: s

#define ADC_RESOLUTION              12
#define EMETER_ADC_RESOLUTION       10

#define CNT_1S                      (uint16_t) 1 * SAMPLE_FREQ
#define CNT_2S                      (uint16_t) 2 * SAMPLE_FREQ
#define CNT_5S                      (uint16_t) 5 * SAMPLE_FREQ

/***************************************************************************************************
* Naming Conventions for DEFINES:
* ------------------------------
* - Constants: K_<MODULE>_<NAME>_ (e.g. K_SENSOR_MAX_TEMP_)
* - Expressions: M_<MODULE>_<NAME>_ (e.g. M_SENSOR_MAX_SIZE_)
* - Use UPPER_SNAKE_CASE for all macro names
* - Prefix macros with module name to avoid conflicts
**************************************************************************************************/

/*==================================================================================================
 *                                        MACROS
 ==================================================================================================*/
/**
 * @brief Public macro definitions.
 */


/***************************************************************************************************
* Naming Conventions for MACROS:
* ------------------------------
* - Function-like macros: M_<MODULE>_<ACTION>_() (e.g. M_SENSOR_READ_TEMP_(), M_MATH_MAX_())
* - Conditional macros: M_<MODULE>_<CONDITION>_() (e.g. M_UTIL_IS_VALID_(), M_COMM_CHECK_CRC_())
* - Multi-statement macros: Use do-while(0) pattern for safety
* - Use UPPER_SNAKE_CASE for all macro names
* - Prefix macros with module name to avoid conflicts
* - Examples:
*   #define M_SENSOR_CONVERT_TO_CELSIUS_(raw) ((raw * 3.3 / 4096 - 0.5) * 100)
*   #define M_UTIL_CLAMP_(val, min, max) ((val) < (min) ? (min) : ((val) > (max) ? (max) : (val)))
**************************************************************************************************/

/*==================================================================================================
 *                                   TYPE DEFINITIONS
 ==================================================================================================*/
/**
 * @brief Public data types and enumerations for driver configuration.
 */
typedef enum {
    PWM_FAN_1 = 0,
    PWM_FAN_2 = 1,
    PWM_FAN_3 = 2,
    PWM_FAN_4 = 3,
    PWM_ID_MAX      
} pwm_id_e;

typedef enum {
    GPIO_CTRL_RL_L1  = 0,
    GPIO_CTRL_RL_L2  = 1,
    GPIO_CTRL_RL_L3  = 2,
    GPIO_CTRL_RL_L4  = 3,
    GPIO_MCU_LED1    = 4,
    GPIO_MCU_LED2    = 5,
    GPIO_DL_1_R      = 6,
    GPIO_DL_2_R      = 7,
    GPIO_DL_3_R      = 8,
    GPIO_DL_4_R      = 9,
    GPIO_DL_1_G      = 10,
    GPIO_DL_2_G      = 11,
    GPIO_DL_3_G      = 12,
    GPIO_DL_4_G      = 13,
    GPIO_MCU_RL1     = 14,
    GPIO_MCU_RL2     = 15,
    GPIO_MCU_RL3     = 16,
    GPIO_MCU_RL4     = 17,
    GPIO_RE          = 18,
    GPIO_DE          = 19,
    GPIO_LOCK_STT_01 = 20,
    GPIO_LOCK_STT_02 = 21,
    GPIO_LOCK_STT_03 = 22,
    GPIO_LOCK_STT_04 = 23,
    GPIO_SPI_CS      = 24,
    GPIO_ID_MAX
} gpio_id_e;

typedef enum {
    UART_RS485  = 0,
    UART_DEBUG  = 1
} uart_id_e;

typedef enum {
    CAN_ID_GATEWAY  = 0,
    CAN_ID_CHG_BATT = 1,
    CAN_ID_MAX
} can_id_e;

typedef enum {
    SPI_E_METER = 0,
    SPI_ID_MAX
} spi_id_e;

typedef enum {
    ADC_TEMP1 = 0,
    ADC_TEMP2 = 1,
    ADC_TEMP3 = 2,
    ADC_TEMP4 = 3,
    ADC_HUMI1 = 4,
    ADC_HUMI2 = 5,
    ADC_HUMI3 = 6,
    ADC_HUMI4 = 7,
    ADC_ID_MAX
} adc_id_e;

typedef enum {
    ISR_TIMER = 0,
    ISR_ID_MAX
} isr_id_e;

typedef enum {
    TIMER = 0,
    TIMER_ID_MAX
} timer_id_e;

typedef struct {
    q15_t value[ADC_ID_MAX];
} meas_adc_t;

/***************************************************************************************************
* Naming Conventions for TYPE DEFINITIONS:
* ----------------------------------------
* - Enum: <module>_<name>_e (e.g. charger_protection_mode_e)
* - Enum values: <MODULE>_<NAME> (e.g. CHARGER_PROTECT_OCP1)
* - Struct: <module>_<name>_t (e.g. charger_battery_t)
* - Struct fields: <name> (e.g. current, voltage, max_voltage_adc)
* - Typedef: <module>_<name>_t (e.g. charger_state_t)
* - Use lower_snake_case for struct fields, UPPER_SNAKE_CASE for enum values
**************************************************************************************************/

/*==================================================================================================
 *                                   FUNCTION PROTOTYPES
 ==================================================================================================*/
/**
 * @brief Function prototypes for driver configuration.
 */


/***************************************************************************************************
* Naming Conventions for FUNCTION PROTOTYPES:
* -------------------------------------------
* - Format: <module>_<action>_<object>()
* - Use lower_snake_case for all function names
* - Always use void for functions with no parameters
* - Examples:
*   void sensor_init(void);
*   float sensor_read_temperature(sensor_id_t id);
*   void sensor_calibrate(sensor_id_t id, float offset, float gain);
**************************************************************************************************/

/*==================================================================================================
 *                                   GLOBAL VARIABLES
 ==================================================================================================*/
/**
 * @brief Extern global variables for driver configuration.
 */


/** @} */ // End of driver configuration_group
/** @} */ // End of layer_group

#endif /* DRV_CONFIG_H_ */

/***************************************************************************************************
 * End of file
 **************************************************************************************************/
