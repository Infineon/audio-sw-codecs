/*
 * (c) 2026, Infineon Technologies AG, or an affiliate of Infineon
 * Technologies AG. All rights reserved.
 * This software, associated documentation and materials ("Software") is
 * owned by Infineon Technologies AG or one of its affiliates ("Infineon")
 * and is protected by and subject to worldwide patent protection, worldwide
 * copyright laws, and international treaty provisions. Therefore, you may use
 * this Software only as provided in the license agreement accompanying the
 * software package from which you obtained this Software. If no license
 * agreement applies, then any use, reproduction, modification, translation, or
 * compilation of this Software is prohibited without the express written
 * permission of Infineon.
 *
 * Disclaimer: UNLESS OTHERWISE EXPRESSLY AGREED WITH INFINEON, THIS SOFTWARE
 * IS PROVIDED AS-IS, WITH NO WARRANTY OF ANY KIND, EXPRESS OR IMPLIED,
 * INCLUDING, BUT NOT LIMITED TO, ALL WARRANTIES OF NON-INFRINGEMENT OF
 * THIRD-PARTY RIGHTS AND IMPLIED WARRANTIES SUCH AS WARRANTIES OF FITNESS FOR A
 * SPECIFIC USE/PURPOSE OR MERCHANTABILITY.
 * Infineon reserves the right to make changes to the Software without notice.
 * You are responsible for properly designing, programming, and testing the
 * functionality and safety of your intended application of the Software, as
 * well as complying with any legal requirements related to its use. Infineon
 * does not guarantee that the Software will be free from intrusion, data theft
 * or loss, or other breaches ("Security Breaches"), and Infineon shall have
 * no liability arising out of any Security Breaches. Unless otherwise
 * explicitly approved by Infineon, the Software may not be used in any
 * application where a failure of the Product or any consequences of the use
 * thereof can reasonably be expected to result in personal injury.
 */

/**
 * @file cy_asc_config_sbc_utils.h
 *
 * @brief This file is the header file for audio software codec library.
 * This library support encoding and decoding operation over various codecs
 */
#ifndef __CY_AUDIO_SW_SBC_UTILS_H__
#define __CY_AUDIO_SW_SBC_UTILS_H__

/*******************************************************************************
 *                      Includes
 ******************************************************************************/
#include "cy_audio_sw_codecs.h"

/*******************************************************************************
 *                      Macros
 ******************************************************************************/
#define SBC_MODE_A2DP       0
#define SBC_MODE_WIDE_BAND  1

/* In final WB Cr, there is only 1 SBC configuration ie)UUID “2”: 2EV3, TeSCO 12 */
#define SBC_WB_SUPPORTED_UUID 2
#define SBC_DEC_BIT_POOL_MIN 2
#define SBC_DEC_BIT_POOL_MAX 250

/*******************************************************************************
 *                      Constants
 ******************************************************************************/

/*******************************************************************************
 *                      Enumerations
 ******************************************************************************/


/*******************************************************************************
 *                      Structure
 ******************************************************************************/
typedef struct
{
    /* number of sub bands */
    uint16_t num_sub_bands;

    /* number of sub Block */
    uint16_t num_sub_blocks;

    /* model */
    uint16_t allocation_method;

    /* channel mode (0 for mono, 1 for Dual, 2 for stereo, 3 for joint stereo) */
    uint16_t channel_mode;

    /* sampling frequency (0 for 16k, 1 for 32k, 2 for 44.1k, 3 for 48k) */
    uint16_t sampling_freq;

    /* bit pool */
    uint16_t bit_pool;

    /* SBC Mode ( 0 for A2DP mode, 1 for WideBand mode) */
    uint16_t sbc_mode;

    /* UUI Id (for WideBand mode only !) */
    uint16_t uui_id;

}sbc_raw_params;

/*******************************************************************************
 *                      API declaration
 ******************************************************************************/
#if 0
uint16_t cy_asc_sbc_sub_band_enum_to_value(const cy_audio_codec_sbc_sub_bands_t e_sub_band);
uint16_t cy_asc_sbc_sub_block_enum_to_value(const cy_audio_codec_sbc_sub_blocks_t e_sub_block);
uint16_t cy_asc_sbc_enum_to_value_sub_bands(const cy_audio_codec_sbc_model_t e_model);
uint16_t cy_asc_sbc_channel_mode_enum_to_value(const cy_audio_codec_sbc_channel_mode_t e_ch_mode);
uint16_t cy_asc_sbc_mode_enum_to_value(const cy_audio_codec_sbc_mode_t e_mode);
#endif
uint16_t cy_asc_sbc_sample_rate_enum_to_value(const cy_audio_sw_codec_sampling_rate_t e_sample_rate);

#if 0
cy_audio_codec_sbc_sub_bands_t cy_asc_sbc_sub_band_value_to_enum(const uint16_t value);
cy_audio_codec_sbc_sub_blocks_t cy_asc_sbc_sub_block_value_to_enum(const uint16_t value);
cy_audio_codec_sbc_model_t cy_asc_sbc_value_to_enum_sub_bands(const uint16_t value);
cy_audio_codec_sbc_channel_mode_t cy_asc_sbc_channel_mode_value_to_enum(const uint16_t value);
cy_audio_codec_sbc_mode_t cy_asc_sbc_mode_value_to_enum(const uint16_t value);
#endif
cy_audio_sw_codec_sampling_rate_t cy_asc_sbc_sample_rate_value_to_enum(const uint16_t value);

#endif /* __CY_AUDIO_SW_SBC_UTILS_H__ */
