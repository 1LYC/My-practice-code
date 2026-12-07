#ifndef _MSG_ATS_H_
#define _MSG_ATS_H_
#pragma once

#include "msg.h"

// 定义网络消息类型
enum ENUM_MSG_ID
{
    ID_MSG_Online = 1,                // 网络连接
    ID_MSG_ATS_Base = 100,            // 请求
    ID_MSG_ATS_JSON,                  // ATS的JSON消息
    ID_MSG_ISCS_JSON,                 //综合监控消息
    ID_MSG_TCH_JSON,                  // 教员消息
    ID_MSG_IBP_JSON,                  //IBP消息
    ID_MSG_ATS_Update_Base = 300,     // 状态更新-基类
    ID_MSG_ATS_Update_State,           // 状态更新
    ID_MSG_ATS_SchReal,                // ATS实际运行图
    ID_MSG_ATS_SchInit,                // ATS运行图初始化
    ID_MSG_ATS_Reset,                  // ATS重置命令
    ID_MSG_PLA_JSON=1101,              // 联动教员消息
};

// 下面这些都是类里面的id是ID_类名
//ATS消息
MSG_BEGIN(MSG_ATS_JSON)
MSG_END()

//综合监控消息
MSG_BEGIN(MSG_ISCS_JSON)
MSG_END()

//教员消息
MSG_BEGIN(MSG_TCH_JSON)
MSG_END()

//IBP消息
MSG_BEGIN(MSG_IBP_JSON)
MSG_END()

//联动教员消息
MSG_BEGIN(MSG_PLA_JSON)
MSG_END()

//状态更新
MSG_BEGIN(MSG_ATS_Update_State)
MSG_END()

//重置
MSG_BEGIN(MSG_ATS_Reset)
MSG_END()

// 教员测试消息，ID定义为10000
MSG_FROM_BASE_ID(MSG_TCH_JSON_TEST,MsgHead,10000)
MSG_END()

// 只有包含了ATSDLL.h就会定义DEFINE_DB_TTL
#ifdef DEFINE_DB_TTL
    // 实际运行图类
    MSG_BEGIN(MSG_ATS_SchReal)
        enum{ARRIVE,DEPART};
        BYTE          ttl[80];
    MSG_END()

    // 运行图初始化类
    MSG_BEGIN(MSG_ATS_SchInit)
        TCHAR plan[32];
        time_t runtime;
        int count;
    MSG_END()
#endif

#endif
