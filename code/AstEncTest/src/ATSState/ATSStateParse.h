#pragma once

#include "..\utils\ats\ATSExcel.h"

class CWXml;

////////////////////////////////////////////////////////////////////////////////
//联锁表
SET_EXCEL_SHEET_INFO(DB_Section,6,3,_T("区段表"));
SET_EXCEL_SHEET_INFO(DB_Route,7,4,_T("进路表"));
SET_EXCEL_SHEET_INFO(DB_Cycle,8,3,_T("自动折返"));
SET_EXCEL_SHEET_INFO(DB_Approach,9,4,_T("接近区段"));
SET_EXCEL_SHEET_INFO(DB_Switch,10,3,_T("道岔"));
SET_EXCEL_SHEET_INFO(DB_TD,11,4,_T("运行方向"));
SET_EXCEL_SHEET_INFO(DB_Overlap,12,4,_T("延续防护进路"));
SET_EXCEL_SHEET_INFO(DB_ESB,13,3,_T("紧急关闭按钮"));
SET_EXCEL_SHEET_INFO(DB_PSD,14,3,_T(" 站台门"));
SET_EXCEL_SHEET_INFO(DB_FD,15,3,_T(" 防淹门"));
SET_EXCEL_SHEET_INFO(DB_PARAM,16,3,_T(" 时间参数"));
SET_EXCEL_SHEET_INFO(DB_SPK,17,3,_T(" 工作人员保护开关"));

//单站联锁表
class ILockExcelInfo: public IATSExcel
{
public:
	ILockExcelInfo(int lid=0);
	virtual void Serialize(CArchive&ar);
	int GetLid();
private:
	int m_lid;
};

// 解析-联锁表
class CATSStateParseILock
{
public:
	CATSStateParseILock();
	~CATSStateParseILock();
	void Serialize(CArchive&ar);
	void LoadExcel(LPCTSTR file,int lid);
	void Input(void * data,int size);
	void Output(std::function<void(void*data,int)>);
	void ForEach(std::function<void(ILockExcelInfo*)>fn);
	LPCTSTR GDtoDC(LPCTSTR gd);
	LPCTSTR DCtoGD(LPCTSTR dc);
private:
	ILockExcelInfo * Create(int lid);
	std::vector<ILockExcelInfo*> m_vItem;
};

////////////////////////////////////////////////////////////////////////////////
// 注册sheet表

//SET_EXCEL_SHEET_INFO(DB_RouteXioa,6,4,_T("进路表(降级)"));
//SET_EXCEL_SHEET_INFO(DB_RouteXioa_CBTC,7,4,_T("进路表(CBTC)"));
//SET_EXCEL_SHEET_INFO(DB_GuideRouteXioa,8,4,_T("引导进路表"));
//SET_EXCEL_SHEET_INFO(DB_AutoReturnRouteXioa,9,3,_T("自动折返进路"));

SET_EXCEL_SHEET_INFO(DB_RouteXioa,4,3,_T("降级模式联锁表"));
SET_EXCEL_SHEET_INFO(DB_RouteXioa_CBTC,3,3,_T("CBTC联锁表"));
SET_EXCEL_SHEET_INFO(DB_GuideRouteXioa,5,3,_T("引导进路表"));
SET_EXCEL_SHEET_INFO(DB_AutoReturnRouteXioa,6,2,_T("自动折返进路表"));


//单站联锁表-xioa
class ILockExcelInfoXioa: public IATSExcel
{
public:
	ILockExcelInfoXioa(int lid=0);
	virtual void Serialize(CArchive&ar);
	int GetLid();
private:
	int m_lid;
};

// 解析-联锁表-xioa
class CATSStateParseILockXioa
{
public:
	CATSStateParseILockXioa();
	~CATSStateParseILockXioa();
	void Serialize(CArchive&ar);
	void LoadExcel(LPCTSTR file,int lid);
	void Input(void * data,int size);
	void Output(std::function<void(void*data,int)>);
	void ForEach(std::function<void(ILockExcelInfoXioa*)>fn);
	LPCTSTR GDtoDC(LPCTSTR gd);
	LPCTSTR DCtoGD(LPCTSTR dc);
private:
	ILockExcelInfoXioa * Create(int lid);
	std::vector<ILockExcelInfoXioa*> m_vItem;
};


