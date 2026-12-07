#pragma once
#include "ATSDrawObj.h"

//----------------------------------------------------------
//图片
class AFX_CLASS_EXPORT CATSDrawBaseImage:public IATSDrawObj
{
public:
    CATSDrawBaseImage();
    CATSDrawBaseImage(const CATSDrawBaseImage& src);
    virtual~CATSDrawBaseImage();
public:
    virtual void            SetAttribute(LPCTSTR pstrName,COleVariant varValue);
    virtual int             GetAttributeList(std::vector<ShapeAttribute>&vList);
    virtual ShapeAttribute  GetAttribute(LPCTSTR pstrName);
    virtual void            Serialize(CArchive& ar);
    virtual IATSDrawObj*    Clone();
    virtual BOOL            OnDraw(CDC *pDC,const CRect& rc);
    virtual IATSDrawObj*    IsPtInObj(const CPoint &pt);
    virtual IATSDrawObj*    OnPtInObj(const CPoint &pt);
    virtual void            Offset(float x,float y);
    virtual void            SetSelect(bool bSet);
protected:
    virtual void            UpdateData();
public:
    void                    AddFromResource(UINT uID,const CRect &src=CRect(0,0,0,0));
    void                    AddFromFilePath(LPCTSTR lpPath,const CRect &src=CRect(0,0,0,0));
    void                    SelectIndex(int index);
    void                    SelectID(int id);
    void                    SetWidth(int width);
    void                    SetHight(int height);
    void                    SetAngle(float fltAlg,int index=-1);
    void                    SetFlipX(bool bFlip,int index=-1);
    void                    SetFlipY(bool bFlip,int index=-1);
    void                    Cleanup();
public:
    static  bool            DrawImage(CDC * pDC,UINT uID,const CRect &rc);
    static  bool            DrawImage(Gdiplus::Graphics * g ,UINT uID,const CRect &rc);
    static  Gdiplus::Image *LoadImage(UINT uID);
private:
    struct      tagBitmapItem;
    CSize       m_size;
    int         m_angle;
    std::vector<tagBitmapItem*> m_vPicture;
    int         m_nSelIndex;
    bool        m_bFlipX;
    bool        m_bFlipY;
    RectF       m_rcBorder;
};

//----------------------------------------------------------
//图片库
class AFX_CLASS_EXPORT CATSDrawBaseImageLibrary:public CATSDrawBaseImage
{
public:
    enum StateType
    {
        State_First = 1,
        State_Lamp = State_First,
        State_ResetAlex,
        State_LightOut,
        State_Skip,
        State_Hold,
        State_Stop,
        State_Turnback,
        State_Driverless,
        State_FloodGate,
        State_mess,
        State_Alex,
        State_DTI,
        State_Last,
        State_Arrows,
        State_Coupled,
    };
public:
    CATSDrawBaseImageLibrary();
    CATSDrawBaseImageLibrary(const CATSDrawBaseImageLibary& src);
    virtual~CATSDrawBaseImageLibary();
public:
    virtual void            SetAttribute(LPCTSTR pstrName,COleVariant varValue);
    virtual int             GetAttributeList(std::vector<ShapeAttribute>&vList);
    virtual ShapeAttribute  GetAttribute(LPCTSTR pstrName);
    virtual void            Serialize(CArchive& ar);
    virtual IATSDrawObj*    Clone();
    virtual BOOL            OnDraw(CDC *pDC,const CRect& rc);  //
    virtual IATSDrawObj*    IsPtInObj(const CPoint &pt);

protected:
    virtual IATSDrawObj*    OnPtInObj(const CPoint &pt);
    virtual void            UpdateData();
public:
    void                    SetControlType(StateType type);
    StateType               GetControlType();
    bool                    IsControlType(StateType e);
protected:
    //状态图片类型
    StateType       m_eType;
    //不需要保存
    CRect           m_aReChangeType[2];
};

//----------------------------------------------------------
//图片文本
class AFX_CLASS_EXPORT CATSDrawBaseImageText:public CATSDrawBaseImageLibrary
{
public:
    enum
    {
        Bmp = 0x00000001,
        Text = 0x00000002,
    };
public:
    CATSDrawBaseImageText();
    CATSDrawBaseImageText(const CATSDrawBaseImageText& src);
    virtual~CATSDrawBaseImageText();
public:
    virtual void            Serialize(CArchive& ar);
    virtual IATSDrawObj*    Clone();
    virtual BOOL            OnDraw(CDC *pDC,const CRect& rc);  //
    virtual IATSDrawObj*    IsPtInObj(const CPoint &pt);
    virtual void            Offset(float x,float y);
    virtual void            SetName(LPCTSTR lpName);
    virtual void            Reset();
    virtual void            InitColor();
    virtual void            SetSelect(bool bSet);
protected:
    virtual IATSDrawObj*    OnPtInObj(const CPoint &pt);
    virtual void            UpdateData();
public:
    void AdjustText();
    int  GetTextHeight();
    void SetTextColor(DWORD color);
    void SetTextFlick(bool bSet);
    void SetTextHeight(int height);
protected:
    //名称
    CATSDrawBaseText*       m_pLabel;
    BOOL            m_bShowBmp;
};

