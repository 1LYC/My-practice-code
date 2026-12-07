#pragma once

class CATSDrawMgr : public IATSDrawMgr
{
public:
    CATSDrawMgr();
    virtual ~CATSDrawMgr();
    virtual void        SetDrawMode(BYTE mode);
    virtual bool        LoadFromFile(CWStr* file);
    virtual bool        LoadFromCache(void* buf, int size);
    virtual int         GetCount();
    virtual IATSDrawObj *  GetAt(int index);
    virtual void        OnDraw(CDC* pDC,const CRect& rc,FnCheckObj fn=nullptr);
    virtual IATSDrawObj *  IsPtInObj(const CPoint &pt);
    virtual IATSDrawObj*  Find(LPCTSTR name, int type=0);
    virtual IATSDrawObj*  FindIf(FnCheckObj fn, int type=0);
    virtual void        ForEach(FnCheckObj, int type=0);
    virtual void        RemoveAll();
    virtual void        CancelSelected();
    virtual CRect       GetWholeRect();
    virtual CRect       GetVisibleRect(FnCheckObj fn=nullptr);
    virtual void        SetActive(bool);
    virtual void        SetDDS(DWORD dv);
    virtual DWORD       GetDDS();
    virtual void        ModifyDDS(DWORD add,DWORD del);
    virtual void        UpdateState(IATSStateObj*);
    virtual void        CreateTrainWindow();
    virtual void        SetTag(DWORD);
    virtual DWORD       GetTag();
public:
    BOOL                Serialize(CArchive& ar);
    void                Add(IATSDrawObj*);
private:
    WDECLARESECT(m_cs_items)
    DWORD m_tag;
    enum{MAX_NUM = 500};
    std::map<WStr,IATSDrawObj*> m_key_name_obj[MAX_NUM];
    std::vector<IATSDrawObj*>  m_key_type_vct[MAX_NUM];
    struct stDDS;
    std::vector<stDDS*>   m_dds;
    int m_update_count;
    bool m_bCreateWindow;
public:
    // lyc: ÐÂÔö
    virtual void        UpdateStateXioa(IATSStateObj*);
    virtual void        CreateTrainWindowXioa();
};
