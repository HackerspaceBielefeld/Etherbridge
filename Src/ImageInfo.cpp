/**
* @file     ImageInfo.cpp
* @brief    Image info of this firmware, see ImageInfo.hpp.
*
* @author   Fki
* @date     06.12.2026
*
* @version  1.0 - Initial version.
*/

#include "ImageInfo.hpp"

#include "ProjectSettings.h"

extern "C" const uint8_t _image_end[];      // linker script

[[gnu::section(".image_info"), gnu::used]]
constinit const ImageInfo imageInfo = {
    ImageInfo::magicValue,
    ImageInfo::currentInfoVersion,
    HARDWARE_ID,
    FIRMWARE_VERSION_MAJOR,
    FIRMWARE_VERSION_MINOR,
    FIRMWARE_VERSION_PATCH,
    0,
    _image_end,
    __DATE__ " " __TIME__,
};
