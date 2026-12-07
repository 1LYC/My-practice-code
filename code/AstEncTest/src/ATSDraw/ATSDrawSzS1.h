#pragma once
#include "ATSDrawObj.h"
#include "ATSDrawBase.h"

//S1基本类
class ATSDRAW_CLASS CATSDrawSzS1Obj:public IATSDrawObj
{
public:
    CATSDrawSzS1Obj();
    CATSDrawSzS1Obj(const CATSDrawSzS1Obj& src);
    ~CATSDrawSzS1Obj();
public:
    virtual void            SetAttribute(LPCTSTR pstrName,COleVariant varValue);
    virtual int             GetAttributeList(std::vector<ShapeAttribute>&vList);
    virtual ShapeAttribute  GetAttribute(LPCTSTR pstrName);
    virtual void            Serialize(CArchive& ar);
    virtual IATSDrawObj*    Clone();
    virtual IATSDrawObj*    IsPtInObj(const CPoint &pt);
    virtual IATSDrawObj*    IsPtInRegon(const CPoint &pt);
    virtual void            Offset(float x, float y);
    virtual void            SetName(LPCTSTR lpName);
    virtual void            SetPosture(int);
    virtual int             GetPosture();
protected:
    virtual void            UpdateData();
    virtual void            OnAdjust();
    virtual void            SetObjAngle(float);
    virtual float           GetObjAngle();
protected:
    int m_iPosture;
    float m_fObjAngle;
};

//普通指示灯
class ATSDRAW_CLASS CATSDrawSzS1IconText:public CATSDrawSzS1Obj
{
public:
    CATSDrawSzS1IconText();
    CATSDrawSzS1IconText(const CATSDrawSzS1IconText& src);
public:
    virtual void            SetAttribute(LPCTSTR pstrName,COleVariant varValue);
    virtual int             GetAttributeList(std::vector<ShapeAttribute>&vList);
    virtual void            CreateObj();
    virtual void            AdjustObj();
    virtual ShapeAttribute  GetAttribute(LPCTSTR pstrName);
    virtual void            Serialize(CArchive& ar);
    virtual IATSDrawObj*    Clone();
    virtual IATSDrawObj*    IsPtInObj(const CPoint &pt);
    virtual IATSDrawObj*    IsPtInRegon(const CPoint &pt);
    virtual void            SetActive(bool bActive);
    virtual void            SetStateObj(IATSStateObj * ptr);
protected:
    virtual void            OnDrawStyle(CDC *pDC,const CRect& rc);
public:
    void                    SetPicName(LPCTSTR pic);
    LPCTSTR                GetPicName();
    void                    OnInitMember();
    void                    SetRoundRed();
    void                    SetRoundGray();
    void                    SetRoundYellow();
    void                    SetRoundGreen();
    void                    SetSquareRed();
    void                    SetSquareGray();
    void                    SetSquareGreen();
protected:
    std::string       m_pic_name;
    CATSDrawBaseText*  m_pName;
    CATSDrawBasePicture* m_pIcon;
};

//计数/计数指示灯
class ATSDRAW_CLASS CATSDrawSzS1IconTimerCounter:public CATSDrawSzS1Obj
{
public:
    CATSDrawSzS1IconTimerCounter();
    CATSDrawSzS1IconTimerCounter(const CATSDrawSzS1IconTimerCounter& src);
public:
    virtual void            SetAttribute(LPCTSTR pstrName,COleVariant varValue);
    virtual int             GetAttributeList(std::vector<ShapeAttribute>&vList);
    virtual ShapeAttribute GetAttribute(LPCTSTR pstrName);
    virtual void            CreateObj();
    virtual void            AdjustObj();
    virtual void            Serialize(CArchive& ar);
    virtual IATSDrawObj*    Clone();
    virtual void            SetActive(bool bActive);
    virtual void            SetStateObj(IATSStateObj * ptr);
public:
    void                    SetPicName(LPCTSTR pic);
    LPCTSTR                GetPicName();
    void                    OnInitMember();
    void                    SetRoundRed();
    void                    SetRoundGray();
    void                    SetRoundYellow();
    void                    SetRoundGreen();
    void                    SetSquareRed();
    void                    SetSquareGray();
protected:
    std::string           m_pic_name;
    CATSDrawBaseText*      m_pName;
    CATSDrawBasePicture*   m_pIcon;
    CATSDrawBaseText*      m_pTimer;
    CATSDrawBaseText*      m_pCounter;
};

