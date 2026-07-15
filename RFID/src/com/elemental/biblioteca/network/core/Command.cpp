#include "Command.h"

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

Command::Command()
{
    clear();
}

void Command::clear()
{
    _type = Type::Unknown;

    _data[0] = '\0';
}

void Command::setType(Type type)
{
    _type = type;
}

void Command::setData(const char* data)
{
    if(data == nullptr)
    {
        _data[0] = '\0';
        return;
    }

    strncpy(_data,
            data,
            DATA_SIZE - 1);

    _data[DATA_SIZE - 1] = '\0';
}

Command::Type Command::type() const
{
    return _type;
}

const char* Command::data() const
{
    return _data;
}

bool Command::is(Type type) const
{
    return (_type == type);
}

}
}
}
}
}