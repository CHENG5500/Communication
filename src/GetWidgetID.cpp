#include <iomanip>
#include <string>
#include <sstream>
#include <iostream>
#include <iomanip>
#include "ARINC661Message.h"

std::string ARINC661Message::GetWidgetID()
{
    std::stringstream ss;
    ss << std::setw(4) << std::setfill('0') << std::hex << widgeID;  // 以16进制格式输出并补零
    return  ss.str();
};