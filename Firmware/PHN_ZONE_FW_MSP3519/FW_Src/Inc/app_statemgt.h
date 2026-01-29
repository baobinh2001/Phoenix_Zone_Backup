/**
 *******************************************************************************
 * @file    app_statemgt.h
 * @brief   Header file for state module.
 *
 * @defgroup state_group state
 * @ingroup  layer_group
 * @brief    Brief description of this module.
 * 
 * @details Detailed description if needed.
 *
 * @version 1.0.0
 * @date    17/01/2026
 * @author  QuocUy
 * @{
 *******************************************************************************
 */

#ifndef APP_STATEMGT_H_
#define APP_STATEMGT_H_

/*==================================================================================================
 *                                        INCLUDES
 ==================================================================================================*/
/**
 * @brief Include required header files.
 */
#include "drv_isr.h"
#include "drv_gpio.h"
#include "drv_uart.h"
#include "drv_adc.h"
#include "drv_pwm.h"
#include "drv_spi.h"
#include "drv_can.h"

#include "mid_config.h"
#include "mid_indicator.h"
#include "mid_peripherals.h"
#include "mid_emeter.h"
#include "mid_meas.h"
#include "mid_faultmgt.h"
#include "mid_gateway.h"
#include "mid_charger.h"
#include "mid_battery.h"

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
 * @brief Public data types and enumerations for state.
 */
typedef enum{
	STATE_NORMAL	   	   = 1,
	STATE_FAULT 	       = 2,
	STATE_AUTO_RECOVERY	   = 3,
	STATE_SHUT_DOWN		   = 4
} state_id_e;

typedef struct state_machine_s state_machine_t;

typedef struct{
	state_id_e      current;
	state_id_e      previous;
	uint8_t         charging_pms;
} state_mgt_t;

typedef struct{
	state_mgt_t         state;
	state_meas_t        meas;
	state_fault_t       fault;
	state_gw_t          gw;
	state_chg_t         charger;
	state_batt_t        batt;
	state_peri_t        peri;

	bool                flag_trans_to_gw;
	bool                flag_trans_to_chg;
	bool                flag_trans_to_batt;
} state_data_t;

typedef struct{
	state_id_e		type;
	uint32_t		time_out;

	void (*entry)(state_machine_t *p_sm);
	void (*process)(state_machine_t *p_sm);
	void (*exit)(state_machine_t *p_sm);
} state_t;

struct state_machine_s {
    state_t      	*current;
    state_t      	*previous;
    state_t      	*next;
	uint32_t		cnt_time_on_state;
    _Bool		 	flag_change_state;
    state_data_t 	data;
};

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
 * @brief Function prototypes for state.
 */

/**
 * @brief   Initialize the state module
 * @details Detailed description of initialization process
 * @return  void
 */
void state_init(void);
void state_update_state(state_machine_t *p_sm);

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
 * @brief Extern global variables for state.
 */
extern state_machine_t state_inst;


/** @} */ // End of state_group
/** @} */ // End of layer_group

#endif /* APP_STATEMGT_H_ */

/***************************************************************************************************
 * End of file
 **************************************************************************************************/
