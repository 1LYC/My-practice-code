#pragma once

namespace Json{class Value;}
typedef Json::Value JS;


struct StateCom
{
    StateCom():bShow(false) {
    }
    bool bShow;
    DWORD color;
    DWORD color2;
    bool flick;
    CString value;
};


struct ShapeAttribute
{
    enum
    {
        SA_Empty,
        SA_Text,
        SA_Color,
        SA_Value,
        SA_Font,
        SA_FontStyle,
        SA_Appearance,
        SA_Bool,
        SA_Combine,
        SA_Container,
        SA_Point,
        SA_Click,
        SA_ComboBox,
    };

    ShapeAttribute():type(SA_Empty)
    {

    }

    ShapeAttribute(int _type,CString _name,COleVariant _val,CString _des,bool _enable=true,COleVariant _min=COleVariant(),COleVariant _max=COleVariant(),LPCTSTR _mark=_T(""))
        : type(_type)
        , name(_name)
        , varValue(_val)
        , description(_des)
        , enable(_enable)
        , varMin(_min)
        , varMax(_max)
        , mark(_mark)
    {

    }

    operator bool() {
        return (varValue.vt != SA_Empty);
    }
    bool IsEmpty()
    {
        return (varValue.vt == SA_Empty);
    }
    int type;
    CString name;
    COleVariant varValue;
    CString description;
    bool enable;
    COleVariant varMin;
    COleVariant varMax;
    CString mark;
    std::vector<ShapeAttribute> vCombine;
};

class IAttribute
{
public:
    virtual void SetAttribute(LPCTSTR pstrName,COleVariant varValue) = 0;
    virtual int GetAttributeList(std::vector<ShapeAttribute>&vList) = 0;
    virtual ShapeAttribute GetAttribute(LPCTSTR pstrName) = 0;
};

typedef std::function<void(LPCTSTR)> FnAttributeCB;

//设备的基类
class ATSDRAW_CLASS IATSDrawObj: public IAttribute
{
    friend class CATSDrawEngineBase;
public:
    IATSDrawObj();
    IATSDrawObj(const IATSDrawObj &src);
    virtual ~IATSDrawObj();
public:
    virtual void            SetAttribute(LPCTSTR pstrName,COleVariant varValue);
    virtual int             GetAttributeList(std::vector<ShapeAttribute>&vList);
    virtual ShapeAttribute  GetAttribute(LPCTSTR pstrName);
    virtual void            CreateObj();
    virtual void            AdjustObj();
    virtual void            Serialize(CArchive& ar);//文件读写
    virtual IATSDrawObj*    Clone() = 0;
    virtual IATSDrawObj*    IsPtInObj(const CPoint &pt);
    virtual IATSDrawObj*    IsPtInRegon(const CPoint &pt);
    virtual BOOL            OnDraw(CDC *pDC,const CRect& rc);
    virtual void            MoveTo(float x,float y);
    virtual void            Offset(float x,float y);
    virtual void            SetTransparent(BOOL bl);
    virtual void            SetVisible(BOOL bl);
    virtual void            SetName(LPCTSTR lpName);
    virtual LPCTSTR         GetName();
    virtual void            ModifyStyle(DWORD add,DWORD del);
    virtual void            Reset(){}
    virtual void            InitColor(){}
    virtual void            SetAttributeValue(LPCTSTR name,int index){}
    virtual void            GetAdsorbPort(VCT_POINT &vct){}
    virtual void            SetSelect(bool bSet);
    virtual void            SetActive(bool);
    virtual bool            IsActive();
    virtual void            SetStatic(bool bSet);
    virtual bool            IsStatic();
    virtual void            SetStateObj(IATSStateObj * );
    virtual void            SetGray(bool );
    virtual bool            IsGray();
protected:
    virtual void            OnDrawBk(CDC *pDC,const CRect& rc);
    virtual void            OnDrawStyle(CDC *pDC,const CRect& rc);
    virtual void            UpdateData();
protected:
    void                    OnAddObj(IATSDrawObj*);
    void                    OnAttributeCB(LPCTSTR);
    void                    OnCreateWrap();
    void                    OnDeleteWrap();
public:
    bool                    GetAdsorbPort(const CPoint &pt,CPoint &ptOut);
    void                    SetHover(bool bSet);
    int                     GetObjCount();
    IATSDrawObj *           GetObj(int index);
    void*                   GetObjVec();
    void                    SetCallback(FnAttributeCB cb);
    void                    SetDisappear(bool);
public:
    //有关Get
    int                     GetId()           { return m_nId; }
    int                     GetStationId()   { return m_nStationId; }
    int                     GetInterlockId()  { return m_nInterlockId; }
    RectF                   GetRect();
    PointF                  GetPoint();
    WORD                    GetType()         { return m_nType; }
    DWORD                   GetStyle()        { return m_dwStyle; }
    int                     GetSel()          { return m_iSel; }

