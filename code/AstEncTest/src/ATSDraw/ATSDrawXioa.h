#pragma once
#include "ATSDrawObj.h"
#include "ATSDrawBase.h"

// 能安图元基本类
class ATSDRAW_CLASS CATSDrawXioaObj:public IATSDrawObj
{
public:
	CATSDrawXioaObj();
	CATSDrawXioaObj(const CATSDrawXioaObj& src);
	~CATSDrawXioaObj();
public:
	virtual void		SetAttribute(LPCTSTR pstrName,COleVariant varValue);
	virtual int		GetAttributeList(std::vector<ShapeAttribute>&vList);
	virtual ShapeAttribute	GetAttribute(LPCTSTR pstrName);
	virtual void		Serialize(CArchive& ar);
	virtual IATSDrawObj*	Clone();
	virtual IATSDrawObj*	IsPtInObj(const CPoint &pt);
	virtual IATSDrawObj*	IsPtInRegon(const CPoint &pt);
	virtual void		Offset(float x, float y);
	virtual void		SetName(LPCTSTR lpName);
	virtual void		SetPosture(int);
	virtual int		GetPosture();
protected:
	virtual void		UpdateData();
	virtual void		OnAdjust();
	virtual void		SetObjAngle(float);
	virtual float		GetObjAngle();
protected:
	int m_iPosture;
	float m_fObjAngle;
};

//普通指示灯
class ATSDRAW_CLASS CATSDrawXioaIconText:public CATSDrawXioaObj
{
public:
	CATSDrawXioaIconText();
	CATSDrawXioaIconText(const CATSDrawXioaIconText& src);
public:
	virtual void		SetAttribute(LPCTSTR pstrName,COleVariant varValue);
	virtual int		GetAttributeList(std::vector<ShapeAttribute>&vList);
	virtual void		CreateObj();
	virtual void		AdjustObj();
	virtual ShapeAttribute	GetAttribute(LPCTSTR pstrName);
	virtual void		Serialize(CArchive& ar);
	virtual IATSDrawObj*	Clone();
	virtual IATSDrawObj*	IsPtInObj(const CPoint &pt);
	virtual IATSDrawObj*	IsPtInRegon(const CPoint &pt);
	virtual void		SetActive(bool bActive);
	virtual void		SetStateObj(IATSStateObj * ptr);
protected:
	virtual void		OnDrawStyle(CDC *pDC,const CRect& rc);
public:
	void			SetPicName(LPCTSTR pic);
	LPCTSTR			GetPicName();
	void			OnInitMember();
	void			SetRoundRed();
	void			SetRoundGray();
	void			SetRoundYellow();
	void			SetRoundGreen();
	void			SetSquareRed();
	void			SetSquareGray();
	void			SetSquareGreen();
protected:
	std::string		m_pic_name;
	CATSDrawBaseText*	m_pName;
	CATSDrawBasePicture*	m_pIcon;
	CATSDrawBaseCircle*	m_pCircle;// lyc:指示灯圆
	CATSDrawBaseLine*	m_pArrow;// lyc:新增箭头
};

//计数/计数指示灯
class ATSDRAW_CLASS CATSDrawXioaIconTimerCounter:public CATSDrawXioaObj
{
public:
	CATSDrawXioaIconTimerCounter();
	CATSDrawXioaIconTimerCounter(const CATSDrawXioaIconTimerCounter& src);
public:
	virtual void		SetAttribute(LPCTSTR pstrName,COleVariant varValue);
	virtual int		GetAttributeList(std::vector<ShapeAttribute>&vList);
	virtual ShapeAttribute	GetAttribute(LPCTSTR pstrName);
	virtual void		CreateObj();
	virtual void		AdjustObj();
	virtual void		Serialize(CArchive& ar);
	virtual IATSDrawObj*	Clone();
	virtual void		SetActive(bool bActive);
	virtual void		SetStateObj(IATSStateObj * ptr);
public:
	void			SetPicName(LPCTSTR pic);
	LPCTSTR			GetPicName();
	void			OnInitMember();
	void			SetRoundRed();
	void			SetRoundGray();
	void			SetRoundYellow();
	void			SetRoundGreen();
	void			SetSquareRed();
	void			SetSquareGray();
	void			SetSquareGreen();
protected:
	std::string		m_pic_name;
	CATSDrawBaseText*	m_pName;
	CATSDrawBasePicture*	m_pIcon;
	CATSDrawBaseText*	m_pTimer;
	CATSDrawBaseText*	m_pCounter;
};

