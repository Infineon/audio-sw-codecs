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
 * @file cy_audio_sw_codecs_log.h
 *
 * @brief This file is the header file for audio software codec library.
 * This library support encoding and decoding operation over various codecs
 */

#ifndef __CY_AUDIO_SW_CODECS_LOG_H__
#define __CY_AUDIO_SW_CODECS_LOG_H__

#if (ENABLE_ASC_LOGS >= 1)
#include <stdio.h>
#include <inttypes.h>
#endif

#ifdef __cplusplus
extern "C" {
#endif

#if ENABLE_ASC_LOGS == 3
#define cy_asc_log_info(format, ...) printf("[ASC] %s %d> " format " \n", __FUNCTION__, __LINE__, ##__VA_ARGS__);
#define cy_asc_log_err(ret_val, format, ...) printf("[ASC] %s %d> #Err:0x%"PRIx32" " format " \n", __FUNCTION__, __LINE__, (uint32_t)ret_val, ##__VA_ARGS__);
#ifdef ENABLE_ASC_DBG_LOGS
#define cy_asc_log_dbg(format, ...) printf("[ASC] %s %d> " format " \n", __FUNCTION__, __LINE__, ##__VA_ARGS__);
#else
#define cy_asc_log_dbg(format, ...)
#endif
#elif ENABLE_ASC_LOGS == 2
#define cy_asc_log_info(format, ...) printf("[ASC] " format " \n", ##__VA_ARGS__);
#define cy_asc_log_err(ret_val, format, ...) printf("[ASC] #Err:0x%"PRIx32" " format " \n", (uint32_t)ret_val, ##__VA_ARGS__);
#ifdef ENABLE_ASC_DBG_LOGS
#define cy_asc_log_dbg(format, ...) printf("[ASC] " format " \n", ##__VA_ARGS__);
#else
#define cy_asc_log_dbg(format, ...)
#endif
#elif ENABLE_ASC_LOGS
#include "cy_log.h"
#define cy_asc_log_info(format, ...) cy_log_msg(CYLF_MIDDLEWARE, CY_LOG_INFO, "[ASC] " format " \n", ##__VA_ARGS__);
#define cy_asc_log_err(ret_val, format, ...) cy_log_msg(CYLF_MIDDLEWARE, CY_LOG_ERR, "[ASC] [Err:0x%"PRIx32"] " format " \n", (uint32_t)ret_val, ##__VA_ARGS__);
#ifdef ENABLE_ASC_DBG_LOGS
#define cy_asc_log_dbg(format, ...) cy_log_msg(CYLF_MIDDLEWARE, CY_LOG_DEBUG "[ASC] " format " \n", ##__VA_ARGS__);
#else
#define cy_asc_log_dbg(format, ...)
#endif
#else
#define cy_asc_log_info(format, ...)
#define cy_asc_log_err(ret_val, format, ...)
#define cy_asc_log_dbg(format, ...)
#endif

#ifdef __cplusplus
}
#endif

#endif /* __CY_AUDIO_SW_CODECS_LOG_H__ */
