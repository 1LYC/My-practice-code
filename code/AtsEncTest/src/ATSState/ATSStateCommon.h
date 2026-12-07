#pragma once

// 参数结构体
struct stCommonItem
{
	CString		Name;
	SHORT	* ID;
	SHORT	* Type;
	SHORT	* Min;
	SHORT	* Max;
	SHORT	* Cur;
	DWORD		tag;
};
/*
	公共参数
*/
class ATSSTATE_CLASS IATSStateCommon : public IATSStateObj
{
public:
	IATSStateCommon(LPCTSTR name,int id,int sid,int lid);
	~IATSStateCommon();
	virtual int			GetType();
	virtual void		InitState();
	virtual void		SetNetMsg(MsgHead*);
public:
	//type=1:公共参数;type=:补偿参数;type=3:个别参数
	void				AddParam(int type,int id,LPCTSTR name,int Min,int Max,int Cur);
	void				ForEachParam(std::function<void(stCommonItem*)>);
	stCommonItem *		FindIfParam(std::function<bool(stCommonItem*)>);
	stCommonItem *		GetItem(LPCTSTR name);
	stCommonItem *		GetItem(int type,int id);
	int					GetMaxTrainCount(int station,int way);
private:
	struct INFO;
	INFO *				m_pInfo;
	std::vector<stCommonItem*>	m_items;
};
