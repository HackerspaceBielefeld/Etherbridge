/**
* @file     ImageInfo.hpp
* @brief    Identification of a firmware image at a fixed offset behind the
*           vector table (section .image_info, see the linker script).
*
*           The firmware update (Ota.hpp) checks it before switching to an
*           uploaded image: magic, layout, hardware ID and length must fit.
*           Images built before the firmware update existed have no image info
*           and are refused.
*
*           The layout must only grow at its end (infoVersion), the offset must
*           never change: every firmware reads the image info of other versions.
*
* @author   Fki
* @date     06.12.2026
*
* @version  1.0 - Initial version.
*/
#ifndef IMAGEINFO_HPP_
#define IMAGEINFO_HPP_

#include <cstdint>

struct ImageInfo
{
    static constexpr uint32_t magicValue = 0x57464245;  // "EBFW" (little endian)
    static constexpr uint16_t currentInfoVersion = 1;
    static constexpr uint32_t offset = 0x300;           // from the start of the image, see linker script
    static constexpr uint32_t linkBase = 0x08000000;    // every image is linked for the start of the flash

    uint32_t magic;
    uint16_t infoVersion;           // layout of this structure
    uint16_t hardwareId;            // HARDWARE_ID of ProjectSettings.h
    uint8_t versionMajor;
    uint8_t versionMinor;
    uint8_t versionPatch;
    uint8_t reserved;
    const uint8_t * end;            // first address behind the image (link address)
    char build[24];                 // build date and time, terminated

    /// Bytes of the image = size of the binary file.
    uint32_t length(void) const { return reinterpret_cast<uint32_t>(end) - linkBase; }

    /// Image info of an image starting at base (not checked).
    static const ImageInfo & at(uint32_t base) { return *reinterpret_cast<const ImageInfo *>(base + offset); }
};

static_assert(sizeof(ImageInfo) == 40, "image info layout");

/// Image info of the running firmware.
extern const ImageInfo imageInfo;

#endif /* IMAGEINFO_HPP_ */
