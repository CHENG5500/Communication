#include <iomanip>
#include <cstdio>
#include <string>
#include <vector>
#include <sstream>
#include <iostream>
#include <iomanip>
#include "KeyWord.h"
#include "ARINC661Message.h"
std::string AddZeroToString(const std::string& curValue);

std::string ARINC661Message::caculateCommandSize()
    {
        std::string length = "\0";  // 初始化为 "\0"

        if (commandType == ARINC_661_Commands::A661_CMD_SET_PARAMETER)
        {
            switch (parameterID)
            {
            case ARINC_661_Parameter_Types::A661_ANIMATION_TYPE:
            case ARINC_661_Parameter_Types::A661_ANIMATION_FLAG:
            case ARINC_661_Parameter_Types::A661_BLINKING_TYPE:
            case ARINC_661_Parameter_Types::A661_COLOR_INDEX:
            case ARINC_661_Parameter_Types::A661_COLOR_REFERENCE:
            case ARINC_661_Parameter_Types::A661_CURSOR_POS_BYTE:
            case ARINC_661_Parameter_Types::A661_ENABLE:
            case ARINC_661_Parameter_Types::A661_ENTRY_VALID:
            case ARINC_661_Parameter_Types::A661_EVENT_FLAG:
            case ARINC_661_Parameter_Types::A661_FILL_INDEX:
            case ARINC_661_Parameter_Types::A661_FONT:
            case ARINC_661_Parameter_Types::A661_INNER_STATE_CHECK:
            case ARINC_661_Parameter_Types::A661_INNER_STATE_EDIT:
            case ARINC_661_Parameter_Types::A661_INNER_STATE_TOGGLE:
            case ARINC_661_Parameter_Types::A661_LEGEND_POSITION:
            case ARINC_661_Parameter_Types::A661_LOOP_FLAG:
            case ARINC_661_Parameter_Types::A661_LOOP_TYPE:
            case ARINC_661_Parameter_Types::A661_MASK_ENABLED:
            case ARINC_661_Parameter_Types::A661_REFRESH:
            case ARINC_661_Parameter_Types::A661_SHOW_FAIL:
            case ARINC_661_Parameter_Types::A661_SHUFFLE_TO_FIT_MODE:
            case ARINC_661_Parameter_Types::A661_SIZE_TO_FIT_MODE:
            case ARINC_661_Parameter_Types::A661_VISIBLE:
                length = std::string("000c") + "1";  //   1Byte ParamStructure
                break;
            case ARINC_661_Parameter_Types::A661_ACTIVE_TABBED_PANEL:
            case ARINC_661_Parameter_Types::A661_ALTERN_PICTURE_REFERENCE:
            case ARINC_661_Parameter_Types::A661_ALTERN_SYMBOL_REFERENCE:
            case ARINC_661_Parameter_Types::A661_CURSOR_POS:
            case ARINC_661_Parameter_Types::A661_FIRST_ACCESS_ENTRY:
            case ARINC_661_Parameter_Types::A661_FIRST_ACCESS_UA_ENTRY:
            case ARINC_661_Parameter_Types::A661_FIRST_VISIBLE_ENTRY:
            case ARINC_661_Parameter_Types::A661_MAJOR_TICK:
            case ARINC_661_Parameter_Types::A661_MAP_SYNCHRONIZATION_NUMBER:
            case ARINC_661_Parameter_Types::A661_MASK_REFERENCE:
            case ARINC_661_Parameter_Types::A661_MINOR_TICK:
            case ARINC_661_Parameter_Types::A661_NEXT_FOCUSED_WIDGET:
            case ARINC_661_Parameter_Types::A661_NEXT_WIDGET_IDENT:
            case ARINC_661_Parameter_Types::A661_NUMBER_OF_ENTRIES:
            case ARINC_661_Parameter_Types::A661_NUMBER_OF_UA_ENTRIES:
            case ARINC_661_Parameter_Types::A661_NUMBER_OF_VISIBLE_CHILDREN:
            case ARINC_661_Parameter_Types::A661_OPENING_ENTRY:
            case ARINC_661_Parameter_Types::A661_PICTURE_REFERENCE:
            case ARINC_661_Parameter_Types::A661_PREV_WIDGET_IDENT:
            case ARINC_661_Parameter_Types::A661_SELECTED_ENTRY:
            case ARINC_661_Parameter_Types::A661_SHIFT_FIRST_VISIBLE_ENTRY:
            case ARINC_661_Parameter_Types::A661_STYLE_SET:
            case ARINC_661_Parameter_Types::A661_SYMBOL_REFERENCE:
            case ARINC_661_Parameter_Types::A661_TARGET_WIDGET_ID:
            case ARINC_661_Parameter_Types::A661_VISIBLE_CHILD:
                length = std::string("000c") + "2";  //   2Byte ParamStructure
                break;
            case ARINC_661_Parameter_Types::A661_AC_LAT:
            case ARINC_661_Parameter_Types::A661_AC_LONG:
            case ARINC_661_Parameter_Types::A661_AC_ORIENTATION:
            case ARINC_661_Parameter_Types::A661_ALPHA_MASK:
            case ARINC_661_Parameter_Types::A661_BOUND_SIZE_X:
            case ARINC_661_Parameter_Types::A661_BOUND_SIZE_Y:
            case ARINC_661_Parameter_Types::A661_BOUND_X:
            case ARINC_661_Parameter_Types::A661_BOUND_Y:
            case ARINC_661_Parameter_Types::A661_CENTER_X:
            case ARINC_661_Parameter_Types::A661_CENTER_Y:
            case ARINC_661_Parameter_Types::A661_CRP_LAT:
            case ARINC_661_Parameter_Types::A661_CRP_LONG:
            case ARINC_661_Parameter_Types::A661_FRAME_X:
            case ARINC_661_Parameter_Types::A661_FRAME_Y:
            case ARINC_661_Parameter_Types::A661_INNER_RADIUS:
            case ARINC_661_Parameter_Types::A661_LINE_LENGTH:
            case ARINC_661_Parameter_Types::A661_NUMERIC_MASK:
            case ARINC_661_Parameter_Types::A661_OUTER_RADIUS:
            case ARINC_661_Parameter_Types::A661_POS_X:
            case ARINC_661_Parameter_Types::A661_POS_X2:
            case ARINC_661_Parameter_Types::A661_POS_X3:
            case ARINC_661_Parameter_Types::A661_POS_Y:
            case ARINC_661_Parameter_Types::A661_POS_Y2:
            case ARINC_661_Parameter_Types::A661_POS_Y3:
            case ARINC_661_Parameter_Types::A661_PRP_LAT:
            case ARINC_661_Parameter_Types::A661_PRP_LONG:
            case ARINC_661_Parameter_Types::A661_PRP_SCREEN_X:
            case ARINC_661_Parameter_Types::A661_PRP_SCREEN_Y:
            case ARINC_661_Parameter_Types::A661_PRP_X:
            case ARINC_661_Parameter_Types::A661_PRP_Y:
            case ARINC_661_Parameter_Types::A661_RADIUS:
            case ARINC_661_Parameter_Types::A661_RANGE:
            case ARINC_661_Parameter_Types::A661_RANGE_X:
            case ARINC_661_Parameter_Types::A661_RANGE_Y:
            case ARINC_661_Parameter_Types::A661_SCREEN_RANGE:
            case ARINC_661_Parameter_Types::A661_SIZE_X:
            case ARINC_661_Parameter_Types::A661_SIZE_Y:
            case ARINC_661_Parameter_Types::A661_SOURCE_DX:
            case ARINC_661_Parameter_Types::A661_SOURCE_DY:
            case ARINC_661_Parameter_Types::A661_SOURCE_X:
            case ARINC_661_Parameter_Types::A661_SOURCE_Y:
            case ARINC_661_Parameter_Types::A661_TRANSLATION_X:
            case ARINC_661_Parameter_Types::A661_TRANSLATION_Y:
                length = std::string("0010") + "31";   //  4Bytes ParamStructure,整数型参数
                break;
            case ARINC_661_Parameter_Types::A661_MAX_VALUE:
            case ARINC_661_Parameter_Types::A661_MIN_VALUE:
            case ARINC_661_Parameter_Types::A661_VALUE:
            case ARINC_661_Parameter_Types::A661_TICS_COARSE:
            case ARINC_661_Parameter_Types::A661_TICS_FINE:
            case ARINC_661_Parameter_Types::A661_START_ANGLE:
            case ARINC_661_Parameter_Types::A661_ROTATION_ANGLE:
            case ARINC_661_Parameter_Types::A661_ORIENTATION:
            case ARINC_661_Parameter_Types::A661_END_ANGLE:
                length = std::string("0010") + "32";   //  4Bytes ParamStructure，float参数
                break;
            case ARINC_661_Parameter_Types::A661_AC_LAT_LONG:
            case ARINC_661_Parameter_Types::A661_BOUND_SIZE_XY:
            case ARINC_661_Parameter_Types::A661_BOUND_XY:
            case ARINC_661_Parameter_Types::A661_CENTER_XY:
            case ARINC_661_Parameter_Types::A661_CRP_LAT_LONG:
            case ARINC_661_Parameter_Types::A661_FRAME_XY:
            case ARINC_661_Parameter_Types::A661_MAPGRID_CELLSIZE:
            case ARINC_661_Parameter_Types::A661_MAPGRID_OFFSET:
            case ARINC_661_Parameter_Types::A661_POS_XY:
            case ARINC_661_Parameter_Types::A661_POS_XY2:
            case ARINC_661_Parameter_Types::A661_POS_XY3:
            case ARINC_661_Parameter_Types::A661_PRP_LAT_LONG:
            case ARINC_661_Parameter_Types::A661_PRP_SCREEN_XY:
            case ARINC_661_Parameter_Types::A661_PRP_XY:
            case ARINC_661_Parameter_Types::A661_RANGE_XY:
            case ARINC_661_Parameter_Types::A661_SIZE_XY:
            case ARINC_661_Parameter_Types::A661_SOURCE_DXDY:
            case ARINC_661_Parameter_Types::A661_SOURCE_XY:
            case ARINC_661_Parameter_Types::A661_TRANSLATION_XY:
                length = std::string("0014") + "41";   //   双值情况,8Bytes,整型参数
                break;
            case ARINC_661_Parameter_Types::A661_MINMAX_VALUES:
                length = std::string("0014") + "42"; //   双值，8Bytes，float参数
                break;
            case ARINC_661_Parameter_Types::A661_FORMAT_STRING:
            case ARINC_661_Parameter_Types::A661_STRING:
            case ARINC_661_Parameter_Types::A661_STRING_ALTERNATE:
            {
                int stringLength1 = AddZeroToString(paramValue).length();  // 字符串命令块总大小
                int stringLength2= stringLength1 / 2 + 12;
                // 将 stringLength 转为16进制格式并确保至少 4 位长度
                std::stringstream ss;
                ss << std::setw(4) << std::setfill('0') << std::hex << stringLength2;
                length = ss.str() + "5";  // 拼接 "5"
                break;
            }
            case ARINC_661_Parameter_Types::A661_STRING_ARRAY: //StringArray Structure
            {
                std::vector<std::string> tempString;
                std::string temp;
                std::stringstream ss(paramValue);
                while (std::getline(ss, temp, ' '))
                {
                    tempString.push_back(temp);
                }
                int stringLength=0;
                // 按照给定的 C# 代码进行计算
                for (size_t i = 1; i < tempString.size(); i += 2)
                {
                    stringLength += AddZeroToString(tempString[i]).length() / 2;
                }
                stringLength = stringLength + 12 + (tempString.size() / 2) * 4;
                // 转换为十六进制
                std::stringstream hexStream;
                hexStream << std::setw(4) << std::setfill('0') << std::hex << stringLength;
                // 构建最终的长度字符串
                length = hexStream.str() + "6";
                break;
            }
            case ARINC_661_Parameter_Types::A661_ENABLE_ARRAY:  //1 ByteArray,待发送的array以字符串形式存储在paramValue中
            {
                std::vector<std::string> tempString;
                std::string temp;
                std::stringstream ss(paramValue);
                while (std::getline(ss, temp, ' '))
                {
                    tempString.push_back(temp);
                }
                int stringLength=0;
                // 计算 stringLength
                stringLength = 12 + (tempString.size() / 2) * 4;
                // 转换为十六进制并确保至少4位
                std::stringstream hexStream;
                hexStream << std::setw(4) << std::setfill('0') << std::hex << stringLength;
                // 拼接 "7" 到十六进制字符串
                length = hexStream.str() + "7";
                break;
            }
            case ARINC_661_Parameter_Types::A661_TAB_DIRECTION_WIDGET_ID_ARRAY:
            case ARINC_661_Parameter_Types::A661_PICTURE_ENTRY_ARRAY:// 2 ByteArray,待发送的array以字符串形式存储在paramValue中
            { 
                // 分割字符串
                std::vector<std::string> tempString;
                std::string temp;
                std::stringstream ss(paramValue);
                while (std::getline(ss, temp, ' '))
                {
                    tempString.push_back(temp);
                }
                int stringLength = 12 + (tempString.size() / 2) * 4;
                // 转换为十六进制
                std::stringstream hexStream;
                hexStream << std::setw(4) << std::setfill('0') << std::hex << stringLength;
                // 拼接 "8"
                length = hexStream.str() + "8";
                break;
            }
            case ARINC_661_Parameter_Types::A661_PICTURE_ARRAY:  //待更改，目前没找到4ByteArray的属性，暂用Deprecated的一个属性来标识
            { // 分割字符串
                std::vector<std::string> tempString;
                std::string temp;
                std::stringstream ss(paramValue);
                while (std::getline(ss, temp, ' '))
                {
                    tempString.push_back(temp);
                }
                int stringLength = 12 + (tempString.size() / 2) * 10;
                // 转换为十六进制
                std::stringstream hexStream;
                hexStream << std::setw(4) << std::setfill('0') << std::hex << stringLength;
                // 拼接 "9"
                length = hexStream.str() + "9";
                break;
            }
            case ARINC_661_Parameter_Types::A661_ENTRY_ARRAY: //发送EntryListArray
            {
                std::vector<std::string> tempString;
                std::string temp;
                std::stringstream ss(paramValue);
                while (std::getline(ss, temp, ' ')) 
                {
                    tempString.push_back(temp);
                }
                int stringLength = 0;
                // 遍历从索引 2 开始，每隔 3 个元素
                for (size_t i = 2; i < tempString.size(); i += 3) 
                {
                    // 计算 AddZeroToString 后的字符串长度除以 2，并加到 stringLength 中
                    stringLength += AddZeroToString(tempString[i]).length() / 2;
                }
                // 计算最终的 stringLength
                stringLength += (tempString.size() / 3) * 6 + 12;
                // 转换为十六进制并确保至少 4 位
                std::stringstream hexStream;
                hexStream << std::setw(4) << std::setfill('0') << std::hex << stringLength;
                // 拼接 "10"
                length = hexStream.str() + "10";
                break;
            }
            case ARINC_661_Parameter_Types::A661_ENTRY_POP_UP_ARRAY: //发送EntryPopUpArray
            {
                std::vector<std::string> tempString;
                std::string temp;
                std::stringstream ss(paramValue);
                while (std::getline(ss, temp, ' ')) 
                {
                    tempString.push_back(temp);
                }
                int stringLength = 0;
                // 遍历从索引3开始，每隔4个元素
                for (size_t i = 3; i < tempString.size(); i += 4) 
                {
                    // 计算 AddZeroToString 后的字符串长度除以 2，并加到 stringLength 中
                    stringLength += AddZeroToString(tempString[i]).length() / 2;
                }
                // 计算最终的 stringLength
                stringLength += (tempString.size() / 4) * 6 + 12;
                // 转换为十六进制并确保至少 4 位
                std::stringstream hexStream;
                hexStream << std::setw(4) << std::setfill('0') << std::hex << stringLength;
                // 拼接 "11"
                length = hexStream.str() + "11";
                break;
            }
            default:
                break;
            }

        }
        else if (commandType == ARINC_661_Commands::A661_CMD_UA_REQUEST)
        {
            switch (requestID)
            {
            case ARINC_661_Requests_Notifications::A661_REQ_LAYER_ACTIVE:
            case ARINC_661_Requests_Notifications::A661_REQ_LAYER_INACTIVE:
            case ARINC_661_Requests_Notifications::A661_REQ_LAYER_VISIBLE:
            case ARINC_661_Requests_Notifications::A661_REQ_FOCUS_ON_WIDGET:
                length = std::string("0008") + "1";
                break;
            case ARINC_661_Requests_Notifications::A661_REQ_CURSOR_ON_WIDGET:
                length = std::string("000c") + "2";
                break;
            default:
            // 处理未涵盖的枚举值
            break;
            }
        }

        return length;  // 返回计算后的命令块大小
    }