//文本计时、计数器
class ATSDRAW_CLASS CATSDrawXioaTextCounter:public CATSDrawXioaObj
{
public:
	CATSDrawXioaTextCounter();
	CATSDrawXioaTextCounter(const CATSDrawXioaTextCounter& src);
public:
	virtual void		SetAttribute(LPCTSTR pstrName,COleVariant varValue);
	virtual int		GetAttributeList(std::vector<ShapeAttribute>&vList);
	virtual ShapeAttribute	GetAttribute(LPCTSTR pstrName);
	virtual void		CreateObj();
	virtual void		AdjustObj();
	virtual void		Serialize(CArchive& ar);
	virtual IATSDrawObj*	Clone();
	virtual void		SetActive(bool bActive);
	virtual void		SetStateObj(IATSStateObj * ptr);
public:
	void			OnInitMember();
protected:
	CATSDrawBaseText*	m_pName;
	CATSDrawBaseText*	m_pTimer;
};

//按钮计时器
class ATSDRAW_CLASS CATSDrawXioaIconTimer:public CATSDrawXioaObj
{
public:
	CATSDrawXioaIconTimer();
	CATSDrawXioaIconTimer(const CATSDrawXioaIconTimer& src);
public:
	virtual void		SetAttribute(LPCTSTR pstrName,COleVariant varValue);
	virtual int		GetAttributeList(std::vector<ShapeAttribute>&vList);
	virtual ShapeAttribute	GetAttribute(LPCTSTR pstrName);
	virtual void		CreateObj();
	virtual void		AdjustObj();
	virtual void		Serialize(CArchive& ar);
	virtual IATSDrawObj*	Clone();
	virtual IATSDrawObj*	IsPtInRegon(const CPoint &pt);
	virtual void		SetActive(bool bActive);
	virtual void		SetStateObj(IATSStateObj * ptr);
	virtual void		OnDrawStyle(CDC *pDC,const CRect& rc);
	void			SetPicName(LPCTSTR pic);
	LPCTSTR			GetPicName();
	void			OnInitMember();
	void			SetRoundRed();
	void			SetRoundGray();
	void			SetRoundYellow();
	void			SetRoundGreen();
	void			SetSquareRed();
	void			SetSquareGray();
	void			SetSquareGreen();
protected:
	std::string		m_pic_name;
	CATSDrawBaseText*	m_pName;
	CATSDrawBasePicture*	m_pIcon;
	CATSDrawBaseText*	m_pTimer;
};

//计数器
class ATSDRAW_CLASS CATSDrawXioaIconCounter:public CATSDrawXioaIconTimer
{
public:
	CATSDrawXioaIconCounter();
	CATSDrawXioaIconCounter(const CATSDrawXioaIconCounter& src);
	virtual void		AdjustObj();
	virtual IATSDrawObj*	Clone();
	virtual void		SetActive(bool bActive);
	virtual void		SetStateObj(IATSStateObj * ptr);
};

//电流表
class ATSDRAW_CLASS CATSDrawXioaAmmeter:public CATSDrawXioaObj
{
public:
	CATSDrawXioaAmmeter();
	CATSDrawXioaAmmeter(const CATSDrawXioaAmmeter& src);
public:
	virtual void		SetAttribute(LPCTSTR pstrName,COleVariant varValue);
	virtual int		GetAttributeList(std::vector<ShapeAttribute>&vList);
	virtual ShapeAttribute	GetAttribute(LPCTSTR pstrName);
	virtual void		CreateObj();
	virtual void		AdjustObj();
	virtual void		Serialize(CArchive& ar);
	virtual IATSDrawObj*	Clone();
	virtual void		SetActive(bool bActive);
	virtual void		SetStateObj(IATSStateObj * ptr);

	void			OnDrawBk(CDC *pDC,const CRect& rc);

	void			SetPicName(LPCTSTR pic);
	LPCTSTR			GetPicName();

	std::string		m_pic_name;
	m_value;
};

//GAMA 全区域移动
class ATSDRAW_CLASS CATSDrawXioaGama:public CATSDrawBaseLine
{
public:
	CATSDrawXioaGama();
	CATSDrawXioaGama(const CATSDrawXioaGama& src);
public:
	virtual IATSDrawObj*	Clone();
	virtual void		SetActive(bool);
	virtual void		SetStateObj(IATSStateObj * ptr);

