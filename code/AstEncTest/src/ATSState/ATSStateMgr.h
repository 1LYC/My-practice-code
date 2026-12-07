#pragma once

/*
	实现状态管理器
*/
class ATSSTATE_CLASS CATSSStateMgr:public IATSStateMgr
{
public:
	CATSSStateMgr();
	~CATSSStateMgr();
	virtual bool			Init();
	virtual void			Release();
	virtual void			Add(IATSStateObj*);
	virtual int				GetCount(int type=ATSSTATE_OBJ_BASE);
	virtual IATSStateObj *	GetAt(int index,int type=ATSSTATE_OBJ_BASE);
	virtual IATSStateObj *	Find(LPCTSTR name,int type=ATSSTATE_OBJ_BASE);
	virtual IATSStateObj *	FindIf(std::function<bool(IATSStateObj*)>,int type=ATSSTATE_OBJ_BASE);
	virtual void			ForEach(std::function<bool(IATSStateObj*)>,int type=ATSSTATE_OBJ_BASE);
private:
	std::vector<IATSStateObj*>&	GetVct(int type);
	std::map<WStr,IATSStateObj*>&	GetKey(int type);
private:
	//预置类型个数
	enum{MAX_NUM = ATSSTATE_OBJ_END};

	//每种类型保存在单独的vector,提高遍历某种类型的效率，然后索引为0保存了所有类型的对象指针
	std::vector<IATSStateObj*>	m_key_type_vct[MAX_NUM];// 算是二维数组

	//每种类型保存在单独的map，提高按名称查询某种类型的效率，然后索引为0保存了所有不重复的名称，重名问题，后插入将会覆盖
	std::map<WStr,IATSStateObj*> m_key_name_obj[MAX_NUM];// 算是二维数组
	WDECLARESECT(m_cs);
};
