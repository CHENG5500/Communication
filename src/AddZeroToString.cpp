#include <iomanip>
#include <string>
#include <sstream>
#include <iostream>
#include <iomanip>
#include "ARINC661Message.h"


std::string ARINC661Message::AddZeroToString(const std::string& curValue)
    {
        std::string result;

        // 遍历输入字符串的每个字符
        for (char ch : curValue) 
        {
            // 使用 std::stringstream 将字符转换为十六进制
            std::stringstream ss;
            ss << std::setw(2) << std::setfill('0') << std::hex << (int)ch;
            result += ss.str();  // 拼接到结果字符串
        }

        // 如果长度不是 8 的倍数，添加 "0"
        while (result.length() % 8 != 0) 
        {
            result += "0";
        }

        return result;
    };