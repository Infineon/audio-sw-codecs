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
 * @file cy_audio_sw_codecs_const.c
 *
 * @brief This file is the source file for audio software codec library.
 * This library support encoding and decoding operation over various codecs
 */

/*******************************************************************************
 *                      Includes
 ******************************************************************************/
#include "cy_audio_sw_codecs_common.h"

/*******************************************************************************
 *                      Macros
 ******************************************************************************/

/*******************************************************************************
 *                      Enumerations
 ******************************************************************************/

/*******************************************************************************
 *                      Const
 ******************************************************************************/

/* Available codecs */
#ifdef ENABLE_LC3_ENCODE
extern const cy_audio_sw_codec_encoder_ops_t cy_audio_sw_encode_lc3;
#endif /* ENABLE_LC3_CODEC */

#ifdef ENABLE_LC3_DECODE
extern const cy_audio_sw_codec_decoder_ops_t cy_audio_sw_decode_lc3;
#endif /* ENABLE_LC3_DECODE */

#ifdef ENABLE_OPUS_ENCODE
extern const cy_audio_sw_codec_encoder_ops_t cy_audio_sw_encode_opus;
#endif /* ENABLE_OPUS_ENCODE */

#ifdef ENABLE_SBC_DECODE
extern const cy_audio_sw_codec_decoder_ops_t cy_audio_sw_decode_sbc;
#endif /* ENABLE_SBC_DECODE */

#ifdef ENABLE_SBC_ENCODE
extern const cy_audio_sw_codec_encoder_ops_t cy_audio_sw_encode_sbc;
#endif /* ENABLE_SBC_ENCODE */

#ifdef ENABLE_MP3_DECODE
extern const cy_audio_sw_codec_decoder_ops_t cy_audio_sw_decode_mp3;
#endif /* ENABLE_MP3_DECODE */

#ifdef ENABLE_OPUS_DECODE
extern const cy_audio_sw_codec_decoder_ops_t cy_audio_sw_decode_opus;
#endif /* ENABLE_OPUS_DECODE */

#ifdef ENABLE_HEAAC_DECODE
extern const cy_audio_sw_codec_decoder_ops_t cy_audio_sw_decode_heaac;
#endif /* ENABLE_HEAAC_DECODE */


const cy_audio_sw_codec_encoder_ops_t *const audio_sw_encode_ops[] =
{
#ifdef ENABLE_LC3_ENCODE
   &cy_audio_sw_encode_lc3,
#endif /* ENABLE_LC3_ENCODE */

#ifdef ENABLE_OPUS_ENCODE
    &cy_audio_sw_encode_opus,
#endif /* ENABLE_OPUS_ENCODE */

#ifdef ENABLE_SBC_ENCODE
    &cy_audio_sw_encode_sbc,
#endif /* ENABLE_SBC_ENCODE */

   /* End of data */
   NULL
};

const cy_audio_sw_codec_decoder_ops_t *const audio_sw_decode_ops[] =
{
#ifdef ENABLE_LC3_DECODE
   &cy_audio_sw_decode_lc3,
#endif /* ENABLE_LC3_ENCODE */

#ifdef ENABLE_SBC_DECODE
    &cy_audio_sw_decode_sbc,
#endif /* ENABLE_SBC_DECODE */

#ifdef ENABLE_MP3_DECODE
   &cy_audio_sw_decode_mp3,
#endif /* ENABLE_MP3_DECODE */

#ifdef ENABLE_OPUS_DECODE
    &cy_audio_sw_decode_opus,
#endif /* ENABLE_OPUS_DECODE */

#ifdef ENABLE_HEAAC_DECODE
    &cy_audio_sw_decode_heaac,
#endif /* ENABLE_HEAAC_DECODE */

   /* End of data */
   NULL
};