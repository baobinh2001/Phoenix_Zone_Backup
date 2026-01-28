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
    PWM_ID_FAN_1 = 0,
    PWM_ID_FAN_2 = 1,
    PWM_ID_FAN_3 = 2,
    PWM_ID_FAN_4 = 3,
    PWM_ID_MAX      
} pwm_id_e;

typedef enum {
    GPIO_ID_RL_LOCKER_1     = 0,
    GPIO_ID_RL_LOCKER_2     = 1,
    GPIO_ID_RL_LOCKER_3     = 2,
    GPIO_ID_RL_LOCKER_4     = 3,
    GPIO_ID_LED_MCU_1       = 4,
    GPIO_ID_LED_MCU_2       = 5,
    GPIO_ID_LED_1_R         = 6,
    GPIO_ID_LED_2_R         = 7,
    GPIO_ID_LED_3_R         = 8,
    GPIO_ID_LED_4_R         = 9,
    GPIO_ID_LED_1_G         = 10,
    GPIO_ID_LED_2_G         = 11,
    GPIO_ID_LED_3_G         = 12,
    GPIO_ID_LED_4_G         = 13,
    GPIO_ID_RL_CHG_1        = 14,
    GPIO_ID_RL_CHG_2        = 15,
    GPIO_ID_RL_CHG_3        = 16,
    GPIO_ID_RL_CHG_4        = 17,
    GPIO_ID_RS485_RE        = 18,
    GPIO_ID_RS485_DE        = 19,
    GPIO_ID_LOCK_STATUS_1   = 20,
    GPIO_ID_LOCK_STATUS_2   = 21,
    GPIO_ID_LOCK_STATUS_3   = 22,
    GPIO_ID_LOCK_STATUS_4   = 23,
    GPIO_ID_SPI_CS          = 24,
    GPIO_ID_MAX
} gpio_id_e;

typedef enum {
    UART_ID_RS485 = 0,
    UART_ID_DEBUG = 1
} uart_id_e;

typedef enum {
    CAN_ID_GATEWAY        = 0,
    CAN_ID_CHARGER_BATT   = 1,
    CAN_ID_MAX
} can_id_e;

typedef enum {
    SPI_ID_ENERGY_METER = 0,
    SPI_ID_MAX
} spi_id_e;

typedef enum {
    ADC_ID_TEMP_1      = 0,
    ADC_ID_TEMP_2      = 1,
    ADC_ID_TEMP_3      = 2,
    ADC_ID_TEMP_4      = 3,
    ADC_ID_HUMIDITY_1  = 4,
    ADC_ID_HUMIDITY_2  = 5,
    ADC_ID_HUMIDITY_3  = 6,
    ADC_ID_HUMIDITY_4  = 7,
    ADC_ID_MAX
} adc_id_e;

typedef enum {
    ISR_ID_TIMER = 0,
    ISR_ID_MAX
} isr_id_e;

typedef enum {
    TIMER_ID_MAIN = 0,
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
