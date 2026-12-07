#pragma once

// ATS系统配置管理类
class ATSVIEW_CLASS CATSConfiguration
{
public:
	void Create();
	void Create2();
	void CreateAtsMap(LPCTSTR path);
	void CreateAtsILock(LPCTSTR file);

	void CreateAtsPlan(LPCTSTR name,LPCTSTR file);
	void SavePlan(LPCTSTR table);
	void Parse();
	void CreateScene(LPCTSTR filepath,std::function<void(const Json::Value &js)>);
	void CreateAtsPlanSMBC();

	void Trace();

	// lyc:新增
	void CreateAtsILockXioa(LPCTSTR path);
};
