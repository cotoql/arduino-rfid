#pragma once

#include <Arduino.h>

#include "RingBuffer.h"
#include "MessageParser.h"
#include "CommandQueue.h"
#include "Command.h"


namespace com
{
namespace elemental
{
namespace biblioteca
{
namespace network
{
namespace core
{


class ESPAtDriver
{

public:

    ESPAtDriver(
        HardwareSerial& serial,
        RingBuffer<128>& buffer,
        MessageParser& parser,
        CommandQueue& queue
    );


    bool begin(uint32_t baud);


    void update();


    bool send(const char* command);


    bool available();


    bool readCommand(Command& command);

bool writeRaw(
    const char* data
);


bool readRaw(
    String& data
);

private:

    bool readLine(char* line, size_t size);


private:

    HardwareSerial& _serial;

    RingBuffer<128>& _buffer;

    MessageParser& _parser;

    CommandQueue& _queue;


};


} // namespace core
} // namespace network
} // namespace biblioteca
} // namespace elemental
} // namespace com
