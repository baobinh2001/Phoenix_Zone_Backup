/**
 *******************************************************************************
 * @file    drv_can.c
 * @brief   Implementation of CAN driver module.
 *
 * @defgroup can_group can
 * @ingroup  layer_group
 *
 * @details This file implements the initialization and main process logic of
 *          the CAN driver module. It provides the core functions for
 *          module operation, state management, and interaction with other
 *          layers.
 *
 * @version 1.0.0
 * @date    22/01/2026
 * @author  QuocUy
 *******************************************************************************
 */

 
/*==================================================================================================
 *                                      INCLUDE FILES
 ==================================================================================================*/
/**
 * @brief Include public and private headers.
 */
#include "drv_can.h"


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
void can_config(can_id_e id, MCAN_Regs * can_base);

/***************************************************************************************************
* Naming Conventions for LOCAL FUNCTIONS:
* ---------------------------------------
* - Private functions: static <module>_<action>_<object>()
* - Always declare as static
* - Use lower_snake_case
* - Examples:
*   static void can_process_tx_buffer(can_obj_t* p_obj);
*   static bool can_validate_dlc(uint8_t dlc);
**************************************************************************************************/

/*==================================================================================================
 *                                        VARIABLES
 ==================================================================================================*/
/**
 * @brief Module-scope variables.
 */
can_inst_t can_inst;

/***************************************************************************************************
* Naming Conventions for VARIABLES:
* ---------------------------------
* - Module-scope: static <type> <module>_<name>;
* - Global (extern in .h): <type> <module>_<name>;
* - Local: <type> <name>;
* - Use lower_snake_case
* - Always initialize at declaration when possible
* - Examples:
*   static can_state_t can_state = CAN_STATE_IDLE;
*   static uint32_t can_error_count = 0U;
**************************************************************************************************/

/*==================================================================================================
 *                                    FUNCTION DEFINITIONS
 ==================================================================================================*/
/**
 * @brief   Function description
 * @param   parameter description
 * @return  return value description
 */
void can_init(void)
{
	for (int i = 0; i < CAN_ID_MAX; i++) {
		can_create_method(&can_inst.obj[i]);
	}

	can_config(CAN_ID_GATEWAY, CAN_GW_INST);
	can_config(CAN_ID_CHARGER_BATT, CAN_CHG_BAT_INST);
}

void can_transmit_msg(can_id_e id, uint8_t data)
{
	can_inst.obj[id].ctx.sw_data.tx_msg = data;
    can_inst.obj[id].method->transmit(&can_inst.obj[id].ctx);
}

void can_receive_msg(can_id_e id, uint8_t *p_data)
{
    can_inst.obj[id].method->get_msg(&can_inst.obj[id].ctx);
	*p_data = can_inst.obj[id].ctx.sw_data.rx_msg;
}

bool can_has_msg(can_id_e id)
{
	can_inst.obj[id].method->get_rx_stt(&can_inst.obj[id].ctx);
	if (can_inst.obj[id].ctx.hw_cfg.can_rx_stt.statusLow != 0)
	{
		return true;
	} else return false;
}

void can_clear_rx_stt(can_id_e id)
{
	can_inst.obj[id].method->clear_rx_stt(&can_inst.obj[id].ctx);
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
void can_config(can_id_e id, MCAN_Regs * can_base)
{
	can_inst.obj[id].ctx.id				 = id;
	can_inst.obj[id].ctx.hw_cfg.can_base = can_base;
	can_inst.obj[id].method->config(&can_inst.obj[id].ctx);
}

/***************************************************************************************************
 * End of file
 **************************************************************************************************/
