# Audio Software Codec Library - Unified Audio Encode/Decode Middleware 

## Overview

Audio software codec middleware implements an abstraction layer to a audio software codec. This middleware abstracts multiple audio codec that helps applications to have an unified interface across the various software codec.
Audio software codec middleware enables encoding and decoding for audio compression for a given streaming media coding format, which reduces throughput, storage, and RAM resources. These codecs are used to decode audio from cloud services, stored files, or external peripherals. You can choose the encoding and decoding scheme to use from the list of supported audio codecs.

![Block diagram of the audio software codec middleware: the Application communicates bidirectionally with the Audio Software Codec Middleware, whose Common Interface layer dispatches to per-codec abstraction layers. SBC (encoder and decoder) is built in, while the OPUS (encoder and decoder), LC3 (encoder and decoder), MP3 (decoder only), and AAC (decoder only) codecs are provided by the ModusToolbox Audio SW Codecs Tech Pack](./docs/api_reference_manual/html/asc.jpg)


## Features

- **Encode and decode support** - compress PCM audio to a supported format and decompress it back to PCM, selectable per codec and per core.
- **Multi-core support** - runs on both the Cortex&reg;-M55 (CM55) and Cortex&reg;-M33 (CM33) cores.
- **Multiple concurrent instances** - supports single or multiple codec instances so more than one encode/decode operation can run at runtime.

### Codecs supported on Core CM55

| Codec   | Decode support | Encode support |
| :---    | :---           | :---           |
| SBC     | Yes            | Yes            |
| OPUS *  | Yes            | Yes            |
| LC3 *   | Yes            | Yes            |
| MP3 *   | Yes            | No             |
| AAC *   | Yes            | No             |

### Codecs supported on Core CM33

| Codec   | Decode support | Encode support |
| :---    | :---           | :---           |
| SBC     | Yes            | Yes            |
| OPUS *  | No             | No             |
| LC3 *   | Yes            | Yes            |
| MP3 *   | No             | No             |
| AAC *   | No             | No             |

