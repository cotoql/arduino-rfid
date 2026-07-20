#pragma once

#include <Arduino.h>
#include <sha/sha256.h>

//#include "../../principal/config.h"
#include "core/ESPAtDriver.h"
#include "core/Command.h"
#include "../../principal/wifiConfig.h"
#include "../mediator/Colleague.h"

namespace com
{
namespace elemental
{
namespace biblioteca
{
namespace network
{


using core::ESPAtDriver;
using core::Command;



class WiFiManager : public com::elemental::biblioteca::mediator::Colleague {

public:

    explicit WiFiManager(
        ESPAtDriver& driver
    );


    bool begin();


    bool reconnect();


    bool isConnected();


    String getIP();

bool sendRaw(
    const String& data
);


bool readRaw(
    String& data
);

    String sendAT(
        const String& cmd,
        unsigned int timeoutMs = 2000,
        const String& waitForStr = ""
    );



    bool waitFor(
        const String& target,
        unsigned int timeoutMs
    );



    void flushESP();



    String toHex(
        uint8_t* buf,
        uint8_t len
    );



    String hmacSha256(
        const String& key,
        const String& data
    );



    String buildHmacData(
        unsigned long ts,
        const String& path,
        const String& body
    );



    bool httpPost(
        const String& host,
        int port,
        const String& path,
        const String& body,
        const String& apiKey
    );



    void syncTime(
        const String& host,
        int port
    );



    unsigned long unixNow();



private:

    com::elemental::biblioteca::mediator::Mediator* _mediator = nullptr;

    ESPAtDriver& _esp;


    unsigned long _unixOffset = 0;



private:


    String extractCommand(
        const Command& command
    );

};


}
}
}
}