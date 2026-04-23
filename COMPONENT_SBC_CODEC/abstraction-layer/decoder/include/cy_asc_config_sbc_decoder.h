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
 * @file cy_asc_config_sbc_decoder.h
 *
 * @brief This file is the header file for audio software codec library.
 * This library support encoding and decoding operation over various codecs
 *
 */
#ifndef __CY_ASC_CONFIG_SBC_DECODER_H__
#define __CY_ASC_CONFIG_SBC_DECODER_H__

#ifdef __cplusplus
extern "C"
{
#endif

/*******************************************************************************
 *                      Structures
 ******************************************************************************/

/**
 * SBC decoder additional config structure
 */
typedef struct
{
    /**
     * SBC mode,  0 for A2DP mode, 1 for WideBand mode
     */
    uint16_t sbc_mode;

    /**
     * UUID to be used. Need for SBC Wideband
     * Currently UUID 2 value is supported in encoder and decoder
     * which corresponds to the below values,
     *      * Sub Band 8
     *      * Block 15
     *      * Bit Bool 26
     *      * Channel mode to Mono
     *      * Allocation method to Loudness
     *      * Sampling Freq to 16K
     */
    uint16_t uui_id;

}cy_asc_sbc_decode_config_t;


/**
 * SBC encoder additional config structure
 */
typedef struct
{
    /**
     *  Number of sub bands - (4 or 8)
     */
    uint16_t sub_bands;

    /**
     * Number of sub blocks (4 or 8 or 12 or 16)
     */
    uint16_t sub_blocks;

    /**
     * Allocation method (Loudness:0 (SBC_LOUDNESS) , SNR: 1(SBC_SNR))
     */
    uint16_t allocation_method;

    /**
     * channel mode (0 for mono, 1 for Dual, 2 for stereo, 3 for joint stereo)
     */
    uint16_t channel_mode;

    /**
     * Bit pool, ranging from 2 to 250
     */
    uint16_t bit_pool;

    /**
     * SBC mode,  0 for A2DP mode, 1 for WideBand mode
     */
    uint16_t sbc_mode;

    /**
     * UUID to be used. Need only for SBC Wideband
     * Currently UUID 2 value is supported in encoder and decoder
     * which corresponds to the below values,
     *      * Sub Band 8
     *      * Block 15
     *      * Bit Bool 26
     *      * Channel mode to Mono
     *      * Allocation method to Loudness
     *      * Sampling Freq to 16K
     */
    uint16_t uui_id;

}cy_asc_sbc_decode_stream_info_t;

#ifdef __cplusplus
}
#endif
#endif // __CY_ASC_CONFIG_SBC_DECODER_H__
