#pragma once

//类型
class CATSDrawEngineBase : public IATSDrawFactory
{
public:
    virtual int FstID();
    virtual int LstID();
    virtual LPCTSTR StrID( int id );
    virtual bool GetRigisterType();
    virtual IATSDrawObj* Create(int id);
};

class CATSDrawEngineSzS1 : public CATSDrawEngineBase
{
public:
    CATSDrawEngineSzS1();
    virtual int FstID();
    virtual int LstID();
    virtual LPCTSTR StrID( int id );
    virtual bool GetRigisterType();
    virtual IATSDrawObj* Create(int id);
};

// lyc:新增能安
class CATSDrawEngineXioa : public CATSDrawEngineBase
{
public:
    CATSDrawEngineXioa();
    virtual int FstID();
    virtual int LstID();
    virtual LPCTSTR StrID( int id );
    virtual bool GetRigisterType();
    virtual IATSDrawObj* Create(int id);
};
