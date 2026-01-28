/**
 *******************************************************************************
 * @file    mid_faultmgt.h
 * @brief   Header file for faultmgt module.
 *
 * @defgroup faultmgt_group faultmgt
 * @ingroup  layer_group
 * @brief    Brief description of this module.
 * 
 * @details Detailed description if needed.
 *
 * @version 1.0.0
 * @date    20/01/2026
 * @author  QuocUy
 * @{
 *******************************************************************************
 */

#ifndef MID_FAULTMGT_H_
#define MID_FAULTMGT_H_

/*==================================================================================================
 *                                        INCLUDES
 ==================================================================================================*/
/**
 * @brief Include required header files.
 */
#include "mid_config.h"
#include "util_debounce.h"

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
#define TEMP_OTP_THRESHOLD              100.0f        // Unit: Degree celcius
#define HUMI_OHP_THRESHOLD              70.0f         // Unit: Percentage      
#define CURR_OCP_THRESHOLD              15.0f         // Unit: A    
#define VOLT_OVP_THRESHOLD              90.0f         // Unit: V

#define OTP_DEBOUNCE_TIME               0.5           // Unit: s
#define OHP_DEBOUNCE_TIME               0.5           // Unit: s
#define OCP_DEBOUNCE_TIME               0.01          // Unit: s
#define OVP_DEBOUNCE_TIME               0.01          // Unit: s

#define OTP_DEBOUNCE_CYCLES             (uint32_t)(OTP_DEBOUNCE_TIME * SAMPLE_FREQ)
#define OHP_DEBOUNCE_CYCLES             (uint32_t)(OHP_DEBOUNCE_TIME * SAMPLE_FREQ)
#define OCP_DEBOUNCE_CYCLES             (uint32_t)(OCP_DEBOUNCE_TIME * SAMPLE_FREQ)
#define OVP_DEBOUNCE_CYCLES             (uint32_t)(OVP_DEBOUNCE_TIME * SAMPLE_FREQ)
    
#define FAULT_TEMP1_OTP_Q15       	    ((uq31_t)((TEMP_OTP_THRESHOLD - TEMP1_OFFSET_F32)/TEMP1_GAIN_F32)<<(IQ_MATH_FORMAT - ADC_RESOLUTION))
#define FAULT_TEMP2_OTP_Q15       	    ((uq31_t)((TEMP_OTP_THRESHOLD - TEMP2_OFFSET_F32)/TEMP2_GAIN_F32)<<(IQ_MATH_FORMAT - ADC_RESOLUTION))
#define FAULT_TEMP3_OTP_Q15       	    ((uq31_t)((TEMP_OTP_THRESHOLD - TEMP3_OFFSET_F32)/TEMP3_GAIN_F32)<<(IQ_MATH_FORMAT - ADC_RESOLUTION))
#define FAULT_TEMP4_OTP_Q15       	    ((uq31_t)((TEMP_OTP_THRESHOLD - TEMP4_OFFSET_F32)/TEMP4_GAIN_F32)<<(IQ_MATH_FORMAT - ADC_RESOLUTION))

#define FAULT_HUMID1_OHP_Q15      	    ((uq31_t)((HUMI_OHP_THRESHOLD - HUM1_OFFSET_F32)/HUM1_GAIN_F32)<<(IQ_MATH_FORMAT - ADC_RESOLUTION))
#define FAULT_HUMID2_OHP_Q15      	    ((uq31_t)((HUMI_OHP_THRESHOLD - HUM2_OFFSET_F32)/HUM2_GAIN_F32)<<(IQ_MATH_FORMAT - ADC_RESOLUTION))
#define FAULT_HUMID3_OHP_Q15      	    ((uq31_t)((HUMI_OHP_THRESHOLD - HUM3_OFFSET_F32)/HUM3_GAIN_F32)<<(IQ_MATH_FORMAT - ADC_RESOLUTION))
#define FAULT_HUMID4_OHP_Q15      	    ((uq31_t)((HUMI_OHP_THRESHOLD - HUM4_OFFSET_F32)/HUM4_GAIN_F32)<<(IQ_MATH_FORMAT - ADC_RESOLUTION))

#define FAULT_CURR1_OCP_Q15      	    _q15(CURR_OCP_THRESHOLD / CUR1_HIGH_LIMIT_SOFT)
#define FAULT_CURR2_OCP_Q15      	    _q15(CURR_OCP_THRESHOLD / CUR2_HIGH_LIMIT_SOFT)
#define FAULT_CURR3_OCP_Q15      	    _q15(CURR_OCP_THRESHOLD / CUR3_HIGH_LIMIT_SOFT)
#define FAULT_CURR4_OCP_Q15      	    _q15(CURR_OCP_THRESHOLD / CUR4_HIGH_LIMIT_SOFT)

#define FAULT_VOLT1_OVP_Q15       	    _q15(VOLT_OVP_THRESHOLD / VOL1_HIGH_LIMIT_SOFT)
#define FAULT_VOLT2_OVP_Q15       	    _q15(VOLT_OVP_THRESHOLD / VOL2_HIGH_LIMIT_SOFT)
#define FAULT_VOLT3_OVP_Q15       	    _q15(VOLT_OVP_THRESHOLD / VOL3_HIGH_LIMIT_SOFT)
#define FAULT_VOLT4_OVP_Q15       	    _q15(VOLT_OVP_THRESHOLD / VOL4_HIGH_LIMIT_SOFT)

