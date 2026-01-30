/**
 *******************************************************************************
 * @file    mid_config.h
 * @brief   Header file for middle configuration module.
 *
 * @defgroup middle configuration_group middle configuration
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

#ifndef MID_CONFIG_H_
#define MID_CONFIG_H_

/*==================================================================================================
 *                                        INCLUDES
 ==================================================================================================*/
/**
 * @brief Include required header files.
 */
#include "drv_config.h"

#include "mid_meas_lib.h"
#include "mid_faultmgt_lib.h"
#include "mid_indicator_lib.h"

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
#define TEMP1_GAIN_F32						-0.072f // Use for calculate real value
#define TEMP1_OFFSET_F32				    106.39f // Use for calculate real value

#define TEMP2_GAIN_F32						-0.072f // Use for calculate real value
#define TEMP2_OFFSET_F32				    106.39f // Use for calculate real value

#define TEMP3_GAIN_F32						-0.072f // Use for calculate real value
#define TEMP3_OFFSET_F32				    106.39f // Use for calculate real value

#define TEMP4_GAIN_F32						-0.072f // Use for calculate real value
#define TEMP4_OFFSET_F32				    106.39f // Use for calculate real value

#define HUM1_GAIN_F32						0.025f // Use for calculate real value
#define HUM1_OFFSET_F32				        50.0f // Use for calculate real value

#define HUM2_GAIN_F32						0.025f // Use for calculate real value
#define HUM2_OFFSET_F32				        50.0f // Use for calculate real value

#define HUM3_GAIN_F32						0.025f // Use for calculate real value
#define HUM3_OFFSET_F32				        50.0f // Use for calculate real value

#define HUM4_GAIN_F32						0.025f // Use for calculate real value
#define HUM4_OFFSET_F32				        50.0f // Use for calculate real value

#define VOL1_HIGH_LIMIT_HARD                112.2f         
#define VOL1_HIGH_LIMIT_SOFT                95.0f
#define VOL1_SCALE_FACTOR                   _q15(VOL1_HIGH_LIMIT_HARD/VOL1_HIGH_LIMIT_SOFT)

#define VOL2_HIGH_LIMIT_HARD                112.2f        
#define VOL2_HIGH_LIMIT_SOFT                95.0f
#define VOL2_SCALE_FACTOR                   _q15(VOL2_HIGH_LIMIT_HARD/VOL2_HIGH_LIMIT_SOFT)

#define VOL3_HIGH_LIMIT_HARD                112.2f        
#define VOL3_HIGH_LIMIT_SOFT                95.0f
#define VOL3_SCALE_FACTOR                   _q15(VOL3_HIGH_LIMIT_HARD/VOL3_HIGH_LIMIT_SOFT)

#define VOL4_HIGH_LIMIT_HARD                112.2f      
#define VOL4_HIGH_LIMIT_SOFT                95.0f
#define VOL4_SCALE_FACTOR                   _q15(VOL4_HIGH_LIMIT_HARD/VOL4_HIGH_LIMIT_SOFT)

#define CUR1_HIGH_LIMIT_HARD                55.0f        
#define CUR1_HIGH_LIMIT_SOFT                20.0f
#define CUR1_SCALE_FACTOR                   _q15(CUR1_HIGH_LIMIT_HARD/CUR1_HIGH_LIMIT_SOFT)

#define CUR2_HIGH_LIMIT_HARD                55.0f         
#define CUR2_HIGH_LIMIT_SOFT                20.0f
#define CUR2_SCALE_FACTOR                   _q15(CUR2_HIGH_LIMIT_HARD/CUR2_HIGH_LIMIT_SOFT)

#define CUR3_HIGH_LIMIT_HARD                55.0f        
#define CUR3_HIGH_LIMIT_SOFT                20.0f
#define CUR3_SCALE_FACTOR                   _q15(CUR3_HIGH_LIMIT_HARD/CUR3_HIGH_LIMIT_SOFT)

#define CUR4_HIGH_LIMIT_HARD                55.0f  
#define CUR4_HIGH_LIMIT_SOFT                20.0f
#define CUR4_SCALE_FACTOR                   _q15(CUR4_HIGH_LIMIT_HARD/CUR4_HIGH_LIMIT_SOFT)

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
 * @brief Public data types and enumerations for middle configuration.
 */
typedef enum {
    MEAS_ID_TEMP_1_MCU  = 0,
    MEAS_ID_TEMP_2_MCU  = 1,
    MEAS_ID_TEMP_3_MCU  = 2,
    MEAS_ID_TEMP_4_MCU  = 3,
    MEAS_ID_HUM_1_MCU   = 4,
    MEAS_ID_HUM_2_MCU   = 5,
    MEAS_ID_HUM_3_MCU   = 6,
    MEAS_ID_HUM_4_MCU   = 7,
    MEAS_ID_VOL_1_BATT  = 8,
    MEAS_ID_VOL_2_BATT  = 9,
    MEAS_ID_VOL_3_BATT  = 10,
    MEAS_ID_VOL_4_BATT  = 11,
    MEAS_ID_CUR_1_BATT  = 12,
    MEAS_ID_CUR_2_BATT  = 13,
    MEAS_ID_CUR_3_BATT  = 14,
    MEAS_ID_CUR_4_BATT  = 15,
    MEAS_ID_MAX
} meas_id_e;

