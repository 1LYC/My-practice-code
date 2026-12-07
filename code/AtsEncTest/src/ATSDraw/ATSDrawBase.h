#pragma once
#include "ATSDrawObj.h"
#include "ATSDrawHelper.h"


//----------------------------------------------------------------
//文本
class ATSDRAW_CLASS CATSDrawBaseText:public IATSDrawObj
{
public:
    CATSDrawBaseText();
    CATSDrawBaseText(const CATSDrawBaseText& src);
public:
    virtual void            SetAttribute(LPCTSTR pstrName,COleVariant varValue);
    virtual int             GetAttributeList(std::vector<ShapeAttribute>&vList);
    virtual ShapeAttribute  GetAttribute(LPCTSTR pstrName);
    virtual void            CreateObj();
    virtual void            AdjustObj();
    virtual void            Serialize(CArchive& ar);
    virtual IATSDrawObj*    Clone();
    virtual IATSDrawObj*    IsPtInObj(const CPoint &pt);
    virtual IATSDrawObj*    IsPtInRegon(const CPoint &pt);
    virtual void            Offset(float x,float y);
    virtual void            SetName(LPCTSTR lpName);
    virtual void            Reset();
    void                    SetAngle(float angle);
    virtual void            SetActive(bool);
protected:
    virtual void            OnDrawBk(CDC *pDC,const CRect& rc);
    virtual void            UpdateData();
    void                    OnAdjust();
public:
    int                     GetHeight();
    void                    SetHeight(LONG height);
    void                    SetWeight(LONG weight);
    void                    SetTextFace(LPCTSTR lpszFaceName);
    void                    SetLogFont(LOGFONT &lf){m_font=lf;}
    void                    SetTextShow(bool bl);
    void                    SetColor(COLORREF cl);
    DWORD                   GetColor();
    void                    SetTextColor(DWORD cl);
    void                    SetBordColor(DWORD cl);
    DWORD                   GetBordColor();
    void                    SetFillColor(DWORD cl);
    void                    SetFillShow(bool bl);
    void                    SetLineColor(DWORD cl);
    void                    SetBordShow(bool bl);
    void                    SetBordWidth(int width);
    void                    SetBordInset(bool bSet);

    void                    SetNameFlick(BOOL bl);
    void                    SetBordFlick(BOOL bl);
    void                    SetFillFlick(BOOL bl);
    void                    SetLineFlick(BOOL bl);

    LOGFONT&                GetFont(){return m_font;}
    SizeF                   GetTextSize();
    void                    SetPadding(int left,int top,int right,int bottom);
    void                    SetShowType(int type);
    int                     GetShowType();
    float                   GetAngle();

    void                    SetFixed(bool bl,int cx,int cy);

    void                    SetNameAddOn(LPCTSTR str);
    LPCTSTR                 GetNameAddOn();
private:
    void                    InitFont();
protected:
    LOGFONT  m_font;//字体
    DWORD    m_TextColor,m_FillColor;   //文本/边框/底线/填充
    bool     m_bShowText,m_bShowBorder,m_bShowUnder,m_bShowFill;//显示/隐藏
    int      m_BorderWidth;
    CRect    m_rcPadding;
    DWORD    m_BordColor;
    float    m_angle;
    int      m_iShowType;//外观, 可以是矩形、正方形、圆形
    int      m_iFontUnit;
    SizeF    m_szf;
    bool     m_bFixed;
    int      m_bBorderInset;
    CString  m_sNameAddon;//追加
};

//----------------------------------------------------------------
//点
class ATSDRAW_CLASS CATSDrawBasePoint:public IATSDrawObj
{
public:
    CATSDrawBasePoint();
    CATSDrawBasePoint(const CATSDrawBasePoint& src);
public:
    virtual void         Serialize(CArchive& ar);
    virtual IATSDrawObj* Clone();
    virtual IATSDrawObj* IsPtInObj(const CPoint &pt);
    virtual IATSDrawObj* IsPtInRegon(const CPoint &pt);
    virtual void         Offset(float x, float y);
protected:
    virtual void         OnDrawStyle(CDC* pDC,const CRect& rc);
public:
    VCT_POINTF        GetPoints();
    void             SetPoints(const VCT_POINTF &);
protected:
    VCT_POINTF       m_vPoint;
};