//文本计时、计数器
class ATSDRAW_CLASS CATSDrawSzS1TextCounter:public CATSDrawSzS1Obj
{
public:
    CATSDrawSzS1TextCounter();
    CATSDrawSzS1TextCounter(const CATSDrawSzS1TextCounter& src);
public:
    virtual void            SetAttribute(LPCTSTR pstrName,COleVariant varValue);
    virtual int             GetAttributeList(std::vector<ShapeAttribute>&vList);
    virtual ShapeAttribute GetAttribute(LPCTSTR pstrName);
    virtual void            CreateObj();
    virtual void            AdjustObj();
    virtual void            Serialize(CArchive& ar);
    virtual IATSDrawObj*    Clone();
    virtual void            SetActive(bool bActive);
    virtual void            SetStateObj(IATSStateObj * ptr);
public:
    void                    OnInitMember();
protected:
    CATSDrawBaseText*       m_pName;
    CATSDrawBaseText*       m_pTimer;
};

//按钮计时器
class ATSDRAW_CLASS CATSDrawSzS1IconTimer:public CATSDrawSzS1Obj
{
public:
    CATSDrawSzS1IconTimer();
    CATSDrawSzS1IconTimer(const CATSDrawSzS1IconTimer& src);
public:
    virtual void            SetAttribute(LPCTSTR pstrName,COleVariant varValue);
    virtual int             GetAttributeList(std::vector<ShapeAttribute>&vList);
    virtual ShapeAttribute  GetAttribute(LPCTSTR pstrName);
    virtual void            CreateObj();
    virtual void            AdjustObj();
    virtual void            Serialize(CArchive& ar);
    virtual IATSDrawObj*    Clone();
    virtual IATSDrawObj*    IsPtInRegon(const CPoint &pt);
    virtual void            SetActive(bool bActive);
    virtual void            SetStateObj(IATSStateObj * ptr);
protected:
    virtual void            OnDrawStyle(CDC *pDC,const CRect& rc);
public:
    void                    SetPicName(LPCTSTR pic);
    LPCTSTR                GetPicName();
    void                    OnInitMember();
    void                    SetRoundRed();
    void                    SetRoundGray();
    void                    SetRoundYellow();
    void                    SetRoundGreen();
    void                    SetSquareRed();
    void                    SetSquareGray();
    void                    SetSquareGreen();
protected:
    std::string             m_pic_name;
    CATSDrawBaseText*       m_pName;
    CATSDrawBasePicture*    m_pIcon;
    CATSDrawBaseText*       m_pTimer;
};

//按钮计数器
class ATSDRAW_CLASS CATSDrawSzS1IconCounter:public CATSDrawSzS1IconTimer
{
public:
public:
    CATSDrawSzS1IconCounter();
    CATSDrawSzS1IconCounter(const CATSDrawSzS1IconCounter& src);
    virtual void            AdjustObj();
    virtual IATSDrawObj*     Clone();
    virtual void            SetActive(bool bActive);
    virtual void            SetStateObj(IATSStateObj * ptr);
};

//电流表
class ATSDRAW_CLASS CATSDrawSzS1Ammeter:public CATSDrawSzS1Obj
{
public:
    CATSDrawSzS1Ammeter();
    CATSDrawSzS1Ammeter(const CATSDrawSzS1Ammeter& src);
public:
    virtual void            SetAttribute(LPCTSTR pstrName,COleVariant varValue);
    virtual int             GetAttributeList(std::vector<ShapeAttribute>&vList);
    virtual ShapeAttribute  GetAttribute(LPCTSTR pstrName);
    virtual void            CreateObj();
    virtual void            AdjustObj();
    virtual void            Serialize(CArchive& ar);
    virtual IATSDrawObj*    Clone();
    virtual void            SetActive(bool bActive);
    virtual void            SetStateObj(IATSStateObj * ptr);
protected:
    virtual void            OnDrawBk(CDC *pDC,const CRect& rc);
public:
    void                    SetPicName(LPCTSTR pic);
    LPCTSTR                GetPicName();
protected:
    std::string             m_pic_name;
    float                   m_value;
};

