/**
 *******************************************************************************
 * @file    app_statemgt.c
 * @brief   Implementation of state module.
 *
 * @defgroup state_group state
 * @ingroup  layer_group
 *
 * @details This file implements the initialization and main process logic of
 *          the state module. It provides the core functions for
 *          module operation, state management, and interaction with other
 *          layers.
 *
 * @version 1.0.0
 * @date    17/01/2026
 * @author  QuocUy
 *******************************************************************************
 */

 
/*==================================================================================================
 *                                      INCLUDE FILES
 ==================================================================================================*/
/**
 * @brief Include public and private headers.
 */
#include "app_statemgt.h"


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
void state_normal_entry(state_machine_t *p_sm);
void state_normal_process(state_machine_t *p_sm);
void state_normal_check_transition(state_machine_t *p_sm);
void state_normal_exit(state_machine_t *p_sm);

void state_fault_entry(state_machine_t *p_sm);
void state_fault_process(state_machine_t *p_sm);
void state_fault_check_transition(state_machine_t *p_sm);
void state_fault_exit(state_machine_t *p_sm);

void state_auto_recovery_entry(state_machine_t *p_sm);
void state_auto_recovery_process(state_machine_t *p_sm);
void state_auto_recovery_check_transition(state_machine_t *p_sm);
void state_auto_recovery_exit(state_machine_t *p_sm);

void state_shutdown_entry(state_machine_t *p_sm);
void state_shutdown_process(state_machine_t *p_sm);
void state_shutdown_check_transition(state_machine_t *p_sm);
void state_shutdown_exit(state_machine_t *p_sm);


void state_change_state(state_machine_t *p_sm, state_t *p_state);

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
static state_t state_normal = {
		.type     = STATE_NORMAL,
		.time_out = 0,
		.entry    = state_normal_entry,
		.process  = state_normal_process,
		.exit     = state_normal_exit
};

static state_t state_fault = {
        .type     = STATE_FAULT,
        .time_out = 0,
        .entry    = state_fault_entry,
        .process  = state_fault_process,
        .exit     = state_fault_exit
};

static state_t state_auto_recovery = {
        .type     = STATE_AUTO_RECOVERY,
        .time_out = 0,
        .entry    = state_auto_recovery_entry,
        .process  = state_auto_recovery_process,
        .exit     = state_auto_recovery_exit
};

static state_t state_shutdown = {
        .type     = STATE_SHUT_DOWN,
        .time_out = 0,
        .entry    = state_shutdown_entry,
        .process  = state_shutdown_process,
        .exit     = state_shutdown_exit
};

state_machine_t state_inst = {
		.current             = &state_normal,
		.cnt_time_on_state   = 0,
	    .flag_change_state   = false
};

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
 * @brief   Initialize the state module
 * @details Detailed description of initialization process
 * @return  void
 */
void state_init(void)
{
    // Implementation here
}