	void			OnDrawBk(CDC *pDC,const CRect& rc);
};

//EVA 区间疏散区域
class ATSDRAW_CLASS CATSDrawXioaEva:public CATSDrawBaseLine
{
public:
	CATSDrawXioaEva();
	CATSDrawXioaEva(const CATSDrawXioaEva& src);
	virtual void		SetActive(bool);
	virtual void		SetStateObj(IATSStateObj * ptr);
	virtual IATSDrawObj*	Clone();
};

//ESA 紧急停车区域
class ATSDRAW_CLASS CATSDrawXioaEsa:public CATSDrawXioaObj
{
public:
	CATSDrawXioaEsa();
	CATSDrawXioaEsa(const CATSDrawXioaEsa& src);
public:
	virtual void		SetAttribute(LPCTSTR pstrName,COleVariant varValue);
	virtual int		GetAttributeList(std::vector<ShapeAttribute>&vList);
	virtual ShapeAttribute	GetAttribute(LPCTSTR pstrName);
	virtual void		CreateObj();
	virtual void		AdjustObj();
	virtual void		Serialize(CArchive& ar);
	void			OnDraw(CDC *pDC,const CRect& rc);
	virtual IATSDrawObj*	Clone();
	virtual void		Offset(float x, float y);
	virtual void		SetActive(bool);
	virtual void		SetStateObj(IATSStateObj * ptr);

	void			OnDrawBk(CDC *pDC,const CRect& rc);
	void			UpdateData();

	void			SetEndWidth(float f);
	void			SetEndHeight(float f);

	m_pLine;
};

//信号机
class ATSDRAW_CLASS CATSDrawXioaSignal:public CATSDrawXioaObj
{
public:
	CATSDrawXioaSignal();
	CATSDrawXioaSignal(const CATSDrawXioaSignal& src);
public:
	virtual void		SetAttribute(LPCTSTR pstrName,COleVariant varValue);
	virtual int		GetAttributeList(std::vector<ShapeAttribute>&vList);
	virtual ShapeAttribute	GetAttribute(LPCTSTR pstrName);
	virtual void		CreateObj();
	virtual void		AdjustObj();
	virtual void		Serialize(CArchive& ar);
	virtual IATSDrawObj*	Clone();
	virtual IATSDrawObj*	IsPtInObj(const CPoint &pt);
	virtual IATSDrawObj*	IsPtInRegon(const CPoint &pt);
	virtual void		Offset(float x,float y);
	virtual void		SetName(LPCTSTR str);
	virtual void		SetActive(bool);
	virtual void		SetPosture(int);
	virtual void		SetStateObj(IATSStateObj *pObj);

	void			OnDrawBk(CDC *pDC,const CRect& rc);
	void			OnDrawStyle(CDC *pDC,const CRect& rc);
	void			UpdateData();
	void			OnAdjust();
protected:
	CATSDrawBaseText* m_pName;// 名称
	CATSDrawBaseCircle* m_pRed;// 第三个灯
	CATSDrawBaseCircle* m_pGreen;// 第一个灯
	CATSDrawBaseCircle* m_pYellow;// 第二个灯

	CATSDrawBaseRectangle* m_pSeat;// 灯座(竖线)
	CATSDrawBaseLine* m_pSeat2;// 灯座(横线)
	CATSDrawBaseTriangle* m_pMode;// 三角形
	CATSDrawBaseText* m_pTime;// 倒计时
	CATSDrawBasePicture* m_pOrder;
	CATSDrawBaseLine* m_pArrow;
	CATSDrawBaseRectangle* m_pX1;
	CATSDrawBaseRectangle* m_pX2;

	// 中间圆的叉
	CATSDrawBaseRectangle* m_pX3;
	CATSDrawBaseRectangle* m_pX4;

	// 最外面圆的叉
	CATSDrawBaseRectangle* m_pX11;
	CATSDrawBaseRectangle* m_pX22;
public:
	void SetLightPos(int num);
	int GetLightPos(){return m_LightPos;}
	void SetLampHolder(bool bSet);
	bool GetLampHolder(){return m_lampHolder;}
	void SetBlockSignal(bool bSet);
	bool GetBlockSignal();
private:
	int m_LightPos;// 灯位
	bool m_lampHolder;// 灯座
	bool m_blockSignal;// 阻挡信号机
};