//GAMA
class ATSDRAW_CLASS CATSDrawSzS1Gama:public CATSDrawBaseLine
{
public:
    CATSDrawSzS1Gama();
    CATSDrawSzS1Gama(const CATSDrawSzS1Gama& src);
public:
    virtual IATSDrawObj*    Clone();
    virtual void            SetActive(bool);
    virtual void            SetStateObj(IATSStateObj * ptr);
protected:
    virtual void            OnDrawBk(CDC *pDC,const CRect& rc);
};

//EVA
class ATSDRAW_CLASS CATSDrawSzS1Eva:public CATSDrawBaseLine
{
public:
    CATSDrawSzS1Eva();
    CATSDrawSzS1Eva(const CATSDrawSzS1Eva& src);
    virtual void            SetActive(bool);
    virtual void            SetStateObj(IATSStateObj * ptr);
public:
    virtual IATSDrawObj*    Clone();
};

//ESA
class ATSDRAW_CLASS CATSDrawSzS1Esa:public CATSDrawSzS1Obj
{
public:
    CATSDrawSzS1Esa();
    CATSDrawSzS1Esa(const CATSDrawSzS1Esa& src);
public:
    virtual void            SetAttribute(LPCTSTR pstrName,COleVariant varValue);
    virtual int             GetAttributeList(std::vector<ShapeAttribute>&vList);
    virtual ShapeAttribute  GetAttribute(LPCTSTR pstrName);
    virtual void            CreateObj();
    virtual void            AdjustObj();
    virtual void            Serialize(CArchive& ar);
    virtual BOOL            OnDraw(CDC *pDC,const CRect& rc);
    virtual IATSDrawObj*    Clone();
    virtual void            Offset(float x, float y);
    virtual void            SetActive(bool);
    virtual void            SetStateObj(IATSStateObj * ptr);
protected:
    virtual void            OnDrawBk(CDC *pDC,const CRect& rc);
    virtual void            UpdateData();
public:
    void                    SetEndWidth(float f);
    void                    SetEndHeight(float f);
private:
    VCT_POINTF m_pts;
    float m_end_width;
    float m_end_height;
    bool  m_bStartPoint;
    bool  m_bEndPoint;
    CATSDrawBaseLine *      m_pLine;
};

//信号机
class ATSDRAW_CLASS CATSDrawSzS1Signal:public CATSDrawSzS1Obj
{
public:
    CATSDrawSzS1Signal();
    CATSDrawSzS1Signal(const CATSDrawSzS1Signal& src);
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
    virtual void            SetName(LPCTSTR str);
    virtual void            SetActive(bool);
    virtual void            SetPosture(int);
    virtual void            SetStateObj(IATSStateObj *pObj);
protected:
    virtual void            OnDrawBk(CDC *pDC,const CRect& rc);
    virtual void            OnDrawStyle(CDC *pDC,const CRect& rc);
    virtual void            UpdateData();
    virtual void            OnAdjust();
private:
    void                    OnInitMember();
    float                   GetPostureAngle();
private:
    CATSDrawBaseText* m_pName;
    CATSDrawBaseCircle* m_pGreen;
    CATSDrawBaseCircle* m_pYellow;
    CATSDrawBaseRectangle* m_pSeat;
    CATSDrawBaseLine* m_pSeat2;
    CATSDrawBaseTriangle* m_pMode;
    CATSDrawBaseText* m_pTime;
    CATSDrawBasePicture* m_pOrder;
    CATSDrawBaseLine* m_pArrow;
    CATSDrawBaseRectangle* m_pX1;
    CATSDrawBaseRectangle* m_pX2;
};

