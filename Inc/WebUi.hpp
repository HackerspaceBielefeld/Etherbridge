/**
* @file     WebUi.hpp
* @brief    Configuration web page: serves the embedded page (Web/index.html,
*           see Tools/Web/embed.py) and a small JSON API.
*
*           GET  /             page (gzip)
*           GET  /api/config   stored configuration and current IP settings (JSON)
*           GET  /api/status   uptime, current IP settings, Modbus counters (JSON)
*           POST /api/counters/reset   clears the Modbus counters
*           POST /api/config   new configuration (application/x-www-form-urlencoded);
*                              checked, written to the EEPROM, then the device restarts
*           GET  /api/firmware          running firmware, firmware in the other bank, update state
*           POST /api/firmware?crc=x    firmware update: body = binary file
*                                       (application/octet-stream), crc = CRC-32 of the
*                                       file (8 hex digits); then the device restarts
*           POST /api/firmware/confirm  accepts the firmware on trial
*           POST /api/firmware/revert   switches to the firmware in the other bank
*           GET  /api/can/filters       CAN acceptance filters (text, see canFiltersText())
*           POST /api/can/filters       new filters in the same format, applied at once
*
* @author   Fki
* @date     06.12.2026
*
* @version  1.2 - CAN gateway settings, filters and counters.
*           1.1 - Firmware update (Ota.hpp).
*           1.0 - Initial version.
*/
#ifndef WEBUI_HPP_
#define WEBUI_HPP_

/// Starts the HTTP server on data.config.webPort. Call after startEthernet().
void startWeb();

/// Main loop: HTTP requests, restart after a saved configuration.
void maintainWeb();

#endif /* WEBUI_HPP_ */