class CATSDrawXioaTrainWindow;
//道岔
class ATSDRAW_CLASS CATSDrawXioaSwitch:public CATSDrawXioaObj
{
public:
	CATSDrawXioaSwitch();
	CATSDrawXioaSwitch(const CATSDrawXioaSwitch& src);
public:
	virtual void		SetAttribute(LPCTSTR pstrName,COleVariant varValue);
	virtual int		GetAttributeList(std::vector<ShapeAttribute>&vList);
	virtual ShapeAttribute	GetAttribute(LPCTSTR pstrName);
	virtual void		CreateObj();
	virtual void		AdjustObj();
	virtual void		SetActive(bool);
	virtual void		SetPosture(int);
	virtual void		SetStateObj(IATSStateObj *pObj);
protected:
	virtual void		OnDrawBk(CDC *pDC,const CRect& rc);
	virtual void		OnDrawStyle(CDC *pDC,const CRect& rc);
	virtual void		UpdateData();
	virtual void		OnAdjust();
public:
	void			SetSecNum(int n);
	int			GetSecNum();
	LPCTSTR			GetTrackName();
	void			SetTrainWindow(const std::vector<CATSDrawXioaTrainWindow*>&);
	void			GetTrainWindow(std::vector<CATSDrawXioaTrainWindow*>&);
	void			GetTrainWindowCreatePoints(VCT_POINTF &vct);
	void			GetPoints(bool bDW, VCT_POINTF &vct);
	void			UpdateTrain(void*,void*);
private:
	void			OnInitMember();
	void			SetYP(bool bSet,bool bNormal);
private:
	VCT_POINTF m_pts;
	DWORD m_state2;
	int m_sec_num;
	CATSDrawBaseText* m_pSwitch;
	CATSDrawBaseText* m_pTrack;
	CATSDrawBaseCircle * m_pLock;
	std::vector<CATSDrawXioaTrainWindow*> m_vWindow;
	int m_aLimit[12];
	int m_aZY[12];
	bool m_bFS;
	bool m_bYFW;
	bool m_bITC;
	bool bRepair;
	std::vector<CATSDrawBaseRectangle*> m_vGreenRec;// lyc新增绿色框框
public:
	void			HideGreeen();
	// 补丁: 生成一个绿色框框
	void			RepairGreenRectangle();
	void			RepairGreenRectangle2();
	void			CreateGreenRectangle();
	void			GetAdsorbPort(VCT_POINT &vct);
	void			SetGreenShow(bool bShow);
};
//车次窗
class ATSDRAW_CLASS CATSDrawXioaTrainWindow:public CATSDrawXioaObj
{
public:
	CATSDrawXioaTrainWindow();
	CATSDrawXioaTrainWindow(const CATSDrawXioaTrainWindow& src);
public:
	virtual void		SetAttribute(LPCTSTR pstrName,COleVariant varValue);
	virtual int		GetAttributeList(std::vector<ShapeAttribute>&vList);
	virtual ShapeAttribute	GetAttribute(LPCTSTR pstrName);
	virtual void		CreateObj();
	virtual void		AdjustObj();
	virtual void		Serialize(CArchive& ar);
	virtual IATSDrawObj*	Clone();
	virtual void		OnDrawBk(CDC *pDC,const CRect& rc);
	virtual IATSDrawObj*	IsPtInObj(const CPoint &pt);
	virtual IATSDrawObj*	IsPtInRegon(const CPoint &pt);
	virtual void		Offset(float x,float y);
	virtual void		SetName(LPCTSTR lpName);
	virtual void		SetStateObj(IATSStateObj * ptr);
	virtual void		SetActive(bool bAct);
public:
	virtual void		OnAdjust();
	virtual void		OnDrawStyle(CDC *pDC,const CRect& rc);
public:
	void			SetNumber(LPCTSTR str);
	LPCTSTR			GetNumber();
	void			SetPvidShow(bool);
	void			SetILOCK(bool);
	void			SetFontSize(float size);
	void			SetGreenRec(bool _bSet);// 设置车次窗最外面的那个绿色框+列车
	void			SetGreenShow(bool _bSet);// 设置车次窗最外面的那个绿色框
	LPCTSTR			GetPvidXioa();
private:
	void			OnInitMember();
	void			Test();
	void			AddPatch();
private:
	CATSDrawBaseText * m_pNumber;
	CATSDrawBaseText * m_pLSpeed;// 左限速文字
	CATSDrawBaseText * m_pRSpeed;// 右限速文字
	CATSDrawBaseText * m_pHold;
	CATSDrawBaseText * m_pSkip;
	CATSDrawBaseText * m_pDoor;
	CATSDrawBaseText * m_pWarn;
	CATSDrawBaseText * m_pClear;
	CATSDrawBaseText * m_pFAM;
	CATSDrawBaseText * m_pCross;//跨线"k"
	CATSDrawBaseText * m_pDcid;// 目的地号(有用)
	CATSDrawBaseText * m_pTid;// 表号
	CATSDrawBaseText * m_pTrip;// 服务号
	CATSDrawBaseText * m_pLSim;// 左模拟器文字
	CATSDrawBaseText * m_pRSim;// 右模拟器文字