//----------------------------------------------------------
//图片文本2
class AFX_CLASS_EXPORT CATSDrawBaseImageLabel:public IATSDrawObj
{
public:
    CATSDrawBaseImageLabel();

    CATSDrawBaseImageLabel(const CATSDrawBaseImageLabel& src);
    virtual~CATSDrawBaseImageLabel();
public:
    virtual void            Serialize(CArchive& ar);
    virtual IATSDrawObj*    Clone();
    virtual BOOL            OnDraw(CDC *pDC,const CRect& rc);  //
    virtual IATSDrawObj*    IsPtInObj(const CPoint &pt);
    virtual void            MoveTo(float x,float y);
    virtual void            Offset(float x,float y);
    virtual void            SetName(LPCTSTR lpName);
    virtual void            Reset();
    virtual void            InitColor();
    virtual void            SetSelect(bool bSet);
protected:
    virtual IATSDrawObj*    OnPtInObj(const CPoint &pt);
    virtual void    UpdateData();
public:

    void SetTextColor(DWORD color);
    void SetTextFlick(bool bSet);
protected:
    //名称
    CATSDrawBaseImageLibary*    m_pBmp;
    CATSDrawBaseText*   m_pLabel;
};

//////////////////////////////////////////////////////////////////////////
//状态装饰器

class CHgObjWrap
{
public:
    CHgObjWrap(IATSDrawObj * pObj);
    virtual void SetState(DWORD state = 0) = 0;
    virtual void SetDisable() = 0;
protected:
    IATSDrawObj * m_pObj;
};

//指示灯
class CHgObjWrapLamp : public CHgObjWrap
{
public:
    CHgObjWrapLamp(IATSDrawObj * pObj);
    virtual void SetState(DWORD state = 0);
    virtual void SetDisable();
    void SetGreen();
    void SetRed();
    void SetGray();
    void SetYellow();
    void SetShow(bool bShow);
private:
    CATSDrawBaseImageLibary * m_pLib;
};

//计轴预复位
class CHgObjWrapAlexReset : public CHgObjWrap
{
public:
    CHgObjWrapAlexReset(IATSDrawObj * pObj);
    virtual void SetState(DWORD state);
    virtual void SetDisable();
};

class CHgObjWrapMixTurnback : public CHgObjWrap
{
public:
    CHgObjWrapMixTurnback(IATSDrawObj * pObj);
    virtual void SetState(DWORD state);
    virtual void SetDisable();
    void SetMix(bool bSet);
};

class CHgObjWrapBentTurnback : public CHgObjWrap
{
public:
    CHgObjWrapBentTurnback(IATSDrawObj * pObj);
    virtual void SetState(DWORD state);
    virtual void SetDisable();
    void SetBent(bool bSet);
};

class CHgObjWrapStraightTurnback : public CHgObjWrap
{
public:
    CHgObjWrapStraightTurnback(IATSDrawObj * pObj);
    virtual void SetState(DWORD state);
    virtual void SetDisable();
    void SetStraight(bool bSet);
};

class CHgObjWrapAutoTurnback : public CHgObjWrap
{
public:
    CHgObjWrapAutoTurnback(IATSDrawObj * pObj);
    virtual void SetState(DWORD state);
    virtual void SetDisable();
    void SetAuto(bool bSet);
};

//按钮等
class CHgObjWrapBtnLamp : public CHgObjWrap
{
public:
    CHgObjWrapBtnLamp(IATSDrawObj * pObj);
    virtual void SetState(DWORD state = 0);
    virtual void SetDisable();
    void SetGray();
    void SetGreen();
    void SetRed();
};

//防淹门
class CHgObjWrapFYM : public CHgObjWrap
{
public:
    CHgObjWrapFYM(IATSDrawObj * pObj);
    virtual void SetState(DWORD state = 0);
    virtual void SetDisable();
    static bool OnFlick(UINT state,IATSDrawObj * ptr);
};

//LCW-ATS控
class CHgObjWrapLCW2ATSC : public CHgObjWrap
{
public:
    CHgObjWrapLCW2ATSC(IATSDrawObj * pObj);
    virtual void SetState(DWORD state = 0);
    virtual void SetDisable();
    static bool OnFlick(UINT state,IATSDrawObj * ptr);
};

//LCW-CBI控