    //有关Set
    void                    SetId(DWORD id)        { m_nId = id; }
    void                    SetInterlockId(DWORD id){ m_nInterlockId=id;}
    void                    SetStationId(DWORD id) { m_nStationId=id; }
    void                    SetTag( DWORD dwData){m_dwTag = dwData;}
    DWORD                   GetTag(){ return m_dwTag;}
    void                    SetProp( LPCTSTR prop){m_sProp = prop;}
    LPCTSTR                 GetProp(){return m_sProp;}
public:
    //有关风格判断
    BOOL                    IsDisable()      { return m_dwStyle&SW_DISABLED; }
    BOOL                    IsTransparent()  { return m_dwStyle&SW_TRANSPARENT; }
    BOOL                    IsVisible()      { return m_dwStyle&SW_VISIBLE; }
    BOOL                    IsSelected()     { return m_dwStyle&SW_SELECT; }
    BOOL                    IsHover()        { return m_dwStyle&SW_HOVER; }
    BOOL                    IsStyle(DWORD style){ return m_dwStyle&style; }
    BOOL                    IsDisappear();

public:
    static DWORD m_dwNewId;
    static DWORD m_dwCount;
    static BYTE  m_nMode;
    static DWORD s_dwDSS;
    static BYTE  s_nACT;
    static DWORD s_dwFZ;
    static void  SetDrawMode(BYTE mode);
    static BOOL  IsModeDraw();
    static void  SetDSS(DWORD dss);
    static DWORD GetDSS();
    static void  ModifyDSS(DWORD add,DWORD del);
    static BYTE  GetACT();
    static void  SetACT(BYTE act);
    static DWORD GetFZ();
    static void  SetFZ(DWORD fz);

//----------------------------------------------------------------
protected:
    int  m_nId,m_nStationId,m_nInterlockId; //Id: 自身、扩展Id, 如车站Id、联锁站Id
    int  m_nType;
    DWORD m_dwStyle;
    PointF m_point;                          //创建元件时, 基于屏幕上的起始点, 这个点随着元件的变化重新推算,
    RectF  m_rect;                            //区域
    CString m_cName;                         //名称
    CString m_sProp;                         //附加

    //不需要保存
    int  m_iSel;
    DWORD m_dwTag;                           //
    bool m_bActive;
    std::vector<IATSDrawObj*> m_vObj;
    FnAttributeCB m_cb;
    IATSWrapObj * m_pWrap;
public:
    CString                 GetDeviceTagName();
    CString                 GetDeviceTagNameSwitch();
    void                    OnDelObj();// 尾删
    int                     OnSizeObj();// 个数

    void                    OnDeleteObj(IATSDrawObj*ptr);
};


template<class T>
void OnSetMember(T *& ptr,IATSDrawObj *pObj,int index )
{
    ptr = (T*)pObj->GetObj(index);
}

ATSDRAW_CLASS CString DirPicPath(LPCTSTR filename);
#define PIC_FILE_PATH DirPicPath

ATSDRAW_CLASS CString DirPicPathXioa(LPCTSTR filename);
#define PIC_FILE_PATH_XIOA DirPicPathXioa