	// lyc: 新增
	CATSDrawBaseText * m_pTextFlag;// 标记重点车
	CATSDrawBasePicture * m_pPicInline;// 联挂解编状态

	CATSDrawBaseText * m_pTextE;// 红色-列车紧急制动
	CATSDrawBaseText * m_pTextH;// 黄色-列车扣车状态
	CATSDrawBaseText * m_pTextS;// 蓝色-列车跳停状态
	CATSDrawBaseText * m_pTextD;// 黄色-车门未关闭，粉色-车门有隔离
	CATSDrawBaseText * m_pTextA;// 红色-列车有报警信息
	CATSDrawBaseText * m_pTextC;// 橙色-列车清客状态
	CATSDrawBaseText * m_pTextJ;// 棕色-列车跳跃状态
	CATSDrawBaseText * m_pTextF;// 灰色-列车非FAM模式
	CATSDrawBaseText * m_pTextZ;// 紫色-列车制动重故障

	CATSDrawBasePicture * m_pPicFire;// 车辆火警报警
	CATSDrawBasePicture * m_pPicRain;// 雨雪模式

	// 左右2个三角
	CATSDrawBaseTriangle* m_pL;// 左三角
	CATSDrawBaseTriangle* m_pR;// 右三角

	CATSDrawBaseRectangle* m_greenRec;//绿色矩形最外面那个
	CATSDrawBaseText * m_pDir;// 上下行
	CATSDrawBaseText * m_pNum;// 车组号

	bool		b_controlGreenShow;// 决定是否显示最外面绿色框
public:
	void		ShowNumber();
	void		SetInitTrack(WStr& str);
	void		GetInitTrack(WStr& str);
	CATSDrawBaseRectangle* GetGreenRec(){return m_greenRec;}
	WStr		m_initTrack;
};

//虚拟站台
class ATSDRAW_CLASS CATSDrawXioaVirDock:public CATSDrawXioaObj
{
public:
	virtual void		OnAdjust();
	virtual void		Serialize(CArchive& ar);
	virtual IATSDrawObj*	Clone();
	virtual IATSDrawObj*	IsPtInObj(const CPoint &pt);
	virtual IATSDrawObj*	IsPtInRegon(const CPoint &pt);
	virtual void		Offset(float x, float y);
	virtual void		SetActive(bool bActive);
	virtual void		SetPosture(int);
	virtual void		SetStateObj(IATSStateObj * ptr);
	void			OnDrawBk(CDC *pDC,const CRect& rc);
	void			OnAdjust();
	void			OnInitMember();
protected:
	CATSDrawBaseText* m_pBody;
	CATSDrawBaseText* m_pStop;
	CATSDrawBaseText* m_pRest;
	CATSDrawBaseText* m_pWake;
};

