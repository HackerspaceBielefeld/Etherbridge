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
*
* @author   Fki
* @date     06.12.2026
*
* @version  1.0 - Initial version.
*/
#ifndef WEBUI_HPP_
#define WEBUI_HPP_

/// Starts the HTTP server on data.config.webPort. Call after startEthernet().
void startWeb();

/// Main loop: HTTP requests, restart after a saved configuration.
void maintainWeb();

#endif /* WEBUI_HPP_ */
