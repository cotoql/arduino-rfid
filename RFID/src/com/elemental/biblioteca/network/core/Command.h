#pragma once

#include <Arduino.h>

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

class Command
{
public:

    enum class Type
    {
        Unknown,

        Ok,
        Error,
        Fail,

        Ready,
        Busy,

        Prompt,

        WifiConnected,
        WifiDisconnected,
        WifiGotIp,

        Connect,
        Closed,

        SendOk,
        SendFail,

        IpAddress,

        HttpResponse,

        Data
    };

    static const size_t DATA_SIZE = 128;

    Command();

    void clear();

    void setType(Type type);

    void setData(const char* data);

    Type type() const;

    const char* data() const;

    bool is(Type type) const;

private:

    Type _type;

    char _data[DATA_SIZE];
};

}
}
}
}
}