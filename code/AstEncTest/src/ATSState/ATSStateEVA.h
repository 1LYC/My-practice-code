#pragma once

class IATSStateEVA;

/*
	区间疏散按钮 Req_01_1
*/
class ATSSTATE_CLASS IATSStateReq : public IATSStateObj
{
public:
	IATSStateReq(LPCTSTR name,int id,int sid,int lid);
	virtual int          GetType();
	virtual void         InitState();
public:
	bool                 IsActive();
	void                 SetActive(bool b1);
	void                 SetBypass(bool bSet);
	bool                 IsBypass();
	bool                 IsEvaOk();

	void                 TryButtonEva();
	void                 TryTrainEva();
	void                 TryRecover();
	bool                 CanRecover();
	void                 AddSec(IATSStateEVA*);
	void                 AddZones(IATSStateTrack*);
public:
	ARRAY_EVA            m_aSec;
	ARRAY_TRACK          m_aZones;//区段
public:
	struct INFO;
	INFO *               m_pInfo;
};

/*
	区间疏散区域: Sec_01_1
	1.Req按钮管理;
	2-ZC区间疏散分解处 (和Req按钮无关);
	3-站台门 (和Req按钮无关)
*/
class ATSSTATE_CLASS IATSStateEVA : public IATSStateObj
{
public:
	IATSStateEVA(LPCTSTR name,int id,int sid,int lid);
	virtual int          GetType();
	virtual void         InitState();
	virtual void         SetNetMsg(MsgHead*);

public:
	bool                 IsActive();

	bool                 IsReqActive();
	void                 SetReqActive(bool bSet);

	bool                 IsZCActive();
	void                 SetZCActive(bool bSet);

	bool                 IsPSDActive();
	void                 SetPSDActive(bool bSet);

	bool                 IsTrainActive();
	void                 SetTrainActive(bool bSet);

	void                 SetZCEVA(IATSStateZCEVA * ptr );
	IATSStateZCEVA *     GetZCEVA();

	void                 SetDock(IATSStateDock * ptr );
	IATSStateDock *      GetDock();

	void                 AddReq(IATSStateReq *);
	void                 ForEachReq(std::function<void(IATSStateReq*)>fn);

	void                 TryZCActive();
	void                 TryPSDActive();
	void                 TryReqActive();
	void                 TryTrainActive();
	bool                 TryCancel();

public:
	ARRAY_REQ            m_aReq;
	IATSStateZCEVA *     m_pZCEVA;
	IATSStateDock *      m_pDock;
public:
	struct INFO;
	INFO *               m_pInfo;
};