//轨道2+2*n
class ATSDRAW_CLASS CATSDrawXioaTrack:public CATSDrawXioaObj
{
public:
	CATSDrawXioaTrack();
	CATSDrawXioaTrack(const CATSDrawXioaTrack& src);
public:
	virtual void		SetAttribute(LPCTSTR pstrName,COleVariant varValue);
	virtual int		GetAttributeList(std::vector<ShapeAttribute>&vList);
	virtual ShapeAttribute	GetAttribute(LPCTSTR pstrName);
	virtual void		CreateObj();
	virtual void		AdjustObj();
	virtual void		Serialize(CArchive& ar);
	virtual IATSDrawObj*	Clone();
	virtual IATSDrawObj*	IsPtInObj(const CPoint &pt);
	virtual IATSDrawObj*	IsPtInRegon(const CPoint &pt);
	void			OnDraw(CDC *pDC,const CRect& rc);
	virtual void		Offset(float x,float y);
	virtual void		SetActive(bool);
	virtual void		SetStateObj(IATSStateObj * ptr);
	void			SetSecNum(int n);
	int			GetSecNum();
	void			SetSecLen(float f);
	void			SetAverage(bool fixed);
	void			SetMoveSelf(bool b);
	void			GetEverySecMidPoint(VCT_POINTF &vct);
	void			SetTrainWindow(const std::vector<CATSDrawXioaTrainWindow*>&vct);
	void			GetTrainWindow(std::vector<CATSDrawXioaTrainWindow*>&vct);
	void			GetTrainWindowCreatePoints(VCT_POINTF &vct);
	void			GetPoints(int index, VCT_POINTF &vct);
	void			UpdateTrain(void*,void*);
protected:
	virtual void		OnDrawBk(CDC *pDC,const CRect& rc);
	virtual void		OnDrawStyle(CDC *pDC,const CRect& rc);
	virtual void		UpdateData();
protected:
	void			OnAdjust();
	void			SetYP(bool bSet,bool bNormal);
	void			OnInitMember();
protected:
	CATSDrawBaseText* m_pName;
	VCT_POINTF m_pts;
	int m_sec_num;// 段个数
	float m_sec_len;// 段长度
	bool m_sep_show;// 实现显示虚拟段
	bool m_mov_self;
	std::vector<CATSDrawXioaTrainWindow*> m_vWindow;
	int m_aLimit[26];// 这个可以画图轨道上的线段-lyc:从12修改为32
	int m_aZY[26];// 占用-lyc:从12修改为32
	bool m_bITC;

	// lyc: 新增白色倒计时
	int m_posture;
	CATSDrawBaseText* m_pTime;// 倒计时
	std::vector<CATSDrawBaseText*>m_pNameLogic;// 逻辑区段名字
	int m_pSlash;

	std::vector<CATSDrawBaseRectangle*> m_vGreenRec;// lyc新增绿色框框
	bool bRepair;
public:
	void			SetPSlash(int val);
	virtual void		GetAdsorbPort(VCT_POINT &vct);
	void			SetLogicName(CString pstrName);
	void			OnCreateWrap();
	void			SetLogicNameShow(bool bSet);
	bool			GetLogicNameShow();
	void			HideGreeen();
	void			SetPosture(int val);
	void			SetGreenShow(bool bShow);
	void			CreateGreenRectangle();
	void			RepairGreenRectangle();
	void			RepairGreenRectangle2();
};

//绝缘节
class ATSDRAW_CLASS CATSDrawXioaJYJ:public CATSDrawXioaObj
{
public:
	CATSDrawXioaJYJ();
	CATSDrawXioaJYJ(const CATSDrawXioaJYJ& src);
public:
	virtual void		SetAttribute(LPCTSTR pstrName,COleVariant varValue);
	virtual int		GetAttributeList(std::vector<ShapeAttribute>&vList);
	virtual ShapeAttribute	GetAttribute(LPCTSTR pstrName);
	virtual void		CreateObj();
	virtual void		AdjustObj();
	virtual void		Serialize(CArchive& ar);
	virtual IATSDrawObj*	Clone();
	virtual IATSDrawObj*	IsPtInObj(const CPoint &pt);
	virtual void		Offset(float x,float y);
	virtual void		SetName(LPCTSTR lpName);
public:
	virtual void		GetAdsorbPort(VCT_POINT &vct);
	virtual bool		GetAdsorbPort(const CPoint &pt,CPoint &ptOut);
};

//线路终点
class ATSDRAW_CLASS CATSDrawXioaEnd:public CATSDrawXioaObj
{
public:
	CATSDrawXioaEnd();
	CATSDrawXioaEnd(const CATSDrawXioaEnd& src);
public:
	virtual void		SetAttribute(LPCTSTR pstrName,COleVariant varValue);
	virtual int		GetAttributeList(std::vector<ShapeAttribute>&vList);
	virtual ShapeAttribute	GetAttribute(LPCTSTR pstrName);
	virtual void		CreateObj();
	virtual void		AdjustObj();
	virtual void		Serialize(CArchive& ar);
	virtual IATSDrawObj*	Clone();
	virtual IATSDrawObj*	IsPtInObj(const CPoint &pt);
	virtual void		Offset(float x,float y);
	virtual void		SetPosture(int);
	virtual void		SetActive(bool bAct);
	virtual void		SetStateObj(IATSStateObj * ptr);
protected:
	virtual void		OnDrawBk(CDC *pDC,const CRect& rc);
public:
	void			SetScale(float);
protected:
	float			m_scale;
};

//站台
class ATSDRAW_CLASS CATSDrawXioaDock:public CATSDrawXioaObj
{
public:
	CATSDrawXioaDock();
	CATSDrawXioaDock(const CATSDrawXioaDock& src);
public:
	virtual void		CreateObj();
	virtual void		AdjustObj();
	virtual void		Serialize(CArchive& ar);
	virtual IATSDrawObj*	Clone();
	virtual IATSDrawObj*	IsPtInObj(const CPoint &pt);
	virtual IATSDrawObj*	IsPtInRegon(const CPoint &pt);
	virtual void		Offset(float x, float y);
	virtual void		SetActive(bool bActive);
	virtual void		SetPosture(int);
	virtual void		SetStateObj(IATSStateObj * ptr);
protected:
	virtual void		OnDrawBk(CDC *pDC,const CRect& rc);
	virtual void		OnDrawStyle(CDC *pDC,const CRect& rc);
	virtual void		UpdateData();
	virtual void		OnAdjust();
private:
	void			OnInitMember();
private:
	VCT_POINTF m_pts;// 站台的点
	DWORD m_color;
	CATSDrawBasePicture * m_pRest;
	CATSDrawBaseText * m_pAHL;
	CATSDrawBaseText * m_pTime;
	CATSDrawBasePicture * m_pDoor;
	CATSDrawBaseSquare * m_pEbs;
	CATSDrawBasePicture * m_pSnow;
	CATSDrawBasePicture * m_pWake;
protected:
	CATSDrawBaseText * m_pAHR;
	CATSDrawBaseText * m_pHold;
	CATSDrawBaseText * m_pSkip;
	CATSDrawBasePicture * m_pStop;
	CATSDrawBaseText * m_pClear;
	CATSDrawBasePicture * m_pLevel;

	// lyc:新增
	CATSDrawBaseCircle* m_pCircle;// 圆圈
	CATSDrawBaseText * m_pCircleText;// 圆圈旁的文字
	CATSDrawBaseText * m_pH;// 扣车
	CATSDrawBaseText * m_pStopTime;// 扣车时间
	CATSDrawBaseText * m_pSetLevel;// 运行等级(黄色的3)
};

//折返1
class ATSDRAW_CLASS CATSDrawXioaCycle1:public CATSDrawXioaObj
{
public:
	CATSDrawXioaCycle1();
	CATSDrawXioaCycle1(const CATSDrawXioaCycle1& src);
public:
	virtual void		SetAttribute(LPCTSTR pstrName,COleVariant varValue);
	virtual int		GetAttributeList(std::vector<ShapeAttribute>&vList);
	virtual ShapeAttribute	GetAttribute(LPCTSTR pstrName);
	virtual void		CreateObj();
	virtual void		AdjustObj();
	virtual void		Serialize(CArchive& ar);
	virtual IATSDrawObj*	Clone();
	virtual IATSDrawObj*	IsPtInObj(const CPoint &pt);
	virtual IATSDrawObj*	IsPtInRegon(const CPoint &pt);
	virtual void		Offset(float x,float y);
	virtual void		SetPosture(int);
	virtual void		SetActive(bool bActive);
	virtual void		SetStateObj(IATSStateObj * ptr);
	void			OnDrawBk(CDC *pDC,const CRect& rc);
	void			UpdateData();
	void			OnAdjust();
	void			SetOpen(bool set);
protected:
	VCT_POINTF m_pts;
	bool m_bOpen;
};

//折返2
class ATSDRAW_CLASS CATSDrawXioaCycle2:public CATSDrawXioaObj
{
public:
	CATSDrawXioaCycle2();
	CATSDrawXioaCycle2(const CATSDrawXioaCycle2& src);
public:
	virtual void		SetAttribute(LPCTSTR pstrName,COleVariant varValue);
	virtual int		GetAttributeList(std::vector<ShapeAttribute>&vList);
	virtual ShapeAttribute	GetAttribute(LPCTSTR pstrName);
	virtual void		CreateObj();
	virtual void		AdjustObj();
	virtual void		Serialize(CArchive& ar);
	virtual IATSDrawObj*	Clone();
	virtual IATSDrawObj*	IsPtInObj(const CPoint &pt);
	virtual IATSDrawObj*	IsPtInRegon(const CPoint &pt);
	virtual void		Offset(float x,float y);
	virtual void		SetPosture(int);
	virtual void		SetActive(bool bActive);
	virtual void		SetStateObj(IATSStateObj * ptr);
	void			OnDrawBk(CDC *pDC,const CRect& rc);
	void			UpdateData();
	void			OnAdjust();
	void			SetOpen(bool set);
protected:
	VCT_POINTF m_pts;
	bool m_bOpen;
};

//折返3
class ATSDRAW_CLASS CATSDrawXioaCycle3:public CATSDrawXioaObj
{
public:
	virtual void		OnDrawBk(CDC *pDC,const CRect& rc);
	void			UpdateData();
	void			OnAdjust();
	void			SetOpen(bool set);
protected:
	VCT_POINTF m_pts;
	bool m_bOpen;
};

//折返4
class ATSDRAW_CLASS CATSDrawXioaCycle4:public CATSDrawXioaObj
{
public:
	CATSDrawXioaCycle4();
	CATSDrawXioaCycle4(const CATSDrawXioaCycle4& src);
public:
	virtual void		SetAttribute(LPCTSTR pstrName,COleVariant varValue);
	virtual int		GetAttributeList(std::vector<ShapeAttribute>&vList);
	virtual ShapeAttribute	GetAttribute(LPCTSTR pstrName);
	virtual void		CreateObj();
	virtual void		AdjustObj();
	virtual void		Serialize(CArchive& ar);
	virtual IATSDrawObj*	Clone();
	virtual IATSDrawObj*	IsPtInObj(const CPoint &pt);
	virtual IATSDrawObj*	IsPtInRegon(const CPoint &pt);
	virtual void		Offset(float x,float y);
	virtual void		SetPosture(int);
	virtual void		SetActive(bool bActive);
	virtual void		SetStateObj(IATSStateObj * ptr);
	void			OnDrawBk(CDC *pDC,const CRect& rc);
	void			UpdateData();
	void			OnAdjust();
	void			SetOpen(bool set);
protected:
	VCT_POINTF m_pts;
	bool m_bOpen;
};

//ATC
class ATSDRAW_CLASS CATSDrawXioaATC:public CATSDrawXioaObj
{
public:
	CATSDrawXioaATC();
	CATSDrawXioaATC(const CATSDrawXioaATC& src);
public:
	virtual void		SetAttribute(LPCTSTR pstrName,COleVariant varValue);
	virtual int		GetAttributeList(std::vector<ShapeAttribute>&vList);
	virtual ShapeAttribute	GetAttribute(LPCTSTR pstrName);
	virtual IATSDrawObj*	Clone();
	virtual IATSDrawObj*	IsPtInObj(const CPoint &pt);
	virtual IATSDrawObj*	IsPtInRegon(const CPoint &pt);
	virtual void		Offset(float x, float y);
	virtual void		SetName(LPCTSTR str);
	virtual void		SetActive(bool bActive);
	virtual void		SetStateObj(IATSStateObj * ptr);
protected:
	virtual void		OnDrawBk(CDC *pDC,const CRect& rc);
	virtual void		OnAdjust();
private:
	void			OnInitMember();
private:
	CATSDrawBaseText*	m_pName;
	CATSDrawBaseText*	m_pTime;
	CATSDrawBaseText*	m_pMode;
};

class IATSStateMgr;
class IATSStateTrain;
class IATSStateLogicTrack;
typedef std::function<float(IATSStateLogicTrack*,int vir)> FnGetVirLen;//设置获取虚拟区段的长度钩子

//列车
class ATSDRAW_CLASS CATSDrawXioaTrain:public IATSDrawObj
{
public:
	CATSDrawXioaTrain();
	CATSDrawXioaTrain(const CATSDrawXioaTrain& src);
	~CATSDrawXioaTrain();
public:
	virtual IATSDrawObj*	Clone();
protected:
	virtual BOOL		OnDraw(CDC *pDC,const CRect& rc);
public:
	void			Proc(IATSStateMgr * pMgr,IATSDrawMgr*pDraw,IATSStateTrain*,FnGetVirLen);
private:
	void			OnInit(IATSStateTrain*);
	void			OnSet(float len1,float len2);
	void			OnAdd(IATSStateLogicTrack*pTrack);
private:
	struct INFO;
	INFO * m_pInfo;
};
