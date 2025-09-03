#include <iomanip>
#include <string>
#include <sstream>
#include <iostream>
#include <iomanip>
#include "ARINC661Message.h"


std::string ARINC661Message::caculateBlockSize(const std::string& commandSize)
    {
        int cmdSize;
        std::stringstream ss;
        ss << std::hex << commandSize.substr(0, 4); // 读取前4个字符
        ss >> cmdSize;

        // 计算总大小：命令大小加上12个额外字节
        long long blockSize = cmdSize + 12;

        // 使用 stringstream 将 blockSize 转换为16进制格式
        std::stringstream result;
        result << std::setw(8) << std::setfill('0') << std::hex << blockSize;

        return result.str();
    };