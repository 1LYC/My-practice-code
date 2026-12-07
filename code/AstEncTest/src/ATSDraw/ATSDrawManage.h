#pragma once

class ATSDRAW_CLASS CATSDrawManage
{
public:
    static  CATSDrawManage * Instance()
    {
        static CATSDrawManage s_ins;
        return &s_ins;
}
private:
    CATSDrawManage();
    ~CATSDrawManage();
public:
    void            Init(void*pm=nullptr);
    void            InitBuffer(void* lpBuf, UINT nCount);
    void            Load(LPCTSTR file);
    void            Save(LPCTSTR file);
    void            Release();
    virtual void    OnDraw(CDC* pDC,const CRect& rc);
    virtual CRect   GetVisibleRect();
    virtual IATSDrawObj * IsPtInObj(const CPoint &pt);
    virtual void    CancelSelected();
    virtual CRect   GetInterlockRect(int interid);
    virtual CRect   GetLocalRect(int locid);
    virtual CRect   GetAllRect();


public:
    BOOL    Serialize(CArchive& ar);    //读写


    void    SetDrawLogo(bool bFlag = true);
    void    SetAtsMode();
    void    SetEdtMode();
public:
    IATSDrawObj*   FindObj(CString csName);
    IATSDrawObj*   FindObj(int nInterlockId,CString csName);
    IATSDrawObj*   FindObj(int nInterlockId,CString csName,int type);


    IATSDrawObj*   FindObjByStationId(int nStationId,CString csName);
    IATSDrawObj*   FindObjByStationId(int nStationId,CString csName,int type);
    IATSDrawObj*   FindFuzzyByStationId(int nStationId,CString str);
    int            FindFuzzyByStationId(int nStationId,CString str,VCT_DRAW_OBJ &out);
    IATSDrawObj*   FindObjByProp(LPCTSTR prop);
    IATSDrawObj*   FindFuzzyPropByStationId(int nStationId,CString str);
    void   GetSignalByStationId(int nStationId,VCT_DRAW_OBJ &vObj);
    void   GetSignalByInterlockId(int nInterlockId,VCT_DRAW_OBJ &vObj);
    int    FindObjs(LPCTSTR name,VCT_DRAW_OBJ &vObj);

    void  GetStationByStationId(int nStationId,VCT_DRAW_OBJ &vObj);
    void  GetStationByInterlockId(int nInterlockId,VCT_DRAW_OBJ &vObj);
    LPCTSTR GetStationName(int nStationId);
    LPCTSTR GetInterlockName(int nInterlock);
    IATSDrawObj*   GetStaSystem(int nStationId);
    IATSDrawObj*   GetStation(int nStationId);
    int    GetInterlockId(IATSDrawObj * pObj);

    void   ShowStation(int nStationId,BOOL bShow=TRUE,int act=0);
    void   ShowInterlockOnly(int nInterlockId);
    void   HideLcwRouteEnd();
    void   ShowAll();
    void   HideAll();
    CRect  GetStationRect(int nStationId);

    bool   SetTrainWndFontSize(int size);

    int    GetTrainWndFontSize();

    void   SetNumberShowType(int type);

    void   SetDisplayConfig(DWORD style);

    BOOL   Insert(int nInterlockId);
    BOOL   Insert(ATSDRAW_OBJ_TYPE type, const CPoint &point);
    BOOL   InsertObj( IATSDrawObj *pObj);
    void   Clean();
    void   DeleteInterlockUnit(int nInterlockId);
    void   SetPresentInterlockId(int nInterlockId);
    void   ShowTrainWnd(BOOL bShow);
    void   SetAllDeviceColor();
    void   SetStationDeviceGray(int staid);
    void   SetInterlockDeviceGray(int interid);

    void   UnConnectShow();
    void   OnConnectShow();
    void   CancelHover();                          //取消设备的选中状态

    void   DeleteSelected();                      //删除选择的设备，单选或者多选
    void   MoveSelectedPos(float x,float y);      //移动已选
    bool   GetAdsorbPort(IATSDrawObj *pSrc,const CPoint &pt,CPoint &ptOut);
    BOOL   IsSelected();
    void   SelecteRect(const CRect &rc);
    void   GetSelected(VCT_DRAW_OBJ &vct);
    void   BringTop(IATSDrawObj * pObj);
    void   BringBack(IATSDrawObj * pObj);
    IATSDrawObj*  GetMoveTrain(LPCTSTR name,bool if_not_found_do_create=false);
    void   RemoveMoveTrain(LPCTSTR name);
    void   RemoveAllMoveTrain();

    CRect  GetMapRect(int nInterlockId = -1);
    void   CheckWriteInfo(std::vector<CString> &vInfo);
    void   TrimName(CString &cName);
    IATSDrawObj*   GetNewObj(ATSDRAW_OBJ_TYPE type);
    VCT_DRAW_OBJ&GetVctMObj(){return m_objs;}
    void   UpdatePacket(void*pData);
    bool   OnReset(IATSDrawObj*pObj);
    void   ResetTrainWnd();


    void   ForEachObject(std::function<bool(IATSDrawObj*)> fn);

    bool   RemoveOutOfRange(const CRect &rc);

    void   Test();

protected:

    void   OnAutoCreateMoreTrainWnd();
    void   OnCombineTrainWnd();
    void   OnCreateTrainWindow();

    VCT_DRAW_OBJ    m_objs;

    //std::map<ATSDRAW_OBJ_TYPE,IATSDrawObj*> m_station;
    //std::map<ATSDRAW_OBJ_TYPE,IATSDrawObj*> m_track;
    //std::map<ATSDRAW_OBJ_TYPE,IATSDrawObj*> m_turnoff;
public:
    bool   GetAdsorbPortXioa(IATSDrawObj *pSrc,const CPoint &pt,CPoint &ptOut);
};

#define InsMap CATSDrawManage::Instance()
