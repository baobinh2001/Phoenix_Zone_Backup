/**
 *******************************************************************************
 * @file    meas_lib.h
 * @brief   Header file for measurement module.
 *
 * @defgroup module_group measurement
 * @ingroup  layer_group
 * @brief    Brief description of this module.
 * 
 * @details Detailed description if needed.
 *
 * @version 1.0.0
 * @date    28/10/2025
 * @author  EVSELab Co. Jsc.
 * @{
 *******************************************************************************
 */

#ifndef PHOENIX_LIBRARY_INC_MID_MEAS_LIB_H_
#define PHOENIX_LIBRARY_INC_MID_MEAS_LIB_H_

/*==================================================================================================
 *                                        INCLUDES
 ==================================================================================================*/
/**
 * @brief Include required header files.
 */
#include <stdint.h>
#include <math.h>
#include "_config_lib.h"

#ifdef NON_FPU
    #include "util_iqmath.h"
#endif
/*==================================================================================================
 *                                        DEFINES
 ==================================================================================================*/
#define IQ_MATH_TYPE                15          // Q15 fixed-point format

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
 * @brief Public data types and enumerations for measurement.
 */
typedef enum {
    CNV_Q15         = 0,
    CNV_F32         = 1
} cnv_real_method_e;

typedef struct
{
    #ifdef NON_FPU
        cnv_real_method_e   cnv_real_method;
        uq15_t              adc_resolution;
        uq15_t              raw;               // Raw ADC value
        uq15_t              value_q15;         // Normalized value in Q15
        uq31_t              scale_factor;      // Scaling factor to convert to Q15
        float               high_limit_soft;   // High limit for converting to physical units
        q15_t               offset_q15;        // Calibration offset

        float               value_f32;         // Real value
        float               gain_f32;          // Gain value to convert ADC to real value
        float               offset_f32;        // Offset value to convert ADC to real value
    #else
        float               raw;               // Raw ADC value
        float               value_f32;         // Real value
        float               gain_f32;          // Gain value to convert ADC to real value
        float               offset_f32;        // Offset value to convert ADC to real value
    #endif
} meas_obj_t;

/*==================================================================================================
 *                                   FUNCTION PROTOTYPES
 ==================================================================================================*/
/**
 * @brief Function prototypes for measurement.
 */
#ifdef NON_FPU
    void meas_config_para_q15(meas_obj_t *p_meas_obj, uq31_t scale_factor, uq15_t high_limit_soft, uq15_t adc_resolution);
    void meas_config_para_f32(meas_obj_t *p_meas_obj, float gain, float offset, uq15_t adc_resolution);
    void meas_get_value_q15(meas_obj_t *p_meas_obj);
    void meas_get_value_f32(meas_obj_t *p_meas_obj);
    void meas_get_lpf_q15(meas_obj_t *p_meas_obj, uq15_t alpha);
#else
    void meas_config_obj(meas_obj_t *p_meas_obj, float gain_f32, float offset_f32);
    void meas_get_value_f32(meas_obj_t *p_meas_obj);
    void meas_get_lpf_f32(meas_obj_t *p_meas_obj);
#endif

/*==================================================================================================
 *                                   GLOBAL VARIABLES
 ==================================================================================================*/
/**
 * @brief Extern global variables for measurement.
 */

/** @} */ // End of module_group
/** @} */ // End of layer_group

#endif /* PHOENIX_LIBRARY_INC_MID_MEAS_LIB_H_ */

/***************************************************************************************************
 * End of file
 *************************************************************************************************/
