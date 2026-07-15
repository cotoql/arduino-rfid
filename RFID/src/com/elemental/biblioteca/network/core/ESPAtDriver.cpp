#include "ESPAtDriver.h"

#include <string.h>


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


ESPAtDriver::ESPAtDriver(
        HardwareSerial& serial,
        RingBuffer<128>& buffer,
        MessageParser& parser,
        CommandQueue& queue
)
:
_serial(serial),
_buffer(buffer),
_parser(parser),
_queue(queue)
{

}



bool ESPAtDriver::begin(uint32_t baud)
{

    _serial.begin(baud);

    _buffer.clear();

    return true;

}



void ESPAtDriver::update()
{

    /*
        1.
        Leer datos del ESP
    */

    while(_serial.available())
    {

        char c = (char)_serial.read();

        _buffer.push(c);

    }



    /*
        2.
        Buscar líneas completas
    */

    char line[128];


    while(readLine(line,sizeof(line)))
    {

        Command command;


        if(_parser.parse(line,command))
        {

            _queue.push(command);

        }

    }


}



bool ESPAtDriver::send(const char* command)
{

    _serial.println(command);

    return true;

}



bool ESPAtDriver::available()
{

    return !_queue.empty();

}



bool ESPAtDriver::readCommand(Command& command)
{

    return _queue.pop(command);

}

bool ESPAtDriver::writeRaw(
        const char* data
)
{

    _serial.print(data);

    return true;

}

bool ESPAtDriver::readRaw(
        String& data
)
{

    bool received=false;


    while(_serial.available())
    {

        char c=_serial.read();

        data += c;

        received=true;

    }


    return received;

}



bool ESPAtDriver::readLine(char* line,size_t size)
{

    static size_t index = 0;


    char c;


    while(_buffer.pop(c))
    {


        if(c == '\n')
        {

            line[index]='\0';

            index=0;


            return true;

        }


        if(c != '\r')
        {

            if(index < size-1)
            {

                line[index++] = c;

            }

        }

    }


    return false;

} 



}
}
}
}
}