**Note:** Codecs marked with `*` require an additional technology pack. Use the [ModusToolbox&trade; Setup](https://softwaretools.infineon.com/tools/com.ifx.tb.tool.modustoolboxsetup) tool to install the [ModusToolbox&trade; Audio SW Codecs Tech Pack](https://softwaretools.infineon.com/tools/com.ifx.tb.tool.modustoolboxpackaudioswcodecs).

## When to Use

Use this library when your application needs to encode raw or decode compressed audio and you want to stay independent of the specific codec implementation. Typical scenarios:

- Decoding audio streamed from cloud services, played back from stored files, or received from external peripherals.
- Encoding captured PCM audio into a compressed format (SBC, OPUS, or LC3) to reduce transmission bandwidth or storage footprint.
- Applications that must switch between, or support several, codecs without rewriting the audio pipeline for each one.
- Running independent encode and decode paths simultaneously through multiple codec instances.

## Prerequisites

### Hardware Requirements

- PSOC&trade; Edge E84 MCU, using either the Cortex&reg;-M55 (CM55) or Cortex&reg;-M33 (CM33) core. 

### Software Requirements

This library is built and validated with the following toolchains. Left-aligned versions:

| Toolchain     | Version                               |
| :---          | :---                                  |
| GCC Compiler  | GNU Arm&reg; Embedded Compiler 14.2   |
| Arm Compiler  | Arm&reg; Embedded Compiler 6.22       |
| IAR Compiler  | IAR Embedded Workbench 9.2            |
| LLVM Compiler | LLVM&reg; Embedded Compiler 22.1.0    |


### Read Documentation First

- [Audio SW Codecs Reference Manual](https://infineon.github.io/audio-sw-codecs/api_reference_manual/html/index.html) - complete API reference and configuration details.
- [Connectivity Utilities Reference Manual](https://infineon.github.io/connectivity-utilities/api_reference_manual/html/group__logging__utils.html) - `cy-log` logging module used for debug logs.

### Configure Makefile

Enable only the codecs you need through the `COMPONENTS` variable in the application Makefile. For example, to enable OPUS and SBC:

```makefile
COMPONENTS+=OPUS_CODEC SBC_CODEC
```

Each component must also enable its encode/decode `DEFINES`. 

### Add Headers

Applications must include only the top-level header:

```c
#include "cy_audio_sw_codecs.h"
```

Based on the enabled components, this header automatically includes the codec-specific configuration headers.

## Quick Start

Enable the required codecs in the Makefile (`COMPONENTS` and their `DEFINES`), include `cy_audio_sw_codecs.h`, then create a codec instance with `cy_audio_sw_codec_init()`, process audio through `cy_audio_sw_codec_encode()` or `cy_audio_sw_codec_decode()`, and release it with `cy_audio_sw_codec_deinit()`. See [Sample Code](#sample-code) for complete encode and decode examples.

## Sample Code

Below are the encode and decode code snippets.

### Encode PCM to a compressed stream

This example initializes the codec middleware for encoding (OPUS when `ENABLE_OPUS_ENCODE` is set, otherwise SBC), queries the recommended buffer sizes, and encodes PCM data in a loop before releasing the instance.

```c
#include "cy_audio_sw_codecs.h"

/* SBC-specific helper; see the Reference Manual for the full bit-pool table. */
cy_asc_sbc_encode_config_t get_sbc_config(bool wide_band, uint8_t quality,
                                          uint32_t n_channels, uint32_t sample_rate);

cy_rslt_t snippet_encoder_app_example(void)
{
    cy_audio_sw_codec_encode_config_t   enc_config = {0};
    cy_audio_sw_codec_t                 enc_handle = NULL;
    cy_rslt_t                           result;
    uint32_t                            recommended_in_size = 0;
    uint32_t                            min_out_size = 0;
    uint32_t                            in_size = 0;
    uint32_t                            out_size = 0;
    uint8_t                             *input_buff = NULL;
    uint8_t                             *output_buff = NULL;

    enc_config.bitwidth      = CY_AUDIO_CODEC_BITWIDTH_16;
    enc_config.channel       = CY_AUDIO_CODEC_CHANNEL_STEREO;
    enc_config.sampling_rate = CY_AUDIO_CODEC_SAMPLING_RATE_16000HZ;
    enc_config.bitrate       = CY_AUDIO_CODEC_BITRATE_96kbps;
    enc_config.frame_ms      = CY_AUDIO_CODEC_FRAME_MS_20;

#ifdef ENABLE_OPUS_ENCODE
    enc_config.codec_type    = CY_AUDIO_CODEC_TYPE_OPUS;
#elif ENABLE_SBC_ENCODE
    enc_config.codec_type    = CY_AUDIO_CODEC_TYPE_SBC;
    enc_config.codec_specific_config.sbc = get_sbc_config(false, 0, 2, 16000);
#endif

    do
    {
        result = cy_audio_sw_codec_init(CY_AUDIO_CODEC_OPERATION_ENCODE,
                                        (void *)&enc_config, &enc_handle);
        if(CY_RSLT_SUCCESS != result) { printf("Sw encoder init failed\n"); break; }

        result = cy_audio_sw_codec_get_encoder_recommended_inbuf_size(enc_handle, &recommended_in_size);
        if(CY_RSLT_SUCCESS != result) { printf("failed to get recommended input buf sz.\n"); break; }

        result = cy_audio_sw_codec_get_encoder_recommended_outbuf_size(enc_handle, recommended_in_size, &min_out_size);
        if(CY_RSLT_SUCCESS != result) { printf("failed to get recommended output buf sz.\n"); break; }

        input_buff  = (uint8_t*)malloc(recommended_in_size);
        output_buff = (uint8_t*)malloc(min_out_size);
        if(NULL == input_buff || NULL == output_buff)
        {
            result = CY_RSLT_ASC_OUT_OF_MEMORY; printf("out of memory.\n"); break;
        }

        while(true)
        {
            /* Read PCM data into 'input_buff' and set in_size, then encode. */
            result = cy_audio_sw_codec_encode(enc_handle, input_buff, &in_size, output_buff, &out_size);
            if(CY_RSLT_SUCCESS != result) { printf("Encode failed\n"); break; }

            /* 'output_buff'/'out_size' hold the encoded data - send to cloud/storage. */
        }
    } while(false);

    cy_audio_sw_codec_deinit(&enc_handle);   /* handle is reset to NULL on return */
    if(input_buff)  free(input_buff);
    if(output_buff) free(output_buff);
    return result;
}
```

### Decode a compressed stream to PCM

This example initializes the codec middleware for decoding an SBC stream, parses the header to obtain the stream information, sizes the output buffer, and decodes in a loop. The stream-info callback reports the decoded sampling rate, channels, and bit-width; a change in stream info requires deinit and re-init with the new configuration.

```c
#include "cy_audio_sw_codecs.h"

static cy_rslt_t decode_stream_info_cb(cy_audio_sw_codec_t handle,
                                       cy_audio_sw_codec_stream_info_t stream_info,
                                       void *callback_user_arg)
{
    printf("StreamInfo{Bitwidth:%d, Ch:%d, SampleR:%d}\n",
           stream_info.bitwidth, stream_info.channel, stream_info.sampling_rate);
    /* On a dynamic stream change, deinit and re-init with the new config. */
    return CY_RSLT_SUCCESS;
}

cy_rslt_t snippet_decoder_app_example(void)
{
    cy_audio_sw_codec_decode_config_t   dec_config = {0};
    cy_audio_sw_codec_t                 dec_handle = NULL;
    cy_audio_sw_codec_stream_info_t     stream_info = {0};
    cy_rslt_t                           result;
    uint32_t                            recommended_out_size = 0;
    uint32_t                            in_size = 0;
    uint32_t                            out_size = 0;
    uint8_t                             *input_buff = NULL;
    uint8_t                             *output_buff = NULL;

    dec_config.codec_type        = CY_AUDIO_CODEC_TYPE_SBC;
    dec_config.channel           = CY_AUDIO_CODEC_CHANNEL_STEREO;
    dec_config.bitwidth          = CY_AUDIO_CODEC_BITWIDTH_16;
    dec_config.sampling_rate     = CY_AUDIO_CODEC_SAMPLING_RATE_16000HZ;
    dec_config.stream_info       = decode_stream_info_cb;
    dec_config.callback_user_arg = NULL;

#ifdef ENABLE_SBC_DECODE
    dec_config.codec_specific_config.sbc.sbc_mode = 0;   /* A2DP; use 1 + uui_id for wide-band */
#endif

    do
    {
        result = cy_audio_sw_codec_init(CY_AUDIO_CODEC_OPERATION_DECODE,
                                        (void *)&dec_config, &dec_handle);
        if(CY_RSLT_SUCCESS != result) { printf("sw decoder init failed\n"); break; }

        input_buff = (uint8_t*)malloc(1024);
        if(NULL == input_buff) { result = CY_RSLT_ASC_OUT_OF_MEMORY; break; }

        /* Read encoded data into 'input_buff', set in_size, then parse the header. */
        result = cy_audio_sw_codec_decode_stream_info_header(dec_handle, input_buff,
                                                             &in_size, &stream_info);
        if(CY_RSLT_SUCCESS != result) { printf("Parse header failed.\n"); break; }

        result = cy_audio_sw_codec_get_decoder_recommended_outbuf_size(dec_handle,
                                            &stream_info, &recommended_out_size);
        if(CY_RSLT_SUCCESS != result) { printf("recommended size failed\n"); break; }

        output_buff = (uint8_t*)malloc(recommended_out_size);
        if(NULL == output_buff) { result = CY_RSLT_ASC_OUT_OF_MEMORY; break; }

        while(true)
        {
            /* Feed remaining/next encoded data (use bytes left after the header call). */
            result = cy_audio_sw_codec_decode(dec_handle, input_buff, &in_size, output_buff, &out_size);
            if(CY_RSLT_SUCCESS != result) { printf("Decoding failed\n"); break; }

            /* 'output_buff'/'out_size' hold decoded PCM - e.g. speaker playback. */
        }
    } while(false);

    cy_audio_sw_codec_deinit(&dec_handle);
    if(input_buff)  free(input_buff);
    if(output_buff) free(output_buff);
    return result;
}
```

**Note:** MP3 decoding ignores the supplied decode configuration - the parameters are parsed from the MP3 header and the output is always 16-bit PCM.

## Expected Outcome

When the example runs successfully, you should see:

- **Codec runs end to end:** the instance is created (`cy_audio_sw_codec_init` returns `CY_RSLT_SUCCESS`), audio is processed frame by frame, and the instance is released cleanly with `cy_audio_sw_codec_deinit`. Every API call returns `CY_RSLT_SUCCESS`.
- **Encoding:** the output is compressed PCM - the encoded data is smaller than the input PCM.
- **Decoding:** the output is PCM that matches the source stream's sampling rate, channel count, and bit-width
- **Logs (optional):** if `ENABLE_ASC_LOGS` is defined, the middleware prints progress and error messages to the console; otherwise it runs silently.

### Recommendation on Performance

For best performance on Arm&reg; Cortex&reg;-M cores:

- Build in Release mode and use hardfp (hardware floating point) operations.
- Place the audio software codec code in fast operating memory such as ITCM, DTCM, or SRAM.

### MCPS Performance Data

MCPS (million cycles per second) measured on the CM55 core at 400 MHz across the supported compilers. Values are shown as **Average / Peak**.

#### SBC codec

| Operation | Description         | GCC v14.2.1     | Arm&reg; v6.22  | LLVM v22.1.0    | IAR v9.2        |
| :---      | :---                | :---            | :---            | :---            | :---            |
| Decoder   | Mono 48 kHz, 16-bit | 12.32 / 25.27   | 7.03 / 13.59    | 7.24 / 12.15    | 7.85 / 16.71    |
| Encoder   | Mono 48 kHz, 16-bit | 9.47 / 12.77    | 9.88 / 42.24    | 9.40 / 38.78    | 9.34 / 12.58    |

#### OPUS codec

| Operation | Description                  | GCC v14.2.1     | Arm&reg; v6.22  | LLVM v22.1.0    | IAR v9.2        |
| :---      | :---                         | :---            | :---            | :---            | :---            |
| Decoder   | Mono 16 kHz, 16-bit, 32 kbps | 12.90 / 15.05 | 9.75 / 19.79    | 10.05 / 11.90   | 13.05 / 16.88   |
| Encoder   | Mono 16 kHz, 16-bit, 64 kbps | 21.91 / 22.72 | 16.91 / 17.82   | 18.43 / 19.10   | 28.32 / 29.66   |

#### LC3 codec

| Operation | Description                  | GCC v14.2.1     | Arm&reg; v6.22  | LLVM v22.1.0    | IAR v9.2        |
| :---      | :---                         | :---            | :---            | :---            | :---            |
| Decoder   | Mono 16 kHz, 16-bit, 96 kbps | 14.41 / 19.69 | 9.40 / 13.24    | 9.64 / 13.45    | 15.66 / 701.62  |
| Encoder   | Mono 16 kHz, 16-bit, 96 kbps | 36.29 / 42.40 | 20.76 / 24.22   | 20.73 / 24.13   | 41.75 / 47.74   |

#### MP3 codec

| Operation | Description                 | GCC v14.2.1     | Arm&reg; v6.22  | LLVM v22.1.0    | IAR v9.2        |
| :---      | :---                        | :---            | :---            | :---            | :---            |
| Decoder   | Layer 3, 44.1 kHz, 128 kbps | 9.95 / 11.06    | 8.13 / 8.66     | 8.15 / 8.67     | 8.36 / 8.88     |

#### AAC codec

| Operation | Description        | GCC v14.2.1     | Arm&reg; v6.22  | LLVM v22.1.0    | IAR v9.2        |
| :---      | :---               | :---            | :---            | :---            | :---            |
| Decoder   | AAC only, 128 kbps | 10.61 / 11.85   | 8.20 / 9.19     | 8.33 / 9.28     | 8.94 / 10.09    |


## Troubleshooting

- **Codec not working or init fails:** make sure the codec is enabled in the Makefile (`COMPONENTS` plus the matching `ENABLE_*` `DEFINES`) and is supported on that core (see [Features](#features)). OPUS, LC3, MP3, and AAC also need the Audio SW Codecs Tech Pack.
- **Decode fails to start:** for headerless streams (such as raw LC3), provide the sampling rate, channel, and bit-width in the decode configuration; otherwise feed more data so the header can be parsed.
- **Buffer-size errors:** use the recommended input/output buffer-size APIs to allocate buffers correctly.
- **No debug logs:** logs are off by default - add `DEFINES+=ENABLE_ASC_LOGS`.

## Related Code Examples

- [ModusToolbox&trade; audio code examples](https://github.com/Infineon?q=mtb-example+audio+NOT+Deprecated) - keyword-filtered search for audio examples on GitHub.

## Configuration Reference

Codecs are enabled per application at build time through `COMPONENTS` and their associated `DEFINES`.


### Codec DEFINES

Add the following snippet to the application Makefile to map each enabled component to its encode/decode `DEFINES`:

```makefile
ifneq (,$(findstring OPUS_CODEC,$(COMPONENTS)))
OPUS_CODEC_DEFINES = HDR_WRITE ENABLE_OPUS_ENCODE
OPUS_CODEC_DEFINES += OPT_HDR ENABLE_OPUS_DECODE
endif

ifneq (,$(findstring SBC_CODEC,$(COMPONENTS)))
SBC_CODEC_DEFINES = ENABLE_SBC_DECODE ENABLE_SBC_ENCODE
endif

ifneq (,$(findstring LC3_CODEC,$(COMPONENTS)))
LC3_CODEC_DEFINES = ENABLE_LC3_DECODE ENABLE_LC3_ENCODE
endif

ifneq (,$(findstring MP3_CODEC,$(COMPONENTS)))
MP3_CODEC_DEFINES = SUPPORT_MP3_PARSING ENABLE_MP3_DECODE
endif

ifneq (,$(findstring HEAAC_CODEC,$(COMPONENTS)))
HEAAC_CODEC_DEFINES = ENABLE_HEAAC_DECODE
endif

DEFINES+=$(SBC_CODEC_DEFINES) $(OPUS_CODEC_DEFINES) $(LC3_CODEC_DEFINES) $(MP3_CODEC_DEFINES) $(HEAAC_CODEC_DEFINES)
```


## Release Notes and Changelog

- [RELEASE.md](./RELEASE.md) 

## License

This library is provided under the Infineon software license terms. For the full license terms, see the LICENSE file.

- [LICENSE](./LICENSE.txt)

---

## Copyright
(c) 2026, Infineon Technologies AG, or an affiliate of Infineon
Technologies AG.  All rights reserved.