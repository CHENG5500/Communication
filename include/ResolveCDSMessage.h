#ifndef RESOLVECDSMESSAGE_H
#define RESOLVECDSMESSAGE_H

#include <string>
#include <cstdint>
#include <iostream>
#include "ARINC661Message.h"

class ResolveCDSMessage
{
public:
    ResolveCDSMessage(const std::string& msg);
    std::string ResolveMsg(std::string& outResMessage);

private:
    std::string originStr;
    std::string message;
    std::string resmessage; 
    int layerId;
    int contextNumber;
    uint32_t blockSize;

    std::string readString(const std::string& hexString);
    float readFloat(const std::string& hexString);
    void layerNotify(const std::string& msg);
    void errorNotify(const std::string& msg);
    void widgetNotify(const std::string& msg);
    std::string generateResponseMessage(ARINC_661_Event_Types eventId, int layerId, int widgetId) ;
};

#endif // RESOLVECDSMESSAGE_H