////////////////////////////////////////////////////////////////////////////////
//其他
SET_EXCEL_SHEET_INFO(DB_EXCEL_STATION,1,2,_T(""));
SET_EXCEL_SHEET_INFO(DB_EXCEL_DCID,2,2,_T(""));
SET_EXCEL_SHEET_INFO(DB_EXCEL_GAMA,3,2,_T(""));
SET_EXCEL_SHEET_INFO(DB_EXCEL_SPKS,4,2,_T(""));
SET_EXCEL_SHEET_INFO(DB_EXCEL_EVA,5,2,_T(""));
SET_EXCEL_SHEET_INFO(DB_EXCEL_YDQ,6,2,_T(""));
SET_EXCEL_SHEET_INFO(DB_EXCEL_GLB,7,2,_T(""));
SET_EXCEL_SHEET_INFO(DB_EXCEL_JCW,8,2,_T(""));
SET_EXCEL_SHEET_INFO(DB_EXCEL_ALARM,9,2,_T(""));

// 其他Excel信息
class OtherExcelInfo: public IATSExcel
{
public:
	OtherExcelInfo();
};

// 解析-其他Excel信息
class CATSStateParseOther
{
public:
	void Serialize(CArchive&ar);
	void LoadExcel(LPCTSTR filename=_T(""));
	void Input(void * data,int size);
	void Output(std::function<void(void*data,int)>);
	OtherExcelInfo * GetInfo();
private:
	OtherExcelInfo m_info;
};

// 计划读写
class CATSPlanWR;

// 解析-计划读写
class CATSStateParsePlan
{
public:
	CATSStateParsePlan();
	~CATSStateParsePlan();
	void Serialize(CArchive&ar);
	void LoadExcel(LPCTSTR excel=_T(""));
	void Input(void * data,int size,std::function<void(DB_TTL*)>);
	void Output(std::function<void(void*data,int)>);
	void SaveTable(LPCTSTR table);
	void Clear();
	void SortNo();
private:
	void ReadExcel(void* h, int sheet_index,int way);
	CATSPlanWR * m_wr;
};

////////////////////////////////////////////////////////////////////////////////
//解析管理
class CATSStateParse
{
public:
	CATSStateParse();
	~CATSStateParse();
	bool Init();
	LPCTSTR GDtoDC(LPCTSTR gd);
	LPCTSTR DCtoGD(LPCTSTR dc);
	LPCTSTR DCtoGD_Xioa(LPCTSTR dc);
private:
	bool Parse();
	void ReadStation(CWXml &xml);
	void CompleteStation(); // 解析ats_config.xml中的车站，并创建对应状态
	void CompleteSwitch();// 道岔
	void CompleteTrack();// 轨道
	void CompleteRoute();// 进路
	void CompleteDcid();// 目的地
	void CompleteDock();// 站台
	void CompletePsd();// 屏蔽门
	void CompleteTurnback();
	void CompleteGLB();// 公里标
	void CompleteGlobal();// 全局类，关联其他对象
	void CompleteTrain();
	void CompleteHost();
	void CompleteLimit();// 临时限速
	void CompleteZCEVA();
	void CompleteSystem();
	void CompleteConfig();// ats_config.xml中的其他配置
	void CompleteParam();// 公共参数?
	void CompleteLogin();// 数据库中拿用户信息
	void CompleteOverlap(); // 保护进路基础对象(同一条进路)
	void CompleteSingal();// 排列进路
	void ExportToMysql();// 保存警告信息到数据库中
private:
	CATSStateParseOther m_other;
	CATSStateParseILock m_ilock;
};


////////////////////////////////////////////////////////////////////////////////
//解析管理-雄安
class CATSStateParseXioa
{
public:
	CATSStateParseXioa();
	~CATSStateParseXioa();
	bool Init();
	LPCTSTR GDtoDC(LPCTSTR gd);
	LPCTSTR DCtoGD(LPCTSTR dc);
private:
	bool Parse();
	void CompleteStation(); // 解析ats_config.xml中的车站，并创建对应状态
	void ReadStation(CWXml &xml);
	void CompleteOverlap(); // 保护进路基础对象(同一条进路)
	void CompleteGlobal();// 全局类，关联其他对象
	void CompleteLogin();// 数据库中拿用户信息
	void CompleteLimit();// 记录临时限速对象
	void CompleteConfig();
	void CompleteRoute();
private:
	// CATSStateParseOther m_other;
	CATSStateParseILockXioa m_ilockXioa;
};