void state_update_state(state_machine_t *p_sm)
{
    if (p_sm->flag_change_state) {
        // Run exit function of old state
        if (p_sm->current->exit != NULL) {
            p_sm->current->exit(p_sm);
        }
        
        p_sm->data.state.previous = p_sm->current->type;
		p_sm->data.state.current  = p_sm->next->type;

		p_sm->current = p_sm->next;
		p_sm->cnt_time_on_state = 0;

        // Run entry function of new state
        if (p_sm->current->entry != NULL) {
            p_sm->current->entry(p_sm);
        }
        p_sm->flag_change_state = false;
    } else {
        // Run process function
        p_sm->cnt_time_on_state++;
        if (p_sm->current->process != NULL) {
            p_sm->current->process(p_sm);
        }
    }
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
/**
 * @brief   Entry function for normal state
 * @param   p_sm Pointer to state machine instance
 * @return  void
 */
void state_normal_entry(state_machine_t *p_sm)
{
    (void)p_sm;
}

/**
 * @brief   Process function for normal state
 * @param   p_sm Pointer to state machine instance
 * @return  void
 */
void state_normal_process(state_machine_t *p_sm)
{
    gw_decode_msg();
    gw_export_to_state(&p_sm->data.gw);

    chg_decode_msg();
    chg_export_to_state(&p_sm->data.charger);

    bat_decode_msg();
    bat_export_to_state(&p_sm->data.batt);

    state_inst.data.state.charging_pms = state_inst.data.charger.chg_pms & state_inst.data.batt.chg_pms & state_inst.data.gw.chg_pms;

    if ((state_inst.data.state.charging_pms & 0x01) != 0) {
        chg_enable_charging(CHARGER_ID_1);
    } else chg_disable_charging(CHARGER_ID_1);
    
    if ((state_inst.data.state.charging_pms & 0x02) != 0) {
        chg_enable_charging(CHARGER_ID_2);
    } else chg_disable_charging(CHARGER_ID_2);
    
    if ((state_inst.data.state.charging_pms & 0x04) != 0) {
        chg_enable_charging(CHARGER_ID_3);
    } else chg_disable_charging(CHARGER_ID_3);

    if ((state_inst.data.state.charging_pms & 0x08) != 0) {
        chg_enable_charging(CHARGER_ID_4);
    } else chg_disable_charging(CHARGER_ID_4);

    state_normal_check_transition(p_sm);
}

/**
 * @brief   Check transition conditions for normal state
 * @param   p_sm Pointer to state machine instance
 * @return  void
 */
void state_normal_check_transition(state_machine_t *p_sm)
{
    if (p_sm->data.fault.mode != FAULT_NONE) {
        state_change_state(p_sm, &state_fault);
    }
}

/**
 * @brief   Exit function for normal state
 * @param   p_sm Pointer to state machine instance
 * @return  void
 */
void state_normal_exit(state_machine_t *p_sm)
{
    (void)p_sm;
}

/**
 * @brief   Entry function for fault state
 * @param   p_sm Pointer to state machine instance
 * @return  void
 */
void state_fault_entry(state_machine_t *p_sm)
{
    (void)p_sm;
    gpio_set_pin(GPIO_ID_LED_MCU_2);
}

/**
 * @brief   Process function for fault state
 * @param   p_sm Pointer to state machine instance
 * @return  void
 */
void state_fault_process(state_machine_t *p_sm)
{
    state_fault_check_transition(p_sm);
}

/**
 * @brief   Check transition conditions for fault state
 * @param   p_sm Pointer to state machine instance
 * @return  void
 */
void state_fault_check_transition(state_machine_t *p_sm)
{
    if (p_sm->data.fault.mode == FAULT_SHUT_DOWN) {
        state_change_state(p_sm, &state_shutdown);
        return;
    }

    if (p_sm->data.fault.mode == FAULT_AUTO_RECOVERY) {
        state_change_state(p_sm, &state_auto_recovery);
        return;
    }
}

/**
 * @brief   Exit function for fault state
 * @param   p_sm Pointer to state machine instance
 * @return  void
 */
void state_fault_exit(state_machine_t *p_sm)
{
    (void)p_sm;
}

/**
 * @brief   Entry function for auto recovery state
 * @param   p_sm Pointer to state machine instance
 * @return  void
 */
void state_auto_recovery_entry(state_machine_t *p_sm)
{
    (void)p_sm;
}

/**
 * @brief   Process function for auto recovery state
 * @param   p_sm Pointer to state machine instance
 * @return  void
 */
void state_auto_recovery_process(state_machine_t *p_sm)
{
    state_auto_recovery_check_transition(p_sm);
}

/**
 * @brief   Check transition conditions for auto recovery state
 * @param   p_sm Pointer to state machine instance
 * @return  void
 */
void state_auto_recovery_check_transition(state_machine_t *p_sm)
{
    (void)p_sm;
}

/**
 * @brief   Exit function for auto recovery state
 * @param   p_sm Pointer to state machine instance
 * @return  void
 */
void state_auto_recovery_exit(state_machine_t *p_sm)
{
    (void)p_sm;
}

/**
 * @brief   Entry function for shutdown state
 * @param   p_sm Pointer to state machine instance
 * @return  void
 */
void state_shutdown_entry(state_machine_t *p_sm)
{
    (void)p_sm;
}

/**
 * @brief   Process function for shutdown state
 * @param   p_sm Pointer to state machine instance
 * @return  void
 */
void state_shutdown_process(state_machine_t *p_sm)
{
    state_shutdown_check_transition(p_sm);
}

/**
 * @brief   Check transition conditions for shutdown state
 * @param   p_sm Pointer to state machine instance
 * @return  void
 */
void state_shutdown_check_transition(state_machine_t *p_sm)
{
    (void)p_sm;
}

/**
 * @brief   Exit function for shutdown state
 * @param   p_sm Pointer to state machine instance
 * @return  void
 */
void state_shutdown_exit(state_machine_t *p_sm)
{
    (void)p_sm;
}

void state_change_state(state_machine_t *p_sm, state_t *p_state)
{
	p_sm->flag_change_state = true;
	p_sm->next              = p_state;
}
/***************************************************************************************************
 * End of file
 **************************************************************************************************/
