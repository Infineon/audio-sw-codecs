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
 * @file cy_audio_sw_codecs_errors.h
 *
 * @brief This file is the header file for audio software codec library.
 * This library support encoding and decoding operation over various codecs
 *
 */

#ifndef CY_AUDIO_SW_CODECS_ERRORS_H
#define CY_AUDIO_SW_CODECS_ERRORS_H


#ifdef __cplusplus
extern "C" {
#endif

#include "cy_result.h"
#include "cy_result_mw.h"

#ifndef CY_RSLT_MODULE_ASC_BASE
#define CY_RSLT_MODULE_ASC_BASE							CY_RSLT_MODULE_MIDDLEWARE_BASE + 20
#endif /* !CY_RSLT_MODULE_ASC_BASE */

/**
 * \defgroup audio_sw_codecs_results Audio Software Codec (ASC) results/error codes
 * @ingroup group_audio_sw_codec_macros
 *
 * Audio sw codecs middleware APIs return results of type cy_rslt_t and consist of three parts:
 * - module base
 * - type
 * - error code
 *
 * \par Result Format
 *
   \verbatim
              Module base                            Type     Library-specific error code
      +--------------------------------------------+--------+------------------------------+
      |				CY_RSLT_MODULE_ASC_BASE    		| 0x2   |           Error Code         |
      +--------------------------------------------+--------+------------------------------+
                            14 bits               2 bits            16 bits

   See the macro section of this document for library-specific error codes.
   \endverbatim
 *
 * The data structure cy_rslt_t is part of cy_result.h located in <core_lib/include>
 *
 * Module base: This base is derived from CY_RSLT_MODULE_MIDDLEWARE_BASE (defined in cy_result.h) and is an offset of the CY_RSLT_MODULE_MIDDLEWARE_BASE.
 *              The details of the offset and the middleware base are defined in cy_result_mw.h, which is part of the [GitHub connectivity-utilities] (https://github.com/Infineon/connectivity-utilities) repo.
 *              For example, the buffer pool library uses CY_RSLT_MODULE_ASC_BASE as the module base.
 *
 * Type: This type is defined in cy_result.h and can be one of CY_RSLT_TYPE_FATAL, CY_RSLT_TYPE_ERROR, CY_RSLT_TYPE_WARNING, or CY_RSLT_TYPE_INFO. AWS library error codes are of type CY_RSLT_TYPE_ERROR.
 *
 * Library-specific error code: These error codes are library-specific and defined in the macro section.
 *
 * Helper macros used for creating the library-specific result are provided as part of cy_result.h.
 * \{
 */

/** SVC error code base. */
#define CY_RSLT_ASC_ERR_BASE                         CY_RSLT_CREATE(CY_RSLT_TYPE_ERROR, CY_RSLT_MODULE_ASC_BASE, 0)

/** Out of memory */
#define CY_RSLT_ASC_OUT_OF_MEMORY                       ( CY_RSLT_ASC_ERR_BASE + 1 )
/** Generic error */
#define CY_RSLT_ASC_GENERIC_ERROR                       ( CY_RSLT_ASC_ERR_BASE + 2 )
/** Bad argument */
#define CY_RSLT_ASC_BAD_ARG                             ( CY_RSLT_ASC_ERR_BASE + 3 )
/** Invalid handle */
#define CY_RSLT_ASC_INVALID_HANDLE                      ( CY_RSLT_ASC_ERR_BASE + 4 )
/** Already initialized */
#define CY_RSLT_ASC_ALREADY_INITIALIZED                 ( CY_RSLT_ASC_ERR_BASE + 5 )
/** Max instance reached */
#define CY_RSLT_ASC_INVALID_MAX_INSTANCE_REACHED        ( CY_RSLT_ASC_ERR_BASE + 6 )
/** Instance not found */
#define CY_RSLT_ASC_INSTANCE_NOT_FOUND                  ( CY_RSLT_ASC_ERR_BASE + 7 )
/** Algo init failed */
#define CY_RSLT_ASC_ALGO_INIT_FAILED                    ( CY_RSLT_ASC_ERR_BASE + 8 )
/** Not supported */
#define CY_RSLT_ASC_NOT_SUPPORTED                       ( CY_RSLT_ASC_ERR_BASE + 9 )
/** Algorithm internal error */
#define CY_RSLT_ASC_ALGO_INTERNAL_ERROR                 ( CY_RSLT_ASC_ERR_BASE + 10 )
/** Insufficient input buffer */
#define CY_RSLT_ASC_INSUFFICIENT_INPUT_BUFF             ( CY_RSLT_ASC_ERR_BASE + 11 )
/** Insufficient output buffer */
#define CY_RSLT_ASC_INSUFFICIENT_OUTPUT_BUFF            ( CY_RSLT_ASC_ERR_BASE + 12 )
/** Header not found */
#define CY_RSLT_ASC_HEADER_NOT_FOUND                    ( CY_RSLT_ASC_ERR_BASE + 13 )
/** Partial header file */
#define CY_RSLT_ASC_PARTIAL_HEADER_IDENTIFIED           ( CY_RSLT_ASC_ERR_BASE + 14 )
/** Corrupted data */
#define CY_RSLT_ASC_CORRUPTED_DATA                      ( CY_RSLT_ASC_ERR_BASE + 15 )
/** Partial frame len */
#define CY_RSLT_ASC_PARTIAL_FRAME_LEN                   ( CY_RSLT_ASC_ERR_BASE + 16 )
/** Header parsing error */
#define CY_RSLT_ASC_HEADER_PARSING_ERROR                ( CY_RSLT_ASC_ERR_BASE + 17 )
/** Need more data */
#define CY_RSLT_ASC_NEED_MORE_DATA                      ( CY_RSLT_ASC_ERR_BASE + 18 )
/** No cached data */
#define CY_RSLT_ASC_NO_IN_CACHED_DATA                   ( CY_RSLT_ASC_ERR_BASE + 19 )
/** Output frame channel change - recheck the recommended out size and call decode again */
#define CY_RSLT_ASC_FRAME_CH_CHANGE                     ( CY_RSLT_ASC_ERR_BASE + 20 )

/** \} group_audio_sw_codec_macros */
#ifdef __cplusplus
} /*extern "C" */
#endif

#endif // CY_AUDIO_SW_CODECS_ERRORS_H