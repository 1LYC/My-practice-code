#pragma once


class ATSSTATE_CLASS IATSStateTrainBits : public IATSStateObj
{
public:
	IATSStateTrainBits(LPCTSTR name,int id,int sid,int lid);
	~IATSStateTrainBits();
	virtual int					GetType();
	virtual void				InitState();
public:
	static void					AddBits(LPCTSTR name,LPCTSTR mark,BYTE bits);
	bool						HasBitsByName(LPCTSTR str);
	bool						HasBitsByMark(LPCTSTR str);
	bool						HasBits(int bits);

	void						SetBitsByName(LPCTSTR str,bool bSet);
	void						SetBitsByMark(LPCTSTR str,bool bSet);
	void						SetBits(int bits,bool bSet);
	bool						GetBits(int bits);

	int							GetCount();
	void						GetAt(int index,std::function<void(LPCTSTR name,LPCTSTR mark,BYTE bits)>);
	void						GetBy(int bits,std::function<void(LPCTSTR name,LPCTSTR mark,BYTE bits)>);
	void						ForEach(std::function<void(int index,LPCTSTR name,LPCTSTR mark,BYTE bits)>);
private:
	struct INFO;
	INFO *						m_pInfo;
};
