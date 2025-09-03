#include "ARINC661Message.h"
std::string ARINC661Message::UnusedPadToString()
    {
        // 每次补充4个0，总共16位
        return "0000";
    };