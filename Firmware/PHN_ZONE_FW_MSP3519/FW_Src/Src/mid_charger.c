/**
 *******************************************************************************
 * @file    mid_charger.c
 * @brief   Implementation of chg module.
 *
 * @defgroup chg_group chg
 * @ingroup  layer_group
 *
 * @details This file implements the initialization and main process logic of
 *          the chg module. It provides the core functions for
 *          module operation, state management, and interaction with other
 *          layers.
 *
 * @version 1.0.0
 * @date    27/01/2026
 * @author  QuocUy
 *******************************************************************************
 */

 
/*==================================================================================================
 *                                      INCLUDE FILES
 ==================================================================================================*/
/**
 * @brief Include public and private headers.
 */
#include "mid_charger.h"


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
void chg_config(charger_id_e id, relay_id_e id_relay);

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
chg_inst_t chg_inst;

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
 * @brief   Initialize the chg module
 * @details Detailed description of initialization process
 * @return  void
 */
void chg_init(void)
{
    chg_config(CHARGER_ID_1, RELAY_ID_CHG_1);
    chg_config(CHARGER_ID_2, RELAY_ID_CHG_2);
    chg_config(CHARGER_ID_3, RELAY_ID_CHG_3);
    chg_config(CHARGER_ID_4, RELAY_ID_CHG_4);
}

void chg_recv_msg(void)
{
    can_receive_msg(CAN_ID_CHARGER_BATT, &chg_inst.rx_msg);
}

void chg_decode_msg(void)
{
    
}

void chg_export_to_state(state_chg_t *p_state_chg)
{
    p_state_chg->chg_pms = 0x0F;
}

void chg_transmit_msg(void)
{
    
}

void chg_enable_charging(charger_id_e id)
{
    peri_turn_on_relay(chg_inst.obj[id].id_relay);
    // Transmit msg to enable charging through CAN communication
    
}

void chg_disable_charging(charger_id_e id)
{
    peri_turn_off_relay(chg_inst.obj[id].id_relay);
    // Transmit msg to disable charging through CAN communication
    
}

void chg_set_charging_current(charger_id_e id, uint8_t current)
{
    
}

void chg_set_charging_voltage(charger_id_e id, uint8_t voltage)
{

}

void chg_encode_msg(void)
{
    
}

/**
 * @brief   Function description
 * @param   parameter description
 * @return  return value description
 */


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
void chg_config(charger_id_e id, relay_id_e id_relay)
{
    chg_inst.obj[id].id       = id;
    chg_inst.obj[id].id_relay = id_relay;
}


/***************************************************************************************************
 * End of file
 **************************************************************************************************/
