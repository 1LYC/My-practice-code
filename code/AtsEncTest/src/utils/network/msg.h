#ifndef _MSG_H_
#define _MSG_H_
#pragma once

#pragma pack(push)
#pragma pack(1)

// 消息头
struct MsgHead
{
    // _$_type_这里的$和_只是特殊写法
    int _$_type;// 类型
    int _$_size;// 数据包长度
    int _$_code;// 错误码
    int _$_parm;// 附加参数
};

// 消息头指针
typedef std::shared_ptr<MsgHead> SP_MSGHEAD;

/*
    统一结构模版，自动填_$_type_、_$_size_，拿id时用MsgLogin::ID,
    MSG_BEGIN(MsgLogin)
        char username[32];
        char password[32];
    MSG_END()
*/

// 下面这个还是偷偷塞入base_name _$_head;成员变量(这个是自动插入的)
#define MSG_FROM_BASE_ID(struct_name,base_name,id) \
    struct struct_name : public base_name \
    { \
        enum { ID = id };\
        struct_name() \
        { \
            memset(this,0,sizeof(*this));\
            _$_type_=id; \
            _$_size_=sizeof(*this); \
        }

#define MSG_BEGIN_BASE_ID(struct_name,id) MSG_FROM_BASE_ID(struct_name,MsgHead,ID_##struct_name)

#define MSG_BEGIN(struct_name) MSG_BEGIN_BASE_ID(struct_name,ID_##struct_name)

#define MSG_FROM(struct_name,base_name) MSG_FROM_BASE_ID(struct_name,base_name,ID_##struct_name)

#define MSG_END() };

// 连接/断连: 自己的类名，继承谁，id
MSG_FROM_BASE_ID(MSG_Online,MsgHead,1)
    bool online;
MSG_END()

// 应答反馈
MSG_FROM_BASE_ID(MSG_Feedback,MsgHead,30000)
    int rq_id;
    union
    {
        struct
        {
            int                id;            //ID值
            int                count;         //附加数组个数
            int                successesed;   //0-失败，1-成功
            int                code;          //代码0-正常
            char               description[128];//描述信息
        };
    };
MSG_END()

// 动态应答反馈模板类
template<class T,int type = 0>
struct DynamicFeekBack
{
    DynamicFeekBack(int n)
    {
        // 预先分配内存: 消息头 + n 个 T 结构体的总空间
        buf = new BYTE[sizeof(MSG_Feedback)+sizeof(T)*n];
        // 在 buf 内存地址上构造 MSG_Feedback 对象
        msg = new (&buf[0]) MSG_Feedback;
        msg->rq_type = type;// 设置消息类型
    }

    DynamicFeekBack()
    {
        buf = new BYTE[sizeof(MSG_Feedback)];
        msg = new (&buf[0]) MSG_Feedback;
        msg->rq_type = type;
    }

    ~DynamicFeekBack()
    {
        delete[]buf;
    }

    // 拿到反馈消息指针
    MSG_Feedback * Msg()
    {
        return msg;
    }

    // 拿到包头 MsgHead 指针
    MsgHead * Head()
    {
        return &msg->_$_head;
    }

    void Add(T * ptr)
    {
        Add(ptr,sizeof(T));
    }
    void Add(void * data,int size)
    {
        memcpy(&buf[msg->_$_head._$_size_],data,size);
        msg->_$_head._$_size_ += size;
        msg->count++;
    }

    void Appand(void * data,int size)
    {//当预分配内存不够时，新开一块更大内存，把旧数据拷贝过去，释放旧 buf，然后调用 Add 追加数据。
        BYTE * new_buf = new BYTE[msg->_$_head._$_size_+size];
        memcpy(new_buf,buf,msg->_$_head._$_size_);
        delete[]buf;
        buf = new_buf;
        msg = (MSG_Feedback*)buf;
        Add(data,size);
    }

    void SetID(int id)
    {
        msg->id = id;
    }

    void SetFromID(int id)
    {
        msg->from_id = id;
    }

    void SetAgentID(int id)
    {
        msg->agent_id = id;
    }

    void SetSuccessesed(bool rs)
    {
        msg->successesed = rs;
    }

    void SetDescription(const char * text)
    {
        strcpy_s(msg->description,text);
    }

    void SetResult(bool rs,const char * text)
    {
        msg->successesed = rs;
        strcpy_s(msg->description,text);
    }
    void SetCode(int code)
    {
        msg->code = code;
    }

    BYTE * buf;
    MSG_Feedback * msg;
};

// 模板函数，批量追加: 把 vector 里面所有 T 类型指针，依次 Add 到这个动态反馈包里面
template<class T,int n>// 和这个int n好像没什么用
void AppandFeekBack(typename DynamicFeekBack<T,n> &s,std::vector<T*>&vct)
{
    for (size_t i = 0 ; i < vct.size();i++)
    {
        s.Add(vct[i]);
    }
}
/*
案例使用:
    // 构造动态反馈包，附加数据类型是你之前的子结构体
    DynamicFeekBack<SubItem> fb;
    fb.SetID(1001);
    fb.SetSuccessed(true);
    fb.SetDescription("查询成功");

    SubItem item1,item2;
    fb.Add(&item1);
    fb.Add(&item2);

    // 或者批量vector
    vector<SubItem*> vec;
    vec.push_back(&item1);
    vec.push_back(&item2);
    AppandFeekBack(fb, vec);

        // 发送的时候，取Head()和size
        MsgHead* pHead = fb.Head();
        send(pHead, pHead->_$_size_);
*/

#pragma pack(pop)

#endif // _MSG_H_