#define FAULT_IS_TEMP1_OTP(value)       (value < FAULT_TEMP1_OTP_Q15)
#define FAULT_IS_TEMP2_OTP(value)       (value < FAULT_TEMP2_OTP_Q15)
#define FAULT_IS_TEMP3_OTP(value)       (value < FAULT_TEMP3_OTP_Q15)
#define FAULT_IS_TEMP4_OTP(value)       (value < FAULT_TEMP4_OTP_Q15)

#define FAULT_IS_HUM1_OHP(value)        (value < FAULT_HUMID1_OHP_Q15)
#define FAULT_IS_HUM2_OHP(value)        (value < FAULT_HUMID2_OHP_Q15)
#define FAULT_IS_HUM3_OHP(value)        (value < FAULT_HUMID3_OHP_Q15)
#define FAULT_IS_HUM4_OHP(value)        (value < FAULT_HUMID4_OHP_Q15)

#define FAULT_IS_CURR1_OCP(value)       (value > FAULT_CURR1_OCP_Q15)
#define FAULT_IS_CURR2_OCP(value)       (value > FAULT_CURR2_OCP_Q15)
#define FAULT_IS_CURR3_OCP(value)       (value > FAULT_CURR3_OCP_Q15)
#define FAULT_IS_CURR4_OCP(value)       (value > FAULT_CURR4_OCP_Q15)

#define FAULT_IS_VOLT1_OVP(value)       (value > FAULT_VOLT1_OVP_Q15)
#define FAULT_IS_VOLT2_OVP(value)       (value > FAULT_VOLT2_OVP_Q15)
#define FAULT_IS_VOLT3_OVP(value)       (value > FAULT_VOLT3_OVP_Q15)
#define FAULT_IS_VOLT4_OVP(value)       (value > FAULT_VOLT4_OVP_Q15)

#define FAULT_OTP_TEMP1                 FAULT_STT_0
#define FAULT_OTP_TEMP2                 FAULT_STT_1
#define FAULT_OTP_TEMP3                 FAULT_STT_2
#define FAULT_OTP_TEMP4                 FAULT_STT_3

#define FAULT_OHP_HUMI_1                  FAULT_STT_4
#define FAULT_OHP_HUMI_2                  FAULT_STT_5
#define FAULT_OHP_HUMI_3                  FAULT_STT_6
#define FAULT_OHP_HUMI_4                  FAULT_STT_7

#define FAULT_OCP_CURR_1                 FAULT_STT_8
#define FAULT_OCP_CURR_2                 FAULT_STT_9
#define FAULT_OCP_CURR_3                 FAULT_STT_10
#define FAULT_OCP_CURR_4                 FAULT_STT_11

#define FAULT_OVP_VOLT_1                 FAULT_STT_12
#define FAULT_OVP_VOLT_2                 FAULT_STT_13
#define FAULT_OVP_VOLT_3                 FAULT_STT_14
#define FAULT_OVP_VOLT_4                 FAULT_STT_15

#define FAULT_LATCH_BITS				0
#define FAULT_AUTO_RECOVERY_BITS		(FAULT_OTP_TEMP1 | \
                                         FAULT_OTP_TEMP2 | \
                                         FAULT_OTP_TEMP3 | \
                                         FAULT_OTP_TEMP4 | \
                                         FAULT_OHP_HUMI_1 | \
                                         FAULT_OHP_HUMI_2 | \
                                         FAULT_OHP_HUMI_3 | \
                                         FAULT_OHP_HUMI_4 | \
                                         FAULT_OCP_CURR_1 | \
                                         FAULT_OCP_CURR_2 | \
                                         FAULT_OCP_CURR_3 | \
                                         FAULT_OCP_CURR_4 | \
                                         FAULT_OVP_VOLT_1 | \
                                         FAULT_OVP_VOLT_2 | \
                                         FAULT_OVP_VOLT_3 | \
                                         FAULT_OVP_VOLT_4)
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
 * @brief Public data types and enumerations for faultmgt.
 */
typedef struct{
    uint32_t        status;
    fault_mode_t    mode;
    fault_obj_t     obj[FAULT_ID_MAX];
} fault_inst_t;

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
 * @brief Function prototypes for faultmgt.
 */

/**
 * @brief   Initialize the faultmgt module
 * @details Detailed description of initialization process
 * @return  void
 */
void faultmgt_init(void);
void faultmgt_process(state_meas_t *p_state_meas);
void faultmgt_export_to_state(state_fault_t *p_state_fault);
void faultmgt_log_error(void);
void faultmgt_clear_fault(void);

/**
 * @brief   Function description
 * @param   parameter description
 * @return  return value description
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
 * @brief Extern global variables for faultmgt.
 */
extern fault_inst_t fault_inst;


/** @} */ // End of faultmgt_group
/** @} */ // End of layer_group

#endif /* MID_FAULTMGT_H_ */

/***************************************************************************************************
 * End of file
 **************************************************************************************************/