//道岔
class ATSDRAW_CLASS CATSDrawSzS1Switch:public CATSDrawSzS1Obj
{
public:
    CATSDrawSzS1Switch();
    CATSDrawSzS1Switch(const CATSDrawSzS1Switch& src);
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
    virtual void            SetActive(bool);
    virtual void            SetPosture(int);
    virtual void            SetStateObj(IATSStateObj *pObj);
protected:
    virtual void            OnDrawBk(CDC *pDC,const CRect& rc);
    virtual void            OnDrawStyle(CDC *pDC,const CRect& rc);
    virtual void            UpdateData();
    virtual void            OnAdjust();
public:
    void                    SetSecNum(int n);
    int                     GetSecNum();
    LPCTSTR                 GetTrackName();
    void                    SetTrainWindow(const std::vector<CATSDrawSzS1TrainWindow*>&);
    void                    GetTrainWindowCreatePoints(VCT_POINTF &vct);
    void                    GetPoints(bool bDW, VCT_POINTF &vct);
    void                    UpdateTrain(void*,void*);
private:
    void                    OnInitMember();
    void                    SetYP(bool bSet,bool bNormal);
private:
    VCT_POINTF m_pts;
    DWORD m_state2;
    int m_sec_num;
    CATSDrawBaseText* m_pSwitch;
    CATSDrawBaseText* m_pTrack;
    CATSDrawBaseCircle * m_pLock;
    std::vector<CATSDrawSzS1TrainWindow*> m_vWindow;
    int m_aLimit[12];
    int m_aZY[12];
    bool m_bFS;
    bool m_bYFW;
    bool m_bITC;
};

//----------------------------------------------------------
//车次窗
class ATSDRAW_CLASS CATSDrawSzS1TrainWindow:public CATSDrawSzS1Obj
{
public:
    CATSDrawSzS1TrainWindow();
    CATSDrawSzS1TrainWindow(const CATSDrawSzS1TrainWindow& src);
public:
    virtual void            SetAttribute(LPCTSTR pstrName,COleVariant varValue);
    virtual int             GetAttributeList(std::vector<ShapeAttribute>&vList);
    virtual ShapeAttribute  GetAttribute(LPCTSTR pstrName);
    virtual void            CreateObj();
    virtual void            AdjustObj();
    virtual void            Serialize(CArchive& ar);
    virtual IATSDrawObj*    Clone();
    virtual void            OnDrawBk(CDC *pDC,const CRect& rc);
    virtual IATSDrawObj*    IsPtInObj(const CPoint &pt);
    virtual IATSDrawObj*    IsPtInRegon(const CPoint &pt);
    virtual void            Offset(float x,float y);
    virtual void            SetName(LPCTSTR lpName);
    virtual void            SetStateObj(IATSStateObj * ptr);
    virtual void            SetActive(bool bAct);
protected:
    virtual void            OnAdjust();
    virtual void            OnDrawStyle(CDC *pDC,const CRect& rc);
public:
    void                    SetNumber(LPCTSTR str);
    LPCTSTR                 GetNumber();
    void                    SetPvidShow(bool);
    void                    SetILOCK(bool);
    void                    SetFontSize(float size);
private:
    void                    OnInitMember();
private:
    CATSDrawBaseText * m_pNumber;
    CATSDrawBaseText * m_pLSpeed;
    CATSDrawBaseText * m_pRSpeed;
    CATSDrawBaseText * m_pHold;
    CATSDrawBaseText * m_pSkip;
    CATSDrawBaseText * m_pDoor;
    CATSDrawBaseText * m_pWarn;
    CATSDrawBaseText * m_pClear;
    CATSDrawBaseText * m_pFAM;
    CATSDrawBaseText * m_pCross;//跨线"k"
    CATSDrawBaseRectangle * m_pLDir;
    CATSDrawBasePie * m_pLRun;
    CATSDrawBaseRectangle * m_pRDir;
    CATSDrawBasePie * m_pRRun;
    CATSDrawBaseLine * m_pStop;

    CATSDrawBaseText * m_pDcid;
    CATSDrawBaseText * m_pTid;
    CATSDrawBaseText * m_pTrip;
    CATSDrawBaseText * m_pLSim;
    CATSDrawBaseText * m_pRSim;
};

