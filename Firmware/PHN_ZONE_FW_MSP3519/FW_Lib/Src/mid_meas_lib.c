/**
 *******************************************************************************
 * @file    meas_lib.c
 * @brief   Implementation of module_name module.
 *
 * @defgroup module_group module_name
 * @ingroup  layer_group
 *
 * @details This file implements the initialization and main process logic of
 *          the module_name module. It provides the core functions for
 *          module operation, state management, and interaction with other
 *          layers.
 *
 * @version 1.0.0
 * @date    28/10/2025
 * @author  EVSELab Co. Jsc.
 *******************************************************************************
 */

 
/*==================================================================================================
 *                                      INCLUDE FILES
 ==================================================================================================*/
/**
 * @brief Include public and private headers.
 */
#include "mid_meas_lib.h"


/*==================================================================================================
 *                                      LOCAL DEFINES
 ==================================================================================================*/
/**
 * @brief Local constant definitions.
 */


/*==================================================================================================
 *                                      LOCAL MACROS
 ==================================================================================================*/
/**
 * @brief Local macro definitions.
 */


/*==================================================================================================
 *                                      LOCAL TYPEDEFS
 ==================================================================================================*/
/**
 * @brief Private data types and enumerations.
 */


/*==================================================================================================
 *                                   LOCAL FUNCTION PROTOTYPES
 ==================================================================================================*/
/**
 * @brief Static helper function prototypes.
 */


/*==================================================================================================
 *                                        VARIABLES
 ==================================================================================================*/
/**
 * @brief Module-scope variables.
 */


/*==================================================================================================
 *                                    FUNCTION DEFINITIONS
 ==================================================================================================*/
#ifdef NON_FPU
    void meas_config_para_q15(meas_obj_t *p_meas_obj, uq31_t scale_factor, uq15_t high_limit_soft, uq15_t adc_resolution)
    {
        p_meas_obj->cnv_real_method = CNV_Q15;
        p_meas_obj->scale_factor    = scale_factor;
        p_meas_obj->high_limit_soft = high_limit_soft;
        p_meas_obj->adc_resolution  = adc_resolution;
        p_meas_obj->raw             = 0;
        p_meas_obj->value_q15       = 0;
        p_meas_obj->offset_q15      = 0;
        p_meas_obj->value_f32       = 0.0;
        p_meas_obj->gain_f32        = 0.0;
        p_meas_obj->offset_f32      = 0.0;
    }

    void meas_config_para_f32(meas_obj_t *p_meas_obj, float gain, float offset, uq15_t adc_resolution)
    {
        p_meas_obj->cnv_real_method = CNV_F32;
        p_meas_obj->gain_f32        = gain;
        p_meas_obj->offset_f32      = offset;
        p_meas_obj->adc_resolution  = adc_resolution;
        p_meas_obj->raw             = 0;
        p_meas_obj->value_f32       = 0.0;
        p_meas_obj->scale_factor    = 0;
        p_meas_obj->high_limit_soft = 0;
        p_meas_obj->value_q15       = 0;
        p_meas_obj->offset_q15      = 0;
    }

    void meas_get_value_q15(meas_obj_t *p_meas_obj)
    {
        if (p_meas_obj->cnv_real_method == CNV_Q15) {
            if (p_meas_obj->adc_resolution >= IQ_MATH_TYPE) {
                p_meas_obj->value_q15 = _q15_mul(p_meas_obj->raw >> (p_meas_obj->adc_resolution - IQ_MATH_TYPE) , p_meas_obj->scale_factor);
            } else {
                p_meas_obj->value_q15 = _q15_mul(p_meas_obj->raw << (IQ_MATH_TYPE - p_meas_obj->adc_resolution) , p_meas_obj->scale_factor);
            }            
        } else {
            if (p_meas_obj->adc_resolution >= IQ_MATH_TYPE) {
                p_meas_obj->value_q15 = _q15_mul(p_meas_obj->raw >> (p_meas_obj->adc_resolution - IQ_MATH_TYPE) , _q15(1));
            } else {
                p_meas_obj->value_q15 = _q15_mul(p_meas_obj->raw << (IQ_MATH_TYPE - p_meas_obj->adc_resolution) , _q15(1));
            }               
        }
    }

    void meas_get_value_f32(meas_obj_t *p_meas_obj)
    {
        if (p_meas_obj->cnv_real_method == CNV_Q15) {
            p_meas_obj->value_f32 = _q15_i2f((p_meas_obj->value_q15) * p_meas_obj->high_limit_soft);
        } else p_meas_obj->value_f32 = p_meas_obj->raw * p_meas_obj->gain_f32 + p_meas_obj->offset_f32;
    }

    void meas_get_lpf_q15(meas_obj_t *p_meas_obj, uq15_t alpha)
    {

    }
#else
    void meas_config_obj(meas_obj_t *p_meas_obj, float gain_f32, float offset_f32)
    {
        p_meas_obj->gain_f32   = gain_f32;
        p_meas_obj->offset_f32 = offset_f32;
        p_meas_obj->raw        = 0u;
        p_meas_obj->value_f32  = 0.0f;
    }

    void meas_get_value_f32(meas_obj_t *p_meas_obj)
    {
        p_meas_obj->value_f32 = ((float)p_meas_obj->raw) * p_meas_obj->gain_f32 + p_meas_obj->offset_f32;
    }

    void meas_get_lpf_f32(meas_obj_t *p_meas_obj)
    {

    }
#endif



/*==================================================================================================
 *                               LOCAL FUNCTION DEFINITIONS
 ==================================================================================================*/

/***************************************************************************************************
 * End of file
 *************************************************************************************************/
