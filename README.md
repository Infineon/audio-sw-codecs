# Audio software codec library

Audio software codec middleware implements an abstraction layer to a audio software codec. This middleware abstracts multiple audio codec that helps applications to have an unified interface across the various software codec.

Audio software codec middleware enables encoding and decoding for audio compression for a given streaming media coding format, which reduces throughput, storage, and RAM resources. These codecs are used to decode audio from cloud services, stored files, or external peripherals. You can choose the encoding and decoding scheme to use from the list of supported audio codecs.

![Audio SW Codec](./docs/api_reference_manual/html/asc.jpg)

## Features supported

- Supported codecs on cores

    #### <u>Core CM55</u>
    Codec         | Decode support | Encode support
    ------------- | -------------- | --------------
    SBC           | Yes            | Yes
    *OPUS         | Yes            | Yes
    *LC3          | Yes            | Yes
    *MP3          | Yes            | No
    *AAC          | Yes            | No

    <!--
    OPUS, LC3, MP3, and AAC codecs require an additional technology pack.
    Please contact Infineon for licensing and integration details.
    -->

    #### <u>Core CM33</u>
    Codec         | Decode support | Encode support
    ------------- | -------------- | --------------
    SBC           | Yes            | Yes
    *OPUS         | No             | No
    *LC3          | Yes            | Yes
    *MP3          | No             | No
    *AAC          | No             | No

    <!--
    OPUS, LC3, MP3, and AAC codecs require an additional technology pack.
    Please contact Infineon for licensing and integration details.
    -->
    ***Codecs marked with an * require an additional technology pack. Please use [ModusToolbox&trade; Setup](https://softwaretools.infineon.com/tools/com.ifx.tb.tool.modustoolboxsetup) to install the [ModusToolbox&trade; Audio SW Codecs Tech Pack](https://softwaretools.infineon.com/tools/com.ifx.tb.tool.modustoolboxpackaudioswcodecs).***
- Supports single or multiple instances to allow more than one encoding/decoding to run at runtime.

## Supported platforms
PSoC&trade; Edge E84 MCU - Core CM55 and Core CM33

## Supported toolchains
| Toolchain     | Version                               |
| :---          | :----:                                |
| GCC Compiler  | GNU Arm&reg; Embedded Compiler 14.2 |
| ARM Compiler  | Arm&reg; Embedded Compiler 6.22       |
| IAR Compiler  | Arm&reg; Embedded Compiler 9.2.2      |
| LLVM Compiler | LLVM&reg; Embedded Compiler 19.1.5    |

## Quick start
* The audio software codec library is designed to support different codecs decoding and encoding operations. Therefore, any application that uses the audio software codec library must ensure that the corresponding COMPONENTS are defined in the project's Makefile. For example, add `OPUS_CODEC` and `SBC_CODEC` components to the Makefile. The following is the Makefile entry example:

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

* The audio software codec library disables all the debug log messages by default. To enable log messages, the application must perform the following: Add the `ENABLE_ASC_LOGS` macro to the *DEFINES* in the code example's Makefile. The following is the Makefile entry example:
   ```makefile
   DEFINES+=ENABLE_ASC_LOGS
   ```

 - ENABLE_ASC_LOGS Calls the `cy_log_init()` function provided by the *cy-log* module. cy-log is part of the *connectivity-utilities* library. See [connectivity-utilities library API documentation](https://Infineon.github.io/connectivity-utilities/api_reference_manual/html/group__logging__utils.html).

## Header files

Applications using the audio software codec library must include only the *cy_audio_sw_codecs.h* file.
Based on the enabled components this header file will include other codec specific config header files.

## Recommendation on performance
- For best performance on Arm Cortex-M:
  - Build in Release mode and use hardfp (hardware floating point) operations.
  - Place the audio-sw-codec code in fast operating memory such as ITCM, DTCM, or SRAM.

## Additional information

- [Audio SW codecs RELEASE.md](./RELEASE.md)

- [Audio SW codecs API documentation](https://infineon.github.io/audio-sw-codecs/api_reference_manual/html/index.html)

- [Connectivity utilities API documentation - for cy-log details](https://infineon.github.io/connectivity-utilities/api_reference_manual/html/group__logging__utils.html)

- [ModusToolbox&trade; software environment, quick start guide, documentation, and videos](https://www.infineon.com/cms/en/design-support/tools/sdk/modustoolbox-software)

- [Audio SW codecs version](./version.xml)

- [ModusToolbox&trade; code examples](https://github.com/infineon?q=mtb-example-anycloud%20NOT%20Deprecated)