//----------------------------------------------------------------
//线段
class ATSDRAW_CLASS CATSDrawBaseLine:public CATSDrawBasePoint
{
public:
    CATSDrawBaseLine();
    CATSDrawBaseLine(const CATSDrawBaseLine& src);
public:
    virtual void            SetAttribute(LPCTSTR pstrName,COleVariant varValue);
    virtual int             GetAttributeList(std::vector<ShapeAttribute>&vList);
    virtual ShapeAttribute  GetAttribute(LPCTSTR pstrName);
    virtual void            CreateObj();
    virtual void            AdjustObj();
    virtual void            Serialize(CArchive& ar);
    virtual IATSDrawObj*    IsPtInObj(const CPoint &pt);
    virtual IATSDrawObj*    IsPtInRegon(const CPoint &pt);
    virtual void            Offset(float x, float y);
    virtual IATSDrawObj*    Clone();
    virtual void            SetColor(DWORD color);
protected:
    virtual void            OnDrawBk(CDC *pDC,const CRect& rc);
    virtual void            UpdateData();
public:
    void                    SetLinePoint(PointF * arr,int n);
    void                    SetLineWidth(int width);
    void                    SetLineColor(DWORD color);
    void                    SetLineStyle(int style);
    void                    SetLineInfo(DWORD color,int style,int width);
    void                    SetLineShow(bool bShow);
    void                    SetLineCount(int count);
    void                    SetStartCap(int cap);
    void                    SetEndCap(int cap);
    DWORD                   GetLineColor();
    void                    ShowLine(bool bShow);
    bool                    IsShowLine();
protected:
    DWORD       m_lineColor;
    int         m_lineStyle;
    int         m_lineWidth;
    BYTE        m_LineStartCap;
    BYTE        m_LineEndCap;
    bool        m_LineShow;
};

//----------------------------------------------------------------
//多边形
class ATSDRAW_CLASS CATSDrawBasePolygon:public CATSDrawBaseLine
{
public:
    CATSDrawBasePolygon();
    CATSDrawBasePolygon(const CATSDrawBasePolygon& src);
public:
    virtual void            SetAttribute(LPCTSTR pstrName,COleVariant varValue);
    virtual int             GetAttributeList(std::vector<ShapeAttribute>&vList);
    virtual ShapeAttribute  GetAttribute(LPCTSTR pstrName);
    virtual void            CreateObj();
    virtual void            AdjustObj();
    virtual void            Serialize(CArchive& ar);
    virtual IATSDrawObj*    Clone();
    virtual IATSDrawObj*    IsPtInObj(const CPoint &pt);
    virtual IATSDrawObj*    IsPtInRegon(const CPoint &pt);
    virtual void            Offset(float x, float y);
    virtual void            SetColor(DWORD color);
protected:
    virtual void            OnDrawBk(CDC *pDC,const CRect& rc);
    virtual void            UpdateData();
    virtual void            SeEdgeNum(int n);
    virtual void            SeEdgeLen(float len);
public:
    void                    SetBorderColor(DWORD color);
    void                    SetBorderFormat(int fmt);
    void                    SetFillColor(DWORD color);
    void                    SetFillShow(bool bShow);
    bool                    IsShowFill();
    void                    SetAngle(float angle);
    float                   GetAngle();
protected:
    float       m_len;
    float       m_angle;
    int         m_BorderFormat;
    int         m_FillColor;
    bool        m_FillShow;
    CString     m_sPicture;
public:
    void                    SetAngleXioa(float angle);
};

//----------------------------------------------------------------
//三角形
class ATSDRAW_CLASS CATSDrawBaseTriangle:public CATSDrawBasePolygon
{
public:
    CATSDrawBaseTriangle(float a=30,float b=30,float angle=60);
    CATSDrawBaseTriangle(const CATSDrawBaseTriangle& src);
public:
    virtual void            SetAttribute(LPCTSTR pstrName,COleVariant varValue);
    virtual int             GetAttributeList(std::vector<ShapeAttribute>&vList);
    virtual ShapeAttribute  GetAttribute(LPCTSTR pstrName);
    virtual void            CreateObj();
    virtual void            AdjustObj();
    virtual void            Serialize(CArchive& ar);
    virtual IATSDrawObj*    Clone();
protected:
    void                    OnAdjust();
public:
    void                    SetEdageLen1(float );
    void                    SetEdageLen2(float );
    void                    SetEdageAngle(float );
protected:
    float       m_edge_angle;//夹角
    float       m_edge_len1,m_edge_len2;//边长
};

//----------------------------------------------------------------
//正多边形
class ATSDRAW_CLASS CATSDrawBasePolygonEqual:public CATSDrawBasePolygon
{
public:
    CATSDrawBasePolygonEqual();
    CATSDrawBasePolygonEqual(const CATSDrawBasePolygonEqual& src);
    virtual IATSDrawObj* Clone();
};

//----------------------------------------------------------------
//矩形
class ATSDRAW_CLASS CATSDrawBaseRectangle:public CATSDrawBasePolygon
{
public:
    CATSDrawBaseRectangle(float w = 40,float h = 30);
    CATSDrawBaseRectangle(const CATSDrawBaseRectangle& src);
public:
    virtual void            SetAttribute(LPCTSTR pstrName,COleVariant varValue);
    virtual int             GetAttributeList(std::vector<ShapeAttribute>&vList);
    virtual ShapeAttribute  GetAttribute(LPCTSTR pstrName);
    virtual void            CreateObj();
    virtual void            AdjustObj();
    virtual void            Serialize(CArchive& ar);
    virtual IATSDrawObj*    Clone();
    virtual IATSDrawObj*    IsPtInObj(const CPoint &pt);
    virtual IATSDrawObj*    IsPtInRegon(const CPoint &pt);
protected:
    virtual void            OnDrawBk(CDC* pDC,const CRect& rc);
    virtual void            OnAdjust();
    virtual void            UpdateData();
public:
    void                    SetWidth(float w);
    void                    SetHeight(float h);
    void                    SetSize(float w,float h);
    float                   GetWidth();
    float                   GetHeight();
protected:
    float       m_width;
    float       m_height;
};