//----------------------------------------------------------
//虚拟站台
class ATSDRAW_CLASS CATSDrawSzS1VirDock:public CATSDrawSzS1Obj
{
public:
    CATSDrawSzS1VirDock();
    CATSDrawSzS1VirDock(const CATSDrawSzS1VirDock& src);
public:
    virtual void            CreateObj();
    virtual void            AdjustObj();
    virtual void            Serialize(CArchive& ar);
    virtual IATSDrawObj*    Clone();
    virtual IATSDrawObj*    IsPtInObj(const CPoint &pt);
    virtual IATSDrawObj*    IsPtInRegon(const CPoint &pt);
    virtual void            Offset(float x, float y);
    virtual void            SetActive(bool bActive);
    virtual void            SetPosture(int);
    virtual void            SetStateObj(IATSStateObj * ptr);
protected:
    virtual void            OnDrawBk(CDC *pDC,const CRect& rc);
    virtual void            OnAdjust();
private:
    void                    OnInitMember();
private:
    DWORD m_color;
    CATSDrawBaseRectangle* m_pBody;
    CATSDrawBasePicture * m_pStop;
    CATSDrawBasePicture* m_pRest;
    CATSDrawBasePicture* m_pWake;
};

//轨道
class ATSDRAW_CLASS CATSDrawSzS1Track:public CATSDrawSzS1Obj
{
public:
    CATSDrawSzS1Track();
    CATSDrawSzS1Track(const CATSDrawSzS1Track& src);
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
    virtual BOOL            OnDraw(CDC *pDC,const CRect& rc);
    virtual void            Offset(float x,float y);
    virtual void            SetActive(bool);
    virtual void            SetStateObj(IATSStateObj * ptr);
public:
    void                    SetSecNum(int n);
    int                     GetSecNum();
    void                    SetSecLen(float f);
    void                    SetSepShow(bool b);
    void                    SetAverage(bool fixed);
    void                    SetMovSelf(bool b);
    void                    GetEverySecMidPoint(VCT_POINTF &vct);
    void                    SetTrainWindow(const std::vector<CATSDrawSzS1TrainWindow*>&vct);
    void                    GetTrainWindowCreatePoints(VCT_POINTF &vct);
    void                    GetPoints(int index, VCT_POINTF &vct);
    void                    UpdateTrain(void*,void*);
protected:
    virtual void            OnDrawBk(CDC *pDC,const CRect& rc);  //
    virtual void            OnDrawStyle(CDC *pDC,const CRect& rc);
    virtual void            UpdateData();
protected:
    void                    OnAdjust();
    void                    SetYP(bool bSet,bool bNormal);
    void                    OnInitMember();
protected:
    CATSDrawBaseText* m_pName;
    VCT_POINTF m_pts;
    int m_sec_num;
    float m_sec_len;
    bool m_sep_show;
    bool m_mov_self;
    std::vector<CATSDrawSzS1TrainWindow*> m_vWindow;
    int m_aLimit[12];
    int m_aZY[12];
    bool m_bITC;
};

//绝缘节
class ATSDRAW_CLASS CATSDrawSzS1JYJ:public CATSDrawSzS1Obj
{
public:
    CATSDrawSzS1JYJ();
    CATSDrawSzS1JYJ(const CATSDrawSzS1JYJ& src);
public:
    virtual void            SetAttribute(LPCTSTR pstrName,COleVariant varValue);
    virtual int             GetAttributeList(std::vector<ShapeAttribute>&vList);
    virtual ShapeAttribute  GetAttribute(LPCTSTR pstrName);
    virtual void            CreateObj();
    virtual void            AdjustObj();
    virtual void            Serialize(CArchive& ar);
    virtual IATSDrawObj*    Clone();
    virtual IATSDrawObj*    IsPtInObj(const CPoint &pt);
    virtual void            Offset(float x,float y);
    virtual void            SetName(LPCTSTR lpName);
};

//线路终点
class ATSDRAW_CLASS CATSDrawSzS1End:public CATSDrawSzS1Obj
{
public:
    CATSDrawSzS1End();
    CATSDrawSzS1End(const CATSDrawSzS1End& src);
public:
    virtual void            SetAttribute(LPCTSTR pstrName,COleVariant varValue);
    virtual int             GetAttributeList(std::vector<ShapeAttribute>&vList);
    virtual ShapeAttribute  GetAttribute(LPCTSTR pstrName);
    virtual void            CreateObj();
    virtual void            AdjustObj();
    virtual void            Serialize(CArchive& ar);
    virtual IATSDrawObj*    Clone();
    virtual IATSDrawObj*    IsPtInObj(const CPoint &pt);
    virtual void            Offset(float x,float y);
    virtual void            SetPosture(int);
protected:
    virtual void            OnDrawBk(CDC *pDC,const CRect& rc);
};

