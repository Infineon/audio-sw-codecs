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
 * @file cy_audio_sw_codec_utils.h
 *
 * @brief This file is the header file for audio software codec library.
 * This library support encoding and decoding operation over various codecs
 */

#ifndef __CY_AUDIO_SW_CODECS_UTILS_H__
#define __CY_AUDIO_SW_CODECS_UTILS_H__

#ifdef __cplusplus
extern "C"
{
#endif
/*******************************************************************************
 *                      Includes
 ******************************************************************************/
#include "cy_audio_sw_codecs.h"

/*******************************************************************************
 *                      Macros
 ******************************************************************************/
#define IS_SUFFICIENT_BUFF_LEN(_BUFF_LEN_,_REQ_LEN_) (_BUFF_LEN_ >= (_REQ_LEN_))?true:false

/* Macro to get the Max data len can be used */
#define GET_DATA_LEN_TO_COPY(BUFF_MAX_LEN,BUFF_PRE_FILL_LEN, DATA_LEN)  ((BUFF_MAX_LEN-BUFF_PRE_FILL_LEN) < DATA_LEN)?(BUFF_MAX_LEN-BUFF_PRE_FILL_LEN):DATA_LEN;
/*******************************************************************************
 *                      Constants
 ******************************************************************************/

/*******************************************************************************
 *                      Enumerations
 ******************************************************************************/

/**
 * @brief Convert the enum sampling rate to actual value
 *
 * @param e_sample_rate [in]sampling rate enum
 * @return uint32_t sampling rate value
 */
uint32_t cy_audio_sw_codec_get_sampling_rate(cy_audio_sw_codec_sampling_rate_t e_sample_rate);

/**
 * @brief Convert the actual sampling rate to enum
 *
 * @param sample_rate [in]sampling rate value
 * @return cy_audio_sw_codec_sampling_rate_t - sampling rate enum
 */
cy_audio_sw_codec_sampling_rate_t cy_audio_sw_codec_get_sampling_rate_enum(uint32_t sample_rate);

/**
 * @brief Conver the enum to actual value
 *
 * @param e_channel input enum cy_audio_sw_codec_channel_t
 * @return uint8_t  Number of channels
 */
uint8_t cy_audio_sw_codec_get_channel_num(cy_audio_sw_codec_channel_t e_channel);

/**
 * @brief Conver the actual value to enum
 *
 * @param channel Number of channels
 * @return cy_audio_sw_codec_channel_t out enum cy_audio_sw_codec_channel_t
 */
cy_audio_sw_codec_channel_t cy_audio_sw_codec_get_channel_enum(uint8_t channel);

/**
 * @brief get bitwidth in values
 *
 * @param e_bitwidth enum of cy_audio_sw_codec_bitwidth_t
 * @return uint8_t  value after conversion
 */
uint8_t cy_audio_sw_codec_get_bitwidth(cy_audio_sw_codec_bitwidth_t e_bitwidth);

/**
 * @brief get the enum bitwidth
 *
 * @param bitwidth bandwith value
 * @return cy_audio_sw_codec_bitwidth_t - enum of cy_audio_sw_codec_bitwidth_t
 */
cy_audio_sw_codec_bitwidth_t cy_audio_sw_codec_get_bitwidth_enum(uint8_t bitwidth);

/**
 * @brief convert the bitrate value to enum cy_audio_sw_codec_bitrate_t
 *
 * @param bitrate - bitrate value
 * @return cy_audio_sw_codec_bitrate_t
 */
cy_audio_sw_codec_bitrate_t cy_audio_sw_codec_get_bitrate_enum(uint32_t bitrate);

/**
 * @brief convert the bitrate cy_audio_sw_codec_bitrate_t enum to value
 *
 * @param e_bitrate bitrate value enum
 * @return uint32_t - bitrate value
 */
uint32_t cy_audio_sw_codec_get_bitrate_num(cy_audio_sw_codec_bitrate_t e_bitrate);

/**
 * @brief convert the frame ms cy_audio_sw_codec_frame_ms_t enum to value
 *
 * @param e_bitrate frame ms value enum
 * @return uint32_t - frame ms value
 */
uint32_t cy_audio_sw_codec_get_frame_ms(cy_audio_sw_codec_frame_ms_t e_frame_ms);

/**
 * @brief convert the frame ms value to cy_audio_sw_codec_bitrate_t
 *
 * @param value frame ms value
 * @return cy_audio_sw_codec_frame_ms_t - frame ms enum
 */
cy_audio_sw_codec_frame_ms_t cy_audio_sw_codec_get_frame_ms_enum(uint32_t value);
#ifdef __cplusplus
}
#endif

#endif /* __CY_AUDIO_SW_CODECS_UTILS_H__ */
