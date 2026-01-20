/**
 *******************************************************************************
 * @file    mid_fault_lib.h
 * @brief   Header file for fault library module.
 *
 * @defgroup module_group fault library
 * @ingroup  layer_group
 * @brief    Brief description of this module.
 * 
 * @details Detailed description if needed.
 *
 * @version 1.0.0
 * @date    29/10/2025
 * @author  EVSELab Co. Jsc.
 * @{
 *******************************************************************************
 */

#ifndef MID_FAULT_LIB_H
#define MID_FAULT_LIB_H

/*==================================================================================================
 *                                        INCLUDES
 ==================================================================================================*/
/**
 * @brief Include required header files.
 */
#include "stdint.h"
#include "math.h"

/*==================================================================================================
 *                                        DEFINES
 ==================================================================================================*/
/**
 * @brief Public constant definitions.
 */
#define FAULT_STT_INIT_VALUE   ((uint32_t)0x00000000U)

#define FAULT_STT_0            ((uint32_t)(1U << 0))
#define FAULT_STT_1            ((uint32_t)(1U << 1))
#define FAULT_STT_2            ((uint32_t)(1U << 2))
#define FAULT_STT_3            ((uint32_t)(1U << 3))
#define FAULT_STT_4            ((uint32_t)(1U << 4))
#define FAULT_STT_5            ((uint32_t)(1U << 5))
#define FAULT_STT_6            ((uint32_t)(1U << 6))
#define FAULT_STT_7            ((uint32_t)(1U << 7))
#define FAULT_STT_8            ((uint32_t)(1U << 8))
#define FAULT_STT_9            ((uint32_t)(1U << 9))
#define FAULT_STT_10           ((uint32_t)(1U << 10))
#define FAULT_STT_11           ((uint32_t)(1U << 11))
#define FAULT_STT_12           ((uint32_t)(1U << 12))
#define FAULT_STT_13           ((uint32_t)(1U << 13))
#define FAULT_STT_14           ((uint32_t)(1U << 14))
#define FAULT_STT_15           ((uint32_t)(1U << 15))
#define FAULT_STT_16           ((uint32_t)(1U << 16))
#define FAULT_STT_17           ((uint32_t)(1U << 17))
#define FAULT_STT_18           ((uint32_t)(1U << 18))
#define FAULT_STT_19           ((uint32_t)(1U << 19))
#define FAULT_STT_20           ((uint32_t)(1U << 20))
#define FAULT_STT_21           ((uint32_t)(1U << 21))
#define FAULT_STT_22           ((uint32_t)(1U << 22))
#define FAULT_STT_23           ((uint32_t)(1U << 23))
#define FAULT_STT_24           ((uint32_t)(1U << 24))
#define FAULT_STT_25           ((uint32_t)(1U << 25))
#define FAULT_STT_26           ((uint32_t)(1U << 26))
#define FAULT_STT_27           ((uint32_t)(1U << 27))
#define FAULT_STT_28           ((uint32_t)(1U << 28))
#define FAULT_STT_29           ((uint32_t)(1U << 29))
#define FAULT_STT_30           ((uint32_t)(1U << 30))
#define FAULT_STT_31           ((uint32_t)(1U << 31))

/*==================================================================================================
 *                                        MACROS
 ==================================================================================================*/
/**
 * @brief Public macro definitions.
 */

/*==================================================================================================
 *                                   TYPE DEFINITIONS
 ==================================================================================================*/
/**
 * @brief Public data types and enumerations for fault library.
 */
typedef enum {
    FAULT_NONE          = 0,
    FAULT_AUTO_RECOVERY = 1,
    FAULT_SHUT_DOWN     = 2
} fault_mode_t;

typedef struct {
    uint32_t cnt_debounce;
} fault_obj_t;

/*==================================================================================================
 *                                   FUNCTION PROTOTYPES
 ==================================================================================================*/
/**
 * @brief Function prototypes for fault library.
 */

/*==================================================================================================
 *                                   GLOBAL VARIABLES
 ==================================================================================================*/
/**
 * @brief Extern global variables for fault library.
 */

/** @} */ // End of module_group
/** @} */ // End of layer_group

#endif /* MID_FAULT_LIB_H */

/***************************************************************************************************
 * End of file
 *************************************************************************************************/
