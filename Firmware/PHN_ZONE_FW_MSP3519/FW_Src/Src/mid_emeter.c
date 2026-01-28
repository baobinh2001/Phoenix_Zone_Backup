/**
 *******************************************************************************
 * @file    mid_emeter.c
 * @brief   Implementation of emeter module.
 *
 * @defgroup emeter_group emeter
 * @ingroup  layer_group
 *
 * @details This file implements the initialization and main process logic of
 *          the emeter module. It provides the core functions for
 *          module operation, state management, and interaction with other
 *          layers.
 *
 * @version 1.0.0
 * @date    16/01/2026
 * @author  QuocUy
 *******************************************************************************
 */

 
/*==================================================================================================
 *                                      INCLUDE FILES
 ==================================================================================================*/
/**
 * @brief Include public and private headers.
 */
#include "mid_emeter.h"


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
void emeter_send_request(emeter_channel_id_e id);
void emeter_get_msg(emeter_channel_id_e id);
void emeter_decode_msg(emeter_channel_id_e id);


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
emeter_inst_t emeter_inst;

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
 * @brief   Initialize the emeter module
 * @details Detailed description of initialization process
 * @return  void
 */
void emeter_init(void)
{
    for (int i = 0; i < EMETER_ID_MAX; i++)
    {
        emeter_inst.obj[i].tran_msg[0] = 1;
        emeter_inst.obj[i].tran_msg[2] = 85;
    }
    
    emeter_inst.obj[EMETER_ID_VOL_1].tran_msg[1] = 240;              // Msg data: 1111 0000
    emeter_inst.obj[EMETER_ID_VOL_2].tran_msg[1] = 208;              // Msg data: 1101 0000
    emeter_inst.obj[EMETER_ID_VOL_3].tran_msg[1] = 128;              // Msg data: 1000 0000
    emeter_inst.obj[EMETER_ID_VOL_4].tran_msg[1] = 160;              // Msg data: 1010 0000
    emeter_inst.obj[EMETER_ID_CUR_1].tran_msg[1] = 224;              // Msg data: 1110 0000           
    emeter_inst.obj[EMETER_ID_CUR_2].tran_msg[1] = 192;              // Msg data: 1100 0000
    emeter_inst.obj[EMETER_ID_CUR_3].tran_msg[1] = 144;              // Msg data: 1001 0000
    emeter_inst.obj[EMETER_ID_CUR_4].tran_msg[1] = 176;              // Msg data: 1011 0000
}

void emeter_update_value(emeter_channel_id_e id)
{
    gpio_clear_pin(GPIO_ID_SPI_CS);
    emeter_send_request(id);
    emeter_get_msg(id);
    emeter_decode_msg(id);
    gpio_set_pin(GPIO_ID_SPI_CS);
    // gpio_toggle_pin(GPIO_ID_LED_MCU_2);
}

void emeter_export_to_meas(meas_emeter_t *p_meas_emeter)
{
    p_meas_emeter->value[EMETER_ID_CUR_1] = emeter_inst.obj[EMETER_ID_CUR_1].value;
    p_meas_emeter->value[EMETER_ID_CUR_2] = emeter_inst.obj[EMETER_ID_CUR_2].value;
    p_meas_emeter->value[EMETER_ID_CUR_3] = emeter_inst.obj[EMETER_ID_CUR_3].value;
    p_meas_emeter->value[EMETER_ID_CUR_4] = emeter_inst.obj[EMETER_ID_CUR_4].value;
    p_meas_emeter->value[EMETER_ID_VOL_1] = emeter_inst.obj[EMETER_ID_VOL_1].value;
    p_meas_emeter->value[EMETER_ID_VOL_2] = emeter_inst.obj[EMETER_ID_VOL_2].value;
    p_meas_emeter->value[EMETER_ID_VOL_3] = emeter_inst.obj[EMETER_ID_VOL_3].value;
    p_meas_emeter->value[EMETER_ID_VOL_4] = emeter_inst.obj[EMETER_ID_VOL_4].value;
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
void emeter_send_request(emeter_channel_id_e id)
{
	for (int i = 0; i < EMT_NUM_OF_TRAN_MSG; i++) {
		// SPI send message function
        spi_transmit_msg(SPI_ID_ENERGY_METER, emeter_inst.obj[id].tran_msg[i]);
	}
}

void emeter_get_msg(emeter_channel_id_e id)
{
    for (int i = 0; i < EMT_NUM_OF_RECV_MSG; i++) {
        // SPI receive message function
        spi_receive_msg(SPI_ID_ENERGY_METER, &emeter_inst.obj[id].recv_msg[i]);
    }
}

void emeter_decode_msg(emeter_channel_id_e id)
{
    // Decode msg
    emeter_inst.obj[id].value = (((uint16_t)emeter_inst.obj[id].recv_msg[1] & 0x03) << 8) + (uint16_t)emeter_inst.obj[id].recv_msg[2];
}

/***************************************************************************************************
 * End of file
 **************************************************************************************************/
