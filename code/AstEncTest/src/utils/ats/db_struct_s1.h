#ifndef _DBSTRUCTS1_H_
#define _DBSTRUCTS1_H_
#pragma once

#define TEXT_NUM_IP        20 // IP 字符串长度
#define TEXT_NUM_NAME_S    32 // 短名称
#define TEXT_NUM_NAME_M    64 // 中名称
#define TEXT_NUM_NAME_L    128 // 长名称

#define TEXT_NUM_ACCOUNT   20 // 账号
#define TEXT_NUM_PASSWORD  20 // 密码
#define TEXT_NUM_PHONE     20 // 电话
#define TEXT_NUM_IDCARD    20 // 卡号
#define TEXT_NUM_SNO       20 // 序号?
#define TEXT_NUM_LABEL     32 // 标签
#define TEXT_NUM_REMARK_S  64 // 短备注
#define TEXT_NUM_REMARK_M  128 // 中备注
#define TEXT_NUM_REMARK_L  256 // 长备注

// 一般构造时清空结构体内容
#undef ZEROSTRUCT
#define ZEROSTRUCT(struct_name) \
    struct_name() \
    { \
        memset(this,0,sizeof(*this));\
    }


#define TEXT_NUM_NAME      TEXT_NUM_NAME_S
#define TEXT_NUM_NOTE      TEXT_NUM_REMARK_M

#pragma pack(push) // 当前的对齐值先保存到栈
#pragma pack(1) // 把原来结构体内存对齐的4字节，改为1字节对齐

typedef std::string dbstr;

//课程
struct DB_COURSE
{
    ZEROSTRUCT(DB_COURSE)
    int            id;
    int            type;
    TCHAR          name[64];//课名
    TCHAR          plan[64];//计划
    TCHAR          remark[128];//备注
};

//课程故障
struct DB_COURSE_FAULT
{
    ZEROSTRUCT(DB_COURSE_FAULT)
    int            id;
    int            course_id;
    TCHAR          name[64];//课名
    TCHAR          plan[64];//计划
    TCHAR          remark[128];//备注
};

//历史课程
struct DB_COURSE_HISTORY
{
    ZEROSTRUCT(DB_COURSE_HISTORY)
    int            id;
    int            type;
    TCHAR          name[64];//课名
    TCHAR          plan[64];//计划
    TCHAR          remark[128];//备注
};

// 用户
struct DB_USER
{
    ZEROSTRUCT(DB_USER)
    int            id;
    TCHAR          user[20];
    TCHAR          pswd[20];
};

// 工作站
struct DB_WORKSTATION
{
    ZEROSTRUCT(DB_WORKSTATION)
    int            id;
    TCHAR          user[20];
    TCHAR          pswd[20];
    TCHAR          workstation[45];
    TCHAR          atstype[45];
    int            sid;
};

// 登录信息
struct DB_LOGIN
{
    ZEROSTRUCT(DB_LOGIN)
    int            id;
    TCHAR          user[TEXT_NUM_NAME_M];
    TCHAR          pswd[TEXT_NUM_NAME_M];
    int            sid;
    TCHAR          workstation[45];
    TCHAR          atstype[45];
};

//报警
struct DB_ATSWARN
{
    ZEROSTRUCT(DB_ATSWARN)
    int            id;
    TCHAR          user[TEXT_NUM_NAME_M];
    TCHAR          pswd[TEXT_NUM_NAME_M];
};

//日志
struct DB_ATSLOG
{
    DB_ATSLOG()
    {
        id = 0;
        uid = 0;
        eid = 0;
        msgId = 0;
        code = 0;
        atstime = 0;
        createtime = 0;
        updatetime = 0;
    }
    int            id;
    int            uid;//课程ID
    int            eid;//
    int            msgId;
    dbstr          msgName;
    dbstr          objName;
    dbstr          js;
    int            code;
    int            atstime;
    int            createtime;
    int            updatetime;
};

//报警日志
struct DB_ALARMLOG
{
    DB_ALARMLOG()
    {
        id = 0;
        uid = 0;
        eid = 0;
        createtime = 0;
        state = 0;
    }
    int            id;
    int            uid;//
    int            eid;//
    int            createtime;
    int            state;
};

//计划日志
struct DB_PLANLOG
{
    DB_PLANLOG()
    {
        id = 0;
    }
    int id;
    int eid;
    dbstr plan;
    int createtime;
};

typedef TCHAR ZTG[10];

// 计划运行图日志
struct DB_TTLLOG
{
    DB_TTLLOG()
    {
        ZeroMemory(this,sizeof(*this));
    }
    int id;
    int plan_log_id;
    int RealPvid;
    int RealNo;
    int RealTid;
    int RealTrip;
    int RealDcid;
    int RealWay;
    ZTG RealZtg;
    int RealArr;
    int RealDep;
    int RealSid;
    int BaselDep;
};

// 实际运行图日志
struct DB_REAL
{
    DB_REAL()
    {
        ZeroMemory(this,sizeof(*this));
    }
    int id;
    int plan_log_id;
    int Pvid;
    int No;
    int Tid;
    int Trip;
    int Dcid;
    int Way;
    ZTG TrackName;
    int Time;
    int Per;
    int Tag;
    ZTG TrainHead;
    int UpdateTime;
    ZTG DcidXioa;
};

// 首末班车
struct DB_SMBC
{
    DB_SMBC()
    {
        id = 0;
    }
    int id;
    dbstr plan;
    int sbc;
    int mbc;
    dbstr kun;
    dbstr hua;
    dbstr sta;
    dbstr huo;
    dbstr fen;
};

// 学员信息
struct DB_STU
{
    DB_STU()
    {
        id = 0;
    }
    int id;
    dbstr user;
    dbstr pswd;
    int person_id;
    int post_id;
    int class_id;
    dbstr post_number;
    dbstr class_number;
    dbstr name;
};

// ATS登录
struct DB_ATSLOGIN
{
    DB_ATSLOGIN()
    {
        id = 0;
    }
    int id;
    dbstr user;
    dbstr pswd;
    dbstr wst;
    int wid;
    dbstr code;
    int sid;
};

#pragma pack(pop) // 从栈里取出之前保存的对齐值，恢复回去
#endif