//----------------------------------------------------------------
//扇形
class ATSDRAW_CLASS CATSDrawBasePie:public CATSDrawBaseRectangle
{
public:
    CATSDrawBasePie(float w = 40,float h = 30,int pos8=0,float startAngle=0,float sweepAngle=90);
    CATSDrawBasePie(const CATSDrawBasePie& src);
public:
    virtual void            SetAttribute(LPCTSTR pstrName,COleVariant varValue);
    virtual int             GetAttributeList(std::vector<ShapeAttribute>&vList);
    virtual ShapeAttribute  GetAttribute(LPCTSTR pstrName);
    virtual void            Serialize(CArchive& ar);
    virtual IATSDrawObj*    Clone();
    virtual IATSDrawObj*    IsPtInObj(const CPoint &pt);
protected:
    virtual void            OnDrawBk(CDC *pDC,const CRect& rc);
private:
    int m_pos8;
    float m_startAngle;
    float m_sweepAngle;
};

//----------------------------------------------------------------
//椭圆
class ATSDRAW_CLASS CATSDrawBaseEllipse:public CATSDrawBaseRectangle
{
public:
    CATSDrawBaseEllipse(float w = 40,float h = 30);
    CATSDrawBaseEllipse(const CATSDrawBaseEllipse& src);
public:
    virtual void            SetAttribute(LPCTSTR pstrName,COleVariant varValue);
    virtual int             GetAttributeList(std::vector<ShapeAttribute>&vList);
    virtual ShapeAttribute  GetAttribute(LPCTSTR pstrName);
    virtual void            Serialize(CArchive& ar);
    virtual IATSDrawObj*    Clone();
    virtual IATSDrawObj*    IsPtInRegon(const CPoint &pt);
protected:
    virtual void            OnDrawBk(CDC *pDC,const CRect& rc);
    virtual void            UpdateData();
};

//----------------------------------------------------------------
//圆
class ATSDRAW_CLASS CATSDrawBaseCircle:public CATSDrawBaseEllipse
{
public:
    CATSDrawBaseCircle(float r = 15);
    CATSDrawBaseCircle(const CATSDrawBaseCircle& src);
public:
    virtual void            SetAttribute(LPCTSTR pstrName,COleVariant varValue);
    virtual int             GetAttributeList(std::vector<ShapeAttribute>&vList);
    virtual ShapeAttribute  GetAttribute(LPCTSTR pstrName);
    virtual void            Serialize(CArchive& ar);
    virtual IATSDrawObj*    Clone();
public:
    void                    SetRadius(float);
    float                   GetRadius();
protected:
    float       m_radius;
};

//----------------------------------------------------------------
//正方形
class ATSDRAW_CLASS CATSDrawBaseSquare:public CATSDrawBaseRectangle
{
public:
    CATSDrawBaseSquare(float len=30);
    CATSDrawBaseSquare(const CATSDrawBaseSquare& src);
public:
    virtual void            SetAttribute(LPCTSTR pstrName,COleVariant varValue);
    virtual int             GetAttributeList(std::vector<ShapeAttribute>&vList);
    virtual ShapeAttribute  GetAttribute(LPCTSTR pstrName);
    virtual IATSDrawObj*    Clone();
};

//图片
class ATSDRAW_CLASS CATSDrawBasePicture:public CATSDrawBaseRectangle
{
public:
    CATSDrawBasePicture(LPCTSTR path=_T(""),float w=30,float h=30);
    CATSDrawBasePicture(const CATSDrawBasePicture& src);
    virtual void            SetAttribute(LPCTSTR pstrName,COleVariant varValue);
    virtual int             GetAttributeList(std::vector<ShapeAttribute>&vList);
    virtual ShapeAttribute  GetAttribute(LPCTSTR pstrName);
    virtual void            CreateObj();
    virtual void            AdjustObj();
    virtual void            Serialize(CArchive& ar);
    virtual IATSDrawObj*    IsPtInObj(const CPoint &pt);
    virtual IATSDrawObj*    IsPtInRegon(const CPoint &pt);
    virtual IATSDrawObj*    Clone();

    static Gdiplus::Image * Load(LPCTSTR path);
protected:
    virtual void            OnDrawBk(CDC *pDC,const CRect& rc);
    virtual void            UpdateData();
public:
    void                    SetShowType(int t);
    void                    SetPicWidth(float w);
    void                    SetPicHeight(float h);
    void                    SetPicSize(float w, float h);
    void                    SetPic(float w,float h,float pw,float ph);
    void                    SetPicPath(LPCTSTR path);
    LPCTSTR                 GetPicPath();
    void                    SetPicName(LPCTSTR name);
protected:
    Image * m_pImge;
    std::string m_sPath;
    int m_iShowType;
    float m_pic_width;
    float m_pic_heigh;
};
