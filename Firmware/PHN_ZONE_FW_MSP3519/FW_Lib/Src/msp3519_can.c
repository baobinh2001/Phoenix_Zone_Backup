/**
 *******************************************************************************
 * @file    msp3519_can.c
 * @brief   Implementation of CAN module.
 *
 * @defgroup can_group can
 * @ingroup  layer_group
 *
 * @details This file implements the initialization and main process logic of
 *          the CAN module. It provides the core functions for MCAN peripheral
 *          operation, state management, and interaction with other layers.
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
#include "msp3519_can.h"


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
static void msp3519_can_config(can_ctx_t* ctx);
static void msp3519_can_transmit(can_ctx_t* ctx);
static void msp3519_can_get_msg(can_ctx_t* ctx);
static void msp3519_can_get_rx_stt(can_ctx_t* ctx);
static void msp3519_can_clear_rx_stt(can_ctx_t* ctx);

/***************************************************************************************************
* Naming Conventions for LOCAL FUNCTIONS:
* ---------------------------------------
* - Private functions: static <module>_<action>_<object>()
* - Always declare as static
* - Use lower_snake_case
* - Examples:
*   static void can_process_rx_fifo(can_ctx_t* p_ctx);
*   static bool can_validate_message(DL_MCAN_TxBufElement* p_msg);
**************************************************************************************************/

/*==================================================================================================
 *                                        VARIABLES
 ==================================================================================================*/
/**
 * @brief Module-scope variables.
 */
static can_method_t msp3519_can_std_method = {
    .config       = msp3519_can_config,
    .transmit     = msp3519_can_transmit,
    .get_msg      = msp3519_can_get_msg,
    .get_rx_stt   = msp3519_can_get_rx_stt,
    .clear_rx_stt = msp3519_can_clear_rx_stt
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
*   static can_state_t can_state = CAN_STATE_IDLE;
*   static uint32_t can_tx_count = 0U;
**************************************************************************************************/

/*==================================================================================================
 *                                    FUNCTION DEFINITIONS
 ==================================================================================================*/
/**
 * @brief   Function description
 * @param   parameter description
 * @return  return value description
 */
void can_create_method(can_obj_t *p_can_obj)
{
    p_can_obj->method = &msp3519_can_std_method;
}

void msp3519_can_config(can_ctx_t* ctx)
{
    // Init CAN Peripheral
    ctx->hw_cfg.can_tx_msg.id = ((uint32_t)(0x4)) << 18U;
    /* Transmit data frame. */
    ctx->hw_cfg.can_tx_msg.rtr = 0U;
    /* 11-bit standard identifier. */
    ctx->hw_cfg.can_tx_msg.xtd = 0U;
    /* ESI bit in CAN FD format depends only on gError passive flag. */
    ctx->hw_cfg.can_tx_msg.esi = 0U;
    /* Transmitting 4 bytes. */
    ctx->hw_cfg.can_tx_msg.dlc = 1U;
    /* CAN FD frames transmitted with bit rate switching. */
    ctx->hw_cfg.can_tx_msg.brs = 1U;
    /* Frame transmitted in CAN FD format. */
    ctx->hw_cfg.can_tx_msg.fdf = 1U;
    /* Store Tx events. */
    ctx->hw_cfg.can_tx_msg.efc = 1U;
    /* Message Marker. */
    ctx->hw_cfg.can_tx_msg.mm = 0xAAU;
}

void msp3519_can_transmit(can_ctx_t* ctx)
{
    ctx->hw_cfg.can_tx_msg.data[0] = ctx->sw_data.tx_msg;
    DL_MCAN_writeMsgRam(ctx->hw_cfg.can_base, DL_MCAN_MEM_TYPE_BUF, 1U, &ctx->hw_cfg.can_tx_msg);
    DL_MCAN_TXBufAddReq(ctx->hw_cfg.can_base, 1U);
}

void msp3519_can_get_msg(can_ctx_t* ctx)
{
    DL_MCAN_readMsgRam(ctx->hw_cfg.can_base, DL_MCAN_MEM_TYPE_BUF, 0U, 0U, &ctx->hw_cfg.can_rx_msg);
    ctx->sw_data.rx_msg = ctx->hw_cfg.can_rx_msg.data[0];
}

void msp3519_can_get_rx_stt(can_ctx_t* ctx)
{
    DL_MCAN_getNewDataStatus(ctx->hw_cfg.can_base, &ctx->hw_cfg.can_rx_stt);
}

void msp3519_can_clear_rx_stt(can_ctx_t* ctx)
{
    DL_MCAN_clearNewDataStatus(ctx->hw_cfg.can_base, &ctx->hw_cfg.can_rx_stt);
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


/***************************************************************************************************
 * End of file
 **************************************************************************************************/
