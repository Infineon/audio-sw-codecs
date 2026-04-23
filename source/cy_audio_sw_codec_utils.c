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
 * @file cy_audio_sw_codecs_utils.c
 *
 * @brief This file is the source file for audio software codec library.
 * This library support encoding and decoding operation over various codecs
 */

/*******************************************************************************
 *                      Includes
 ******************************************************************************/
#include "cy_audio_sw_codecs.h"
/*******************************************************************************
 *                      Macros
 ******************************************************************************/

/*******************************************************************************
 *                      Enumerations
 ******************************************************************************/

/*******************************************************************************
 *                      Function decelerations
 ******************************************************************************/

/*******************************************************************************
 *                      Function definations
 ******************************************************************************/
uint32_t cy_audio_sw_codec_get_sampling_rate(cy_audio_sw_codec_sampling_rate_t e_sample_rate)
{
    uint32_t value = 0;
     switch (e_sample_rate)
     {
        case  CY_AUDIO_CODEC_SAMPLING_RATE_16000HZ:
        {
            value = 16000;
        }
        break;

        case CY_AUDIO_CODEC_SAMPLING_RATE_32000HZ:
        {
            value = 32000;
        }
        break;

        case CY_AUDIO_CODEC_SAMPLING_RATE_44100HZ:
        {
            value = 44100;
        }
        break;

        case CY_AUDIO_CODEC_SAMPLING_RATE_48000HZ:
        {
            value = 48000;
        }
        break;

        default:
            break;
     }

     return value;
}

cy_audio_sw_codec_sampling_rate_t cy_audio_sw_codec_get_sampling_rate_enum(uint32_t sample_rate)
{
    cy_audio_sw_codec_sampling_rate_t value = CY_AUDIO_CODEC_SAMPLING_RATE_UNKNOWN;
     switch (sample_rate)
     {
        case  16000:
        {
            value = CY_AUDIO_CODEC_SAMPLING_RATE_16000HZ;
        }
        break;

        case 32000:
        {
            value = CY_AUDIO_CODEC_SAMPLING_RATE_32000HZ;
        }
        break;

        case 44100:
        {
            value = CY_AUDIO_CODEC_SAMPLING_RATE_44100HZ;
        }
        break;

        case 48000:
        {
            value = CY_AUDIO_CODEC_SAMPLING_RATE_48000HZ;
        }
        break;

        default:
        break;
     }

     return value;
}

uint8_t cy_audio_sw_codec_get_channel_num(cy_audio_sw_codec_channel_t e_channel)
{
    uint8_t value = 0;
    switch (e_channel)
    {
        case CY_AUDIO_CODEC_CHANNEL_MONO:
        {
            value = 1;
        }
        break;

        case CY_AUDIO_CODEC_CHANNEL_STEREO:
        {
            value = 2;
        }
        break;

        default:
        {
            value = 1;
        }
        break;
    }
    return value;
}

cy_audio_sw_codec_channel_t cy_audio_sw_codec_get_channel_enum(uint8_t channel)
{
    cy_audio_sw_codec_channel_t value = CY_AUDIO_CODEC_CHANNEL_UNKNOWN;
    switch (channel)
    {
        case 1:
        {
            value = CY_AUDIO_CODEC_CHANNEL_MONO;
        }
        break;

        case 2:
        {
            value = CY_AUDIO_CODEC_CHANNEL_STEREO;
        }
        break;

        default:
        break;
    }
    return value;
}

uint8_t cy_audio_sw_codec_get_bitwidth(cy_audio_sw_codec_bitwidth_t e_bitwidth)
{
    uint8_t value = 16;
    switch (e_bitwidth)
    {
        case CY_AUDIO_CODEC_BITWIDTH_16:
        {
            value = 16;
        }
        break;

        case CY_AUDIO_CODEC_BITWIDTH_24:
        {
            value = 24;
        }
        break;

        case CY_AUDIO_CODEC_BITWIDTH_32:
        {
            value = 32;
        }
        break;

        default:
        break;
    }

    return value;
}

cy_audio_sw_codec_bitwidth_t cy_audio_sw_codec_get_bitwidth_enum(uint8_t bitwidth)
{
    cy_audio_sw_codec_bitwidth_t e_value = CY_AUDIO_CODEC_BITWIDTH_16;
    switch (bitwidth)
    {
        case 16:
        {
            e_value = CY_AUDIO_CODEC_BITWIDTH_16;
        }
        break;

        case 24:
        {
            e_value = CY_AUDIO_CODEC_BITWIDTH_24;
        }
        break;

        case 32:
        {
            e_value = CY_AUDIO_CODEC_BITWIDTH_32;
        }
        break;

        default:
        break;
    }

    return e_value;
}

uint32_t cy_audio_sw_codec_get_bitrate_num(cy_audio_sw_codec_bitrate_t e_bitrate)
{
    uint32_t value = 0;
     switch (e_bitrate)
     {
        case CY_AUDIO_CODEC_BITRATE_32kbps:
        {
            value = 32000;
        }
        break;

        case CY_AUDIO_CODEC_BITRATE_64kbps:
        {
            value = 64000;
        }
        break;

        case CY_AUDIO_CODEC_BITRATE_96kbps:
        {
            value = 96000;
        }
        break;

        case CY_AUDIO_CODEC_BITRATE_128kbps:
        {
            value = 128000;
        }
        break;

        case CY_AUDIO_CODEC_BITRATE_196kbps:
        {
            value = 196000;
        }
        break;

        case CY_AUDIO_CODEC_BITRATE_320kbps:
        {
            value = 320000;
        }
        break;

        default:
        break;
     }

     return value;
}

cy_audio_sw_codec_bitrate_t cy_audio_sw_codec_get_bitrate_enum(uint32_t bitrate)
{
    cy_audio_sw_codec_bitrate_t ebitrate = CY_AUDIO_CODEC_BITRATE_UNKNOWN;
     switch (bitrate)
     {
        case 36000:
        {
            ebitrate = CY_AUDIO_CODEC_BITRATE_32kbps;
        }
        break;

        case 96000:
        {
            ebitrate = CY_AUDIO_CODEC_BITRATE_96kbps;
        }
        break;

        case 128000:
        {
            ebitrate = CY_AUDIO_CODEC_BITRATE_128kbps;
        }
        break;

        case 196000:
        {
            ebitrate = CY_AUDIO_CODEC_BITRATE_196kbps;
        }
        break;

        case 320000:
        {
            ebitrate = CY_AUDIO_CODEC_BITRATE_320kbps;
        }
        break;

        default:
            break;
     }

     return ebitrate;
}

uint32_t cy_audio_sw_codec_get_frame_ms(cy_audio_sw_codec_frame_ms_t e_frame_ms)
{
    uint32_t value = 10;
    switch (e_frame_ms)
    {
        case CY_AUDIO_CODEC_FRAME_MS_10:
        {
            value = 10;
        }
        break;

        case CY_AUDIO_CODEC_FRAME_MS_20:
        {
            value = 20;
        }
        break;

        default:
        break;
    }

    return value;
}

cy_audio_sw_codec_frame_ms_t cy_audio_sw_codec_get_frame_ms_enum(uint32_t value)
{
    cy_audio_sw_codec_frame_ms_t e_frame_ms = CY_AUDIO_CODEC_FRAME_MS_10;

        switch (value)
    {
        case 10:
        {
            e_frame_ms = CY_AUDIO_CODEC_FRAME_MS_10;
        }
        break;

        case 20:
        {
            e_frame_ms = CY_AUDIO_CODEC_FRAME_MS_20;
        }
        break;

        default:
        break;
    }

    return e_frame_ms;
}