/**
* @file     main.cpp
* @brief    Etherbridge: Modbus TCP/UDP <-> Modbus RTU gateway. Start-up
*           (board, configuration, RS485, network, web page) and main loop.
*
* @author   Fki
*/

#include "Board.hpp"
#include "MsTick.hpp"

#include "ProjectSettings.h"
#include "ModbusTCP.h"
#include "main.h"
#include "ModbusRTU.h"
#include "ConfigStore.hpp"
#include "Rng.hpp"
#include "WebUi.hpp"
#include "StatusLed.hpp"
#include "Flash.hpp"
#include "Ota.hpp"
#include "Watchdog.hpp"
#include "CanGateway.hpp"

data_t data;

// bool arrays for storing Modbus RTU status of individual slaves
uint8_t slaveStatus[SLAVE_ERROR_0B_QUEUE + 1][(MAX_SLAVES + 1 + 7) / 8];  // SLAVE_ERROR_0B_QUEUE is the last status of slaves

constinit RequestFifo<MAX_QUEUE_REQUESTS> rtuQueue;   // requests for the RS485 bus (.bss)

constinit BoardStatusLed statusLed;

/**
 * Loads the configuration from the EEPROM. Without a valid block (first
 * start, layout change) the defaults and a random, locally administered MAC
 * are used and stored at once, so the MAC stays the same from then on.
 */
static void loadConfig(void)
{
    if(ConfigStore::load(data.config, data.mac))
    {
        return;
    }
    data.config = DEFAULT_CONFIG;

    uint32_t r[2] = {};
    if(!Rng::generate(r, 2))
    {
        r[0] = SYS_uid[0] ^ SYS_uid[2];     // RNG failed: derive from the unique ID
        r[1] = SYS_uid[1];
    }
    data.mac[0] = static_cast<uint8_t>((r[0] & 0xFC) | 0x02);   // unicast, locally administered
    data.mac[1] = static_cast<uint8_t>(r[0] >> 8);
    data.mac[2] = static_cast<uint8_t>(r[0] >> 16);
    data.mac[3] = static_cast<uint8_t>(r[1]);
    data.mac[4] = static_cast<uint8_t>(r[1] >> 8);
    data.mac[5] = static_cast<uint8_t>(r[1] >> 16);

    ConfigStore::save(data.config, data.mac);
}

void setup(void)
{
    BRD_init();                                 // starts the watchdog
    Ota::boot();                                // as early as possible: a new firmware on trial may roll back here
    statusLed.poll(false, MsTick::millis());     // on until an IP address is assigned

    loadConfig();
    startSerial();

    // Not blocking: DHCP runs in maintainEthernet(), the static IP is used
    // after DHCP_TIMEOUT without lease. Only a missing W5500 holds here
    // (a firmware on trial still rolls back after OTA_TRIAL_TIMEOUT).
    while(!startEthernet())
    {
        Watchdog::feed();
        Ota::poll();
    }
    CanGateway::start();
    startWeb();
}

int main(void)
{
    setup();

    //Main loop
	for(;;)
	{
	    Watchdog::feed();
	    Ota::poll();
	    maintainEthernet();
	    maintainWeb();
	    sendSerial();
	    recvUdp();
	    recvSerial();
	    CanGateway::poll();

	    statusLed.poll(!net.ipConfig().ip.isZero(), MsTick::millis());
	}
}

extern "C" void NMI_Handler(void)
{
    // A double ECC error while the firmware update probes the other flash
    // bank is expected (word cut by a power loss), see Flash::beginProbe().
    if(Flash::handleEccNmi())
    {
        return;
    }
    for(;;);                                    // the watchdog resets
}

extern "C" void HardFault_Handler(void)
{
    for(;;);
}

extern "C" void BusFault_Handler(void)
{
    for(;;);
}