typedef enum {
    FAULT_ID_TEMP_1_OTP = 0,
    FAULT_ID_TEMP_2_OTP = 1,
    FAULT_ID_TEMP_3_OTP = 2,
    FAULT_ID_TEMP_4_OTP = 3,
    FAULT_ID_HUM_1_OHP  = 4,
    FAULT_ID_HUM_2_OHP  = 5,
    FAULT_ID_HUM_3_OHP  = 6,
    FAULT_ID_HUM_4_OHP  = 7,
    FAULT_ID_CUR_1_OCP  = 8,
    FAULT_ID_CUR_2_OCP  = 9,
    FAULT_ID_CUR_3_OCP  = 10,
    FAULT_ID_CUR_4_OCP  = 11,
    FAULT_ID_VOL_1_OVP  = 12,
    FAULT_ID_VOL_2_OVP  = 13,
    FAULT_ID_VOL_3_OVP  = 14,
    FAULT_ID_VOL_4_OVP  = 15,
    FAULT_ID_MAX
} fault_id_e;

typedef enum {
    INDI_ID_LED_1 = 0,
    INDI_ID_LED_2 = 1,
    INDI_ID_MAX
} indicator_id_e;

typedef enum {
    RELAY_ID_CHG_1  = 0,
    RELAY_ID_CHG_2  = 1,
    RELAY_ID_CHG_3  = 2,
    RELAY_ID_CHG_4  = 3,
    RELAY_ID_MAX
} relay_id_e;

typedef enum {
    LOCKER_ID_1 = 0,
    LOCKER_ID_2 = 1,
    LOCKER_ID_3 = 2,
    LOCKER_ID_4 = 3,
    LOCKER_ID_MAX
} locker_id_e;

typedef enum {
    EMETER_ID_VOL_3 = 0,
    EMETER_ID_CUR_3 = 1,
    EMETER_ID_VOL_4 = 2,
    EMETER_ID_CUR_4 = 3,
    EMETER_ID_CUR_2 = 4,
    EMETER_ID_VOL_2 = 5,
    EMETER_ID_CUR_1 = 6,
    EMETER_ID_VOL_1 = 7,
    EMETER_ID_MAX
} emeter_channel_id_e;

typedef enum {
    CHARGER_ID_1 = 0,
    CHARGER_ID_2 = 1,
    CHARGER_ID_3 = 2,
    CHARGER_ID_4 = 3,
    CHARGER_ID_MAX
} charger_id_e;

typedef enum {
    BATTERY_ID_1 = 0,
    BATTERY_ID_2 = 1,
    BATTERY_ID_3 = 2,
    BATTERY_ID_4 = 3,
    BATTERY_ID_MAX
} battery_id_e;

typedef enum {
    CHG_NORMAL = 0,
    CHG_FAULT  = 1
} charger_stt_e;

typedef enum {
    GW_ENABLE_CHARGE  = 0,
    GW_DISABLE_CHARGE = 1
} charger_permission_e;

typedef enum {
    FAN_ID_1 = 0,
    FAN_ID_2 = 1,
    FAN_ID_3 = 2,
    FAN_ID_4 = 3,
    FAN_ID_MAX
} fan_id_e;

typedef enum {
    DOOR_LIGHT_ID_1 = 0,
    DOOR_LIGHT_ID_2 = 1,
    DOOR_LIGHT_ID_3 = 2,
    DOOR_LIGHT_ID_4 = 3,
    DOOR_LIGHT_ID_MAX
} door_light_id_e;

typedef struct {
    q15_t value_15[MEAS_ID_MAX];
} state_meas_t;

typedef struct {
    fault_mode_t mode;
} state_fault_t;

typedef struct {
    q15_t door_stt[LOCKER_ID_MAX];
} state_door_stt_t;

typedef struct {
    q15_t value[EMETER_ID_MAX];
} meas_emeter_t;

typedef struct {
    charger_stt_e status;
} state_chg_t;

typedef struct {
    q15_t vol_charge;
    q15_t cur_charge;
    q15_t temp;
} state_batt_t;

typedef struct {
    charger_permission_e permission_charge[CHARGER_ID_MAX];
} state_gw_t;

typedef struct {
    
} state_peri_t;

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
 * @brief Function prototypes for middle configuration.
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
 * @brief Extern global variables for middle configuration.
 */


/** @} */ // End of middle configuration_group
/** @} */ // End of layer_group

#endif /* MID_CONFIG_H_ */

/***************************************************************************************************
 * End of file
 **************************************************************************************************/