//防淹门
class ATSDRAW_CLASS CATSDrawSzS1FD:public CATSDrawSzS1Obj
{
public:
    CATSDrawSzS1FD();
    CATSDrawSzS1FD(const CATSDrawSzS1FD& src);
public:
    virtual void            SetAttribute(LPCTSTR pstrName,COleVariant varValue);
    virtual int             GetAttributeList(std::vector<ShapeAttribute>&vList);
    virtual ShapeAttribute  GetAttribute(LPCTSTR pstrName);
    virtual void            CreateObj();
    virtual void            AdjustObj();
    virtual void            Serialize(CArchive& ar);
    virtual IATSDrawObj*    Clone();
    virtual IATSDrawObj*    IsPtInObj(const CPoint &pt);
    virtual void            Offset(float x,float y);
    virtual void            SetPosture(int);
    virtual void            SetActive(bool bAct);
    virtual void            SetStateObj(IATSStateObj * ptr);
protected:
    virtual void            OnDrawBk(CDC *pDC,const CRect& rc);
public:
    void                    SetScale(float);
protected:
    float                   m_scale;
};

//站台
class ATSDRAW_CLASS CATSDrawSzS1Dock:public CATSDrawSzS1Obj
{
public:
    CATSDrawSzS1Dock();
    CATSDrawSzS1Dock(const CATSDrawSzS1Dock& src);
public:
    virtual void            CreateObj();
    virtual void            AdjustObj();
    virtual void            Serialize(CArchive& ar);
    virtual IATSDrawObj*    Clone();
    virtual IATSDrawObj*    IsPtInObj(const CPoint &pt);
    virtual IATSDrawObj*    IsPtInRegon(const CPoint &pt);
    virtual void            Offset(float x, float y);
    virtual void            SetActive(bool bActive);
    virtual void            SetPosture(int);
    virtual void            SetStateObj(IATSStateObj * ptr);
protected:
    virtual void            OnDrawBk(CDC *pDC,const CRect& rc);
    virtual void            OnDrawStyle(CDC *pDC,const CRect& rc);
    virtual void            UpdateData();
    virtual void            OnAdjust();
private:
    void                    OnInitMember();
private:
    VCT_POINTF m_pts;
    DWORD m_color;
    CATSDrawBasePicture * m_pRest;
    CATSDrawBaseText * m_pAHL;
    CATSDrawBaseText * m_pTime;
    CATSDrawBasePicture * m_pDoor;
    CATSDrawBaseSquare * m_pEbs;
    CATSDrawBasePicture * m_pSnow;
    CATSDrawBasePicture * m_pWake;
    CATSDrawBaseText * m_pAHR;
    CATSDrawBaseText * m_pHold;
    CATSDrawBaseText * m_pSkip;
    CATSDrawBasePicture * m_pStop;
    CATSDrawBaseText * m_pClear;
    CATSDrawBasePicture * m_pLevel;
};

//折返1
class ATSDRAW_CLASS CATSDrawSzS1Cycle1:public CATSDrawSzS1Obj
{
public:
    CATSDrawSzS1Cycle1();
    CATSDrawSzS1Cycle1(const CATSDrawSzS1Cycle1& src);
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
    virtual void            SetPosture(int);
    virtual void            SetActive(bool bActive);
    virtual void            SetStateObj(IATSStateObj * ptr);
protected:
    virtual void            OnDrawBk(CDC *pDC,const CRect& rc);
    virtual void            UpdateData();
    virtual void            OnAdjust();
public:
    void                    SetOpen(bool set);
protected:
    VCT_POINTF m_pts;
    bool m_bOpen;
};

