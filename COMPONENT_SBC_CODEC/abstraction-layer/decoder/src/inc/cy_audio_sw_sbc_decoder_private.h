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
 * @file cy_audio_sw_sbc_decoder_private.h
 *
 * @brief This file is the header file for audio software codec library.
 * This library support encoding and decoding operation over various codecs
 */

#ifndef __CY_AUDIO_SW_SBC_DECODER_PVT_H__
#define __CY_AUDIO_SW_SBC_DECODER_PVT_H__

#ifdef __cplusplus
extern "C"
{
#endif

/*******************************************************************************
 *                      Includes
 ******************************************************************************/
#include "sbc_decoder.h"
#include "sbc_dec_func_declare.h"

#include "cy_audio_sw_codecs_common.h"
#include "cy_audio_sw_codecs_private.h"

/*******************************************************************************
 *                      Macros
 ******************************************************************************/
#define SBC_ENC_HEADER_LEN 4
#define SBC_ENC_HEADER_BUFF_LEN 4*20
/*******************************************************************************
 *                      Enumerations
 ******************************************************************************/

typedef enum sbc_dec_stream_info_state
{
    /* stream info not available */
    ASC_SBC_DEC_STRM_INFO_NOT_AVAILABLE,

    /* stream info available */
    ASC_SBC_DEC_STRM_INFO_AVAILABLE,
}sbc_dec_stream_info_state_t;

typedef enum sbc_decode_state
{
    /* Invalid state */
    ASC_SBC_DEC_STATE_INVALID,

    ASC_SBC_DEC_STATE_ALGO_NOT_INITIALIZED,

    /* Read next frame or header */
    ASC_SBC_DEC_PARSE_HEADER,

    /* Decode frame */
    ASC_SBC_DEC_DECODE_FRAME,

    /* Max state */
    ASC_SBC_DEC_DECODE_MAX,

}sbc_decode_state_t;

/*******************************************************************************
 *                      struct
 ******************************************************************************/


typedef struct sbc_decoder_handle_
{

    /* SBC decoder handle */
    SBC_DEC_PARAMS *decoder;

    // /* To hold all the allocated memory */
    // void* memory_alloc[MAX_MEM_ALLOCS_ENC];

    // /* Memory allocated count */
    // uint8_t malloc_count;

    /* Input Buffer Buffer */
    cy_audio_sw_buff_t  input_buff;

    // /* Buffer to hold the header */
    cy_audio_sw_buff_t  header_buff;

    /* Recommended out size */
    uint32_t recommended_out_size;

    /* Decode state */
    sbc_decode_state_t decode_state;

    /* Stream info */
    cy_audio_sw_codec_stream_info_t stream_info;

    /* Stream info state */
    sbc_dec_stream_info_state_t stream_info_state;

    /* Encoder config */
    cy_audio_sw_codec_decode_config_t dec_config;

    // /* SBC param in raw values */
    // sbc_raw_params raw_param;

    /* Last parsed Frame Length */
    uint32_t frame_len;



}sbc_decoder_handle;

/*******************************************************************************
 *                      typedef
 ******************************************************************************/
typedef sbc_decoder_handle * sbc_decoder_handle_t;

#ifdef __cplusplus
}
#endif

#endif /* __CY_AUDIO_SW_SBC_DECODER_PVT_H__ */
