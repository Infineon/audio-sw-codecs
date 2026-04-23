# Audio software codec library

The audio software codec middleware implements an abstraction layer for audio software codecs. This middleware abstracts multiple audio codecs and provides applications with a unified interface across the various software codecs.

The audio software codec middleware enables encoding and decoding for audio compression for a given streaming media coding format, which reduces throughput, storage, and RAM resources. These codecs are used to decode audio from cloud services, stored files, or external peripherals. You can choose the encoding and decoding scheme from the list of supported audio codecs.


![Audio SW Codec](./docs/api_reference_manual/html/asc.jpg)

## Features supported

- Supported codecs on cores

    #### <u>Core CM55</u>
    | Codec | Decode support | Encode support |
    | ----- | -------------- | -------------- |
    | SBC   | Yes            | Yes            |
    | *OPUS | Yes            | Yes            |
    | *LC3  | Yes            | Yes            |
    | *MP3  | Yes            | No             |
    | *AAC  | Yes            | No             |

    <!--
    OPUS, LC3, MP3, and AAC codecs require an additional technology pack.
    Please contact Infineon for licensing and integration details.
    -->

    #### <u>Core CM33</u>
    | Codec | Decode support | Encode support |
    | ----- | -------------- | -------------- |
    | SBC   | Yes            | Yes            |
    | *OPUS | No             | No             |
    | *LC3  | Yes            | Yes            |
    | *MP3  | No             | No             |
    | *AAC  | No             | No             |

    <!--
    OPUS, LC3, MP3, and AAC codecs require an additional technology pack.
    Please contact Infineon for licensing and integration details.
    -->
    ***Codecs marked with an * require an additional technology pack. Please use [ModusToolbox&trade; Setup](https://softwaretools.infineon.com/tools/com.ifx.tb.tool.modustoolboxsetup) to install the [ModusToolbox&trade; Audio SW Codecs Tech Pack](https://softwaretools.infineon.com/tools/com.ifx.tb.tool.modustoolboxpackaudioswcodecs).***
- Supports single or multiple instances to allow more than one encoding/decoding to run at runtime.

## Supported platforms
PSOC&trade; Edge E84 MCU - Core CM55 and Core CM33

## Supported toolchains
| Toolchain         | Version                             |
| :---              | :----:                              |
| GCC Compiler      | GNU Arm&reg; Embedded Compiler 14.2 |
| Arm&reg; Compiler | Arm&reg; Embedded Compiler 6.22     |
| IAR Compiler      | IAR Embedded Compiler 9.2.2         |
| LLVM Compiler     | LLVM Embedded Compiler 19.1.5       |

## Quick start
* The audio software codec library is designed to support different codec decoding and encoding operations. Therefore, any application that uses the audio software codec library must ensure that the corresponding COMPONENTS are defined in the project's Makefile. For example, add `OPUS_CODEC` and `SBC_CODEC` components to the Makefile. The following is an example Makefile entry:

  ```makefile
  COMPONENTS+=OPUS_CODEC SBC_CODEC
  ```

* Add the following snippet macros to the `DEFINES` in the code project Makefile based on required codec operations:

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

* The audio software codec library disables all the debug log messages by default. To enable log messages, the application must perform the following: Add the `ENABLE_ASC_LOGS` macro to the *DEFINES* in the code example's Makefile. The following is an example Makefile entry:
   ```makefile
   DEFINES+=ENABLE_ASC_LOGS
   ```

 - ENABLE_ASC_LOGS Calls the `cy_log_init()` function provided by the *cy-log* module. cy-log is part of the *connectivity-utilities* library. See [connectivity-utilities library API documentation](https://Infineon.github.io/connectivity-utilities/api_reference_manual/html/group__logging__utils.html).

## Header files

Applications using the audio software codec library must include only the *cy_audio_sw_codecs.h* file.
Based on the enabled components this header file will include other codec specific config header files.

## Recommendation on performance
- For best performance on Arm&reg; Cortex-M:
  - Build in Release mode and use hardfp (hardware floating point) operations.
  - Place the audio-sw-codec code in fast operating memory such as ITCM, DTCM, or SRAM.

## MCPS Performance Data

Performance measurements for CM55 core at 400MHz clock speed across different compilers:

*Note: MCPS values shown as Average / Peak*
### SBC Codec
| Operation | Description        | GCC v14.2.1   | Arm&reg; v6.22 | LLVM v19.1.5  | IAR v9.2     |
| --------- | -----------------  | ----------    | -------------- | ------------- | --------     |
| Decoder   | Mono 48kHz, 16-bit | 12.32 / 25.27 | 7.03 / 13.59   | 7.24 / 12.15  | 7.85 / 16.71 |
| Encoder   | Mono 48kHz, 16-bit | 9.47 / 12.77  | 9.88 / 42.24   | 9.40 / 38.78  | 9.34 / 12.58 |

### OPUS Codec
| Operation | Description                | GCC v14.2.1   | Arm&reg; v6.22 | LLVM v19.1.5  | IAR v9.2      |
| --------- | -------------------------- | ------------- | -------------- | ------------- | ------------- |
| Decoder   | Mono 16kHz, 16-bit, 32kbps | 12.90 / 15.05 | 9.75 / 19.79   | 10.05 / 11.90 | 13.05 / 16.88 |
| Encoder   | Mono 16kHz, 16-bit, 64kbps | 21.91 / 22.72 | 16.91 / 17.82  | 18.43 / 19.10 | 28.32 / 29.66 |

### LC3 Codec
| Operation | Description                | GCC v14.2.1   | Arm&reg; v6.22 | LLVM v19.1.5  | IAR v9.2       |
| --------- | -------------------------- | ------------- | -------------- | ------------- | --------       |
| Decoder   | Mono 16kHz, 16-bit, 96kbps | 14.41 / 19.69 | 9.40 / 13.24   | 9.64 / 13.45  | 15.66 / 701.62 |
| Encoder   | Mono 16kHz, 16-bit, 96kbps | 36.29 / 42.40 | 20.76 / 24.22  | 20.73 / 24.13 | 41.75 / 47.74  |

### MP3 Codec
| Operation | Description                | GCC v14.2.1  | Arm&reg; v6.22 | LLVM v19.1.5  | IAR v9.2    |
| --------- | -------------------------- | ------------ | -------------- | ------------- | ----------- |
| Decoder   | Layer 3, 44.1kHz, 128kbps  | 9.95 / 11.06 | 8.13 / 8.66    | 8.15 / 8.67   | 8.36 / 8.88 |

### AAC Codec
| Operation | Description       | GCC v14.2.1   | Arm&reg; v6.22 | LLVM v19.1.5  | IAR v9.2     |
| --------- | ----------------- | ------------- | -------------- | ------------- | -----------  |
| Decoder   | AAC only, 128kbps | 10.61 / 11.85 | 8.20 / 9.19    | 8.33 / 9.28   | 8.94 / 10.09 |



## Additional information

- [Audio SW codecs RELEASE.md](./RELEASE.md)

- [Audio SW codecs API documentation](https://infineon.github.io/audio-sw-codecs/api_reference_manual/html/index.html)

- [Connectivity utilities API documentation - for cy-log details](https://infineon.github.io/connectivity-utilities/api_reference_manual/html/group__logging__utils.html)

- [ModusToolbox&trade; software environment, quick start guide, documentation, and videos](https://www.infineon.com/cms/en/design-support/tools/sdk/modustoolbox-software)

- [Audio SW codecs version](./version.xml)

- [ModusToolbox&trade; code examples](https://github.com/infineon?q=mtb-example-anycloud%20NOT%20Deprecated)