//折返2
class ATSDRAW_CLASS CATSDrawSzS1Cycle2:public CATSDrawSzS1Obj
{
public:
    CATSDrawSzS1Cycle2();
    CATSDrawSzS1Cycle2(const CATSDrawSzS1Cycle2& src);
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
    virtual void            SetPosture(int);
    virtual void            SetActive(bool bActive);
    virtual void            SetStateObj(IATSStateObj * ptr);
protected:
    virtual void            OnDrawBk(CDC *pDC,const CRect& rc);
    virtual void            UpdateData();
    virtual void            OnAdjust();
public:
    void                    SetOpen(bool set);
protected:
    VCT_POINTF m_pts;
    bool m_bOpen;
};

//折返3
class ATSDRAW_CLASS CATSDrawSzS1Cycle3:public CATSDrawSzS1Obj
{
public:
    CATSDrawSzS1Cycle3();
    CATSDrawSzS1Cycle3(const CATSDrawSzS1Cycle3& src);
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
    virtual void            SetPosture(int);
    virtual void            SetActive(bool bActive);
    virtual void            SetStateObj(IATSStateObj * ptr);
protected:
    virtual void            OnDrawBk(CDC *pDC,const CRect& rc);
    virtual void            UpdateData();
    virtual void            OnAdjust();
public:
    void                    SetOpen(bool set);
protected:
    VCT_POINTF m_pts;
    bool m_bOpen;
};

//折返4
class ATSDRAW_CLASS CATSDrawSzS1Cycle4:public CATSDrawSzS1Obj
{
public:
    CATSDrawSzS1Cycle4();
    CATSDrawSzS1Cycle4(const CATSDrawSzS1Cycle4& src);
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
    virtual void            SetPosture(int);
    virtual void            SetActive(bool bActive);
    virtual void            SetStateObj(IATSStateObj * ptr);
protected:
    virtual void            OnDrawBk(CDC *pDC,const CRect& rc);
    virtual void            UpdateData();
    virtual void            OnAdjust();
public:
    void                    SetOpen(bool set);
protected:
    VCT_POINTF m_pts;
    bool m_bOpen;
};

//ATC
class ATSDRAW_CLASS CATSDrawSzS1ATC:public CATSDrawSzS1Obj
{
public:
    CATSDrawSzS1ATC();
    CATSDrawSzS1ATC(const CATSDrawSzS1ATC& src);
public:
    virtual void            CreateObj();
    virtual void            AdjustObj();
    virtual void            Serialize(CArchive& ar);
    virtual IATSDrawObj*    Clone();
    virtual IATSDrawObj*    IsPtInObj(const CPoint &pt);
    virtual IATSDrawObj*    IsPtInRegon(const CPoint &pt);
    virtual void            Offset(float x, float y);
    virtual void            SetName(LPCTSTR str);
    virtual void            SetActive(bool bActive);
    virtual void            SetStateObj(IATSStateObj * ptr);
protected:
    virtual void            OnDrawBk(CDC *pDC,const CRect& rc);
    virtual void            OnAdjust();
private:
    void                    OnInitMember();
private:
    CATSDrawBaseText*       m_pName;
    CATSDrawBaseText*       m_pTime;
    CATSDrawBaseText*       m_pMode;
};

class IATSStateMgr;
class IATSStateTrain;
class IATSStateLogicTrack;
typedef std::function<float(IATSStateLogicTrack*,int vir)> FnGetVirLen;//设置获取虚拟区段的长度钩子

//列车
class ATSDRAW_CLASS CATSDrawSzS1Train:public IATSDrawObj
{
public:
    CATSDrawSzS1Train();
    CATSDrawSzS1Train(const CATSDrawSzS1Train& src);
    ~CATSDrawSzS1Train();
public:
    virtual IATSDrawObj*    Clone();
protected:
    virtual BOOL            OnDraw(CDC *pDC,const CRect& rc);
public:
    void                    Proc(IATSStateMgr * pMgr,IATSDrawMgr*pDraw,IATSStateTrain*,FnGetVirLen fn);
private:
    void                    OnInit(IATSStateTrain*);
    void                    OnSet(float len1,float len2);
    void                    OnAdd(IATSStateLogicTrack*pTrack);
private:
    struct INFO;
    INFO * m_pInfo;
};
