#include "stdafx.h"
#include "ATSStateParse.h"
#include "..\utils\ats\ATSFile.h"
#include "..\utils\ats\ATSExcel.h"

static CATSStateParse * s_ptr = nullptr;
IATSStateDcid* LoadDcid(LPCTSTR Dcid);
IATSStateStation* LoadStation(DB_Station* pDB);
IATSStateRoute * LoadRoute(LPCTSTR lpName);
IATSStateSwitch* LoadSwitch(LPCTSTR lpName);
IATSStateTrack* LoadTrack(LPCTSTR lpName);
IATSStateTrack* LoadTrackXioa(LPCTSTR lpName);
IATSStateDock* LoadDock(LPCTSTR lpName);
IATSStateDock* LoadVirtualDock(LPCTSTR lpName,int way, LPCTSTR type,LPCTSTR label);
IATSStateSPK* LoadSPK(LPCTSTR lpName);
IATSStateSPK* LoadSPKXioa(LPCTSTR lpName);


IATSStateZC* LoadZC(LPCTSTR lpName);
IATSStateFD* LoadFD(LPCTSTR lpName);
IATSStateSignal* LoadSignal(LPCTSTR lpName);
IATSStateApproach*LoadApproach(LPCTSTR lpName);
IATSStateLogicTrack* LoadLogicTrack(LPCTSTR lpName,bool bDW);
IATSStateLogicTrack* LoadLogicTrack(IATSStateTrack * pTrack,bool bDW);
IATSStateProtectTrack*LoadProtectTrack(LPCTSTR lpName);
IATSStateProtectSwitch*LoadProtectSwitch(LPCTSTR lpName);
IATSStateCycle*LoadCycle(LPCTSTR lpName);

void LoadXml1Dcid(CwXml &xml,std::function<void(LPCTSTR Track,LPCTSTR Dcid,LPCTSTR Type)>

// lyc: 新增
IATSStateProtectSwitch* LoadProtectSwitchXioa(LPCTSTR lpName);
IATSStateRoute * LoadRouteXioa(LPCTSTR lpName);
IATSStateSignal* LoadSignalXioa(LPCTSTR lpName);
IATSStateProtectSingalRoute*LoadProtectSignalRoute(LPCTSTR lpName);
IATSStateDock* LoadDockXioa(LPCTSTR lpName);
IATSStateProtectTrack*LoadProtectTrackXioa(LPCTSTR lpName);
IATSStateSignalConflict* LoadSignalConflict(LPCTSTR lpName);

IATSStateLogicTrack* LoadLogicTrackXioa(LPCTSTR na,bool bDW);
IATSStateLogicTrack* LoadLogicTrackXioa(IATSStateTrack * pTrack,bool bDW);
IATSStateSwitch* LoadSwitchXioa(LPCTSTR lpName);
void Parse_ConflictingSignalXioa(IATSStateRoute::SIGNAL_CLEAR& sclr,LPCTSTR lpstr);
void Parse_SwitchXioa(LPCTSTR lpName);

void SeparateAndCombine(WStr& trackName,WStr& str1,WStr& str2)
{
	// 组合
	WStrVct vct2;
	WSeparate(_T('_'),trackName.c_str(),vct2);// 7-11DG XA
	if(vct2.size() != 2){
		return;// 原始数据有问题
	}

	WStrVct vct3;
	WSeparate(_T('-'),vct2[0].c_str(),vct3);// 7 11DG

	WStr Str_0 = vct3[0];// 7

	int n = 2;
	std::string res;
	if (vct3[1].size() > n){
		res = vct3[1].substr(vct3[1].size() - n, n);
		vct3[1].pop_back();
		vct3[1].pop_back();
	}
	else
		res = vct3[1]; // 字符串长度不足时取全部

	WStr Str_1 = vct3[1];// 11
	WStr Str_2 = res;// DG
	WStr Str_3 = vct2[1];// XA

	str1 = Str_0 + Str_2 + "_" + Str_3;
	str2 = Str_1 + Str_2 + "_" + Str_3;
}

// 格式7-11DG_XA
void SeparateAndCombineXioa(WStr& trackName,WStrVct& trackNameArr)
{
	if(_tcscmp(trackName.c_str(),_T("7-11DG_XA")) == 0){
		int a = 0;
	}

	// 组合
	WStrVct vct2;
	WSeparate(_T('_'),trackName.c_str(),vct2);// 7-11DG XA
	if(vct2.size() != 2){
		return;// 原始数据有问题
	}

	WStrVct vct3;
	WSeparate(_T('-'),vct2[0].c_str(),vct3);// 7 11DG

	int n = 2;
	std::string res;
	if (vct3[1].size() > n){
		res = vct3[1].substr(vct3[1].size() - n, n);
		vct3[1].pop_back();
		vct3[1].pop_back();
	}
	else
		res = vct3[1]; // 字符串长度不足时取全部
	int tbegin = _ttoi(vct3[0].c_str());// 7
	int tend = _ttoi(vct3[1].c_str());// 11

	while(tbegin <= tend){
		WStr str;
		str+= WToStr(tbegin);
		str+= res;
		str+= "_";
		str+=vct2[1];
		int a = 0;
		trackNameArr.push_back(str);
		tbegin+=2;
	}
}

void InitConflictSignal(IATSStateSignalConflict* pInfo,LPCTSTR StrName2){// 解析
	// 带条件的敌对信号机
	if(_tcscmp(StrName2,_T("<7_XA,9_XA>F5_XA")) == 0){
		int a = 0;
	}
	CString StrName(StrName2);

	if (-1 != StrName.Find(_T(">")) && -1 != StrName.Find(_T("<"))){
		// 需要<7_XA,9_XA>
		int m = StrName.Find(">");
		WStr strTemp1 = StrName.Left(m + 1);
		auto strTemp2 = StrName.Right(StrName.GetLength() - m-1);
		WReplace(strTemp1,_T(","),_T("*"));// 处理格式

		// 需要F5_XA
		pInfo->pProtectArray.push_back(LoadProtectSwitchXioa(strTemp1.c_str()));
		pInfo->pSignal = LoadSignalXioa(strTemp2);
	}
	else// 不带条件
		pInfo->pSignal = LoadSignalXioa(StrName);
	}
}

// 修复原始数据问题
void RepareDB_RouteXioa(DB_RouteXioa* pDB)
{
	auto fn_修复进路名=[&](WStr&str)
	{
		WSpan(str,_T(" "));// 去掉空格
	};

	fn_修复进路名(pDB->Route_Name);

}

void RepareDB_RouteXioa_CBTC(DB_RouteXioa_CBTC* pDB)
{
	auto fn_修复进路名=[&](WStr&str)
	{
		WSpan(str,_T(" "));// 去掉空格
	};

	fn_修复进路名(pDB->Route_Name);



}

void RepareDB_AutoReturnRouteXioa(DB_AutoReturnRouteXioa* pDB)
{
	//F3_XAHZL至Z3_XAHZLF1_XAHZL至SC2_XAHZL
	auto fn_修复进路名 = [&](WStr& str)
	{
		// 第一步：原有去空格逻辑保留
		WSpan(str,_T(" "));

		std::vector<CString> vecRoute;
		CString sTmp = str.c_str();

		std::vector<WStr> stationList;
		stationList.push_back(_T("XAHZL"));
		stationList.push_back(_T("JRD"));
		stationList.push_back(_T("DWZT"));
		stationList.push_back(_T("XZ"));
		stationList.push_back(_T("XA"));
		stationList.push_back(_T("BZKFQ"));
		stationList.push_back(_T("YQLK"));
		stationList.push_back(_T("ZG"));

		size_t nPos = 0;
		size_t nStart = 0;
		while(nPos < sTmp.GetLength()) // sTmp是WStr，保留GetLength合法
		{
			BOOL bNewRouteStart = FALSE;
			for(int i = 0;i < stationList.size();i++){
				auto st = stationList[i];
				if(nPos + st.size() + 1 < sTmp.GetLength()){
					WStr sCheck = sTmp.Mid(nPos, st.size() + 2);
					CString sCheck2 = (CString)sCheck.c_str();
					if(sCheck2.Find(_T("_")) != -1 && sCheck2.Find(s
					{
						bNewRouteStart = TRUE;
						break;
					}
				}
			}
		}

		if(bNewRouteStart && nPos > nStart)
		{
			vecRoute.push_back(sTmp.Mid(nStart, nPos - nStart));
			nStart = nPos;
		}
		nPos++;
	}

	if(nStart < sTmp.GetLength())
		vecRoute.push_back(sTmp.Mid(nStart));

	str.clear();

	for(int i=0; i<vecRoute.size(); i++)
	{
		if(i > 0) str += _T("、");
		str += vecRoute[i];
	}
	};

	fn_修复进路名(pDB->Route_Name);

}

// 处理中文逗号问题
void DealChineseCommas(WStrVct & arr)
{
	// 先特殊处理，中文逗号，会导致分割时，生成?的问题
	for(int i = 1;i <arr.size();i++){
		arr[i-1].pop_back();// 去掉?
	}
}

// 将3_XA变成3DG_XA
CString InsertDGSwitch(LPCTSTR strSrc)
{
	CString strTarget = strSrc;
	int nPos = strTarget.Find(_T('_'));
	if (nPos != -1)
	{
		if (nPos >= 2)
		{
			CString strPrefix = strTarget.Mid(nPos - 2, 2);
			if (strPrefix == _T("DG"))
			{
				return strTarget;
			}
		}
		strTarget.Insert(nPos, _T("DG"));
	}
	else
	{
		strTarget.Append(_T("DG"));
	}
	return strTarget;
}


IATSStateStation * FindInterlock(int lid)
{
	auto pStation = FindIfStateObj(IATSStateStation,ptr,
	{
		return ptr->GetInterlockId()==lid && lid == ptr->GetStationId();
	});
	return pStation;
}


bool IsTrackInSwitchDw(LPCTSTR trackSwitch,LPCTSTR ci_switch,bool& flag)
{
	if (0 == _tcscmp(ci_switch,_T("无")) || 0 == _tcscmp(ci_switch,_T(
		return true;// 默认定位
	}
	if(!_tcscmp(ci_switch,"13_XA、[15_XA]")){
		int a = 0;
	}

	CString strSrc(ci_switch);
	int nPos = strSrc.Find(trackSwitch);
	if (nPos != -1)
	{
		// 存在子串
	}
	else
	{
		flag = true;// 不插入
		return false;
	}



	WStrVct vct;
	WSeparate(_T('、'),ci_switch,vct);
	DealChineseCommas(vct);

	WStr str_0 = (CString)trackSwitch;
	str_0.insert(str_0.begin(),_T('('));
	str_0.push_back(_T(')'));

	WStr str_1 = (CString)trackSwitch;
	str_1.insert(str_1.begin(),_T('['));
	str_1.push_back(_T(']'));

	WStr str_2 = (CString)trackSwitch;
	str_2.insert(str_2.begin(),_T('('));
	str_2.push_back(_T(')'));
	str_2.insert(str_2.begin(),_T('['));
	str_2.push_back(_T(']'));

	for(int i = 0;i < vct.size();i++){
		if(!_tcscmp(vct[i].c_str(),str_1.c_str())){
			flag = true;
			return false;// 侧防需要去掉
		}
		if(!_tcscmp(vct[i].c_str(),str_2.c_str())){
			flag = true;
			return false;// 侧防需要去掉
		}
		if(!_tcscmp(vct[i].c_str(),str_0.c_str())){
			return false;// 反位
		}
	}

	return true;// 定位
}

IATSStateStation * FindStation(int sid)
{
	auto pStation =FindStateStationObj(sid);
	return pStation;
}

IATSStateStation * FindStation(LPCTSTR labelStr)
{
	auto pStation =FindStateStationObjByLabel(labelStr);
	return pStation;
}

void LoadXml1Dcid(CwXml &xml,std::function<void(LPCTSTR Track,LPCTSTR Dcid,LPCTSTR Type)> f
{
	if (xml.FindElem(_T("root")))
	{
		xml.IntoElem();

		if (xml.FindElem(_T("DcidTrack")))
		{
			xml.IntoElem();
			while (xml.FindElem(_T("Item")))
			{
				auto Track = xml.GetAttrib(_T("Track"));
				auto Dcid = xml.GetAttrib(_T("Dcid"));
				auto Type = xml.GetAttrib(_T("Type"));
				f(Track.c_str(),Dcid.c_str(),Type.c_str());
			}
			xml.OutOfElem();
		}
		xml.OutOfElem();
	}
}

/*
格式:
<D0401*D0403>
*/
void Parse_ProtectSwitch(IATSStateProtectSwitch* pObj,LPCTSTR lpstr)
{
	if (0 == _tcsicmp(lpstr,_T("NA")) || 0 == _tcsicmp(lpstr,_T("")))
	{
		return ;
	}

	WStr str(lpstr);
	WSpan(str,_T("< >"));
	WStrVct vct;
	WSeparate(_T('*'),str.c_str(),vct);
	WForStl(vct)
	{
		auto temp(*it);
		auto bDW = true;

		if ( -1 != temp.find(_T("(")))
		{
			bDW = false;
		}
		WSpan(temp,_T("()"));
		WStrVct vct2;
		WSeparate(_T('-'),temp.c_str(),vct2);
		WForStl2(vct2,iy)
		{
			auto gd = s_ptr->DCtoGD((*iy).c_str());
			ASSERT(gd);
			if (gd)
			{
				auto pRouteTrack = LoadLogicTrack(gd,bDW);
				if (pRouteTrack)
				{
					pObj->Add(pRouteTrack);
				}
			}
		}
	}
}

/*
格式:
<(D0405)*(D0408)>GD0413,
<(D0405)*(D0408)>GD0412
*/
void Parse_ProtectTrackArray(ARRAY_PROTECT_TRACK &arr,LPCT
{
	if (0 == _tcsicmp(lpstr,_T("NA")) || 0 == _tcsicmp(lp
	{
		return;
	}

	WStrVct vct;
	WSeparate(_T(','),lpstr,vct);
	WForStl(vct)
	{
		auto ptr = LoadProtectTrack((*it).c_str());
		ASSERT(ptr);
		arr.push_back(ptr);
	}
}

// 格式: 14站SPKS3、15站SPKS1
void Parse_SPKXioa(ARRAY_SPK& arr,LPCTSTR lpstr)
{
	if (0 == _tcsicmp(lpstr,_T("无")) || 0 == _tcsicmp(lp
	{
		return;
	}
	WStrVct vct;
	WSeparate(_T('、'),lpstr,vct);
	DealChineseCommas(vct);

	WForStl(vct)
	{
		auto ptr = LoadSPKXioa((*it).c_str());//
		//ASSERT(ptr);
		if(ptr){
			arr.push_back(ptr);
		}
	}
}

void Parse_DDXioa(std::vector<IATSStateSignalConflict*>& a
{
	if (0 == _tcsicmp(lpstr,_T("无")) || 0 == _tcsicmp(lps
	{
		return;
	}

	if (0 == _tcscmp(lpstr,_T("<(1_ZG)>F1_ZG")))
	{
		int a = 0;
	}

	WStrVct vct;
	WSeparate(_T('、'),lpstr,vct);
	DealChineseCommas(vct);

	WForStl(vct)
	{
		auto ptr = LoadSignalConflict((*it).c_str());//
		//ASSERT(ptr);
		if(ptr){
			arr.push_back(ptr);
		}
	}
}

// 格式: <5_XZ>5DG_XZ
void Parse_ProtectTrackArrayXioa(ARRAY_PROTECT_TRACK &arr,
{
	if (0 == _tcsicmp(lpstr,_T("无")) || 0 == _tcsicmp(lps
	{
		return;
	}


	WStrVct vct;
	WSeparate(_T('、'),lpstr,vct);

	DealChineseCommas(vct);

	WForStl(vct)
	{
		auto ptr = LoadProtectTrackXioa((*it).c_str(

		ASSERT(ptr);
		if(ptr){// 如果ptr等于空，表示原始数据有问题
			arr.push_back(ptr);
		}
	}
}

/*
格式:
G0420,G0502,G0504,G0602
*/
void Parse_TrackArray(ARRAY_TRACK & arr,LPCTSTR lpst
{
	if (0 == _tcsicmp(lpstr,_T("NA")) || 0 == _tcsi
	{
		return ;
	}

	WStrVct vct;
	WSeparate(_T(','),lpstr,vct);

	WForStl(vct)
	{
		auto temp(*it);
		auto n = temp.find(_T('>'));
		if (-1 != n)
		{
			temp.erase(0,n+1);
		}
		auto sec = LoadTrack(temp.c_str());
		ASSERT(sec);
		if ( sec)
		{
			arr.push_back(sec);
		}
	}
}

void Parse_TrackArrayXioa(ARRAY_TRACK & arr,LPCTSTR
{
	if (0 == _tcsicmp(lpstr,_T("无")) || 0 == _tcsi
	{
		return ;
	}

	auto pInfo = LoadTrackXioa(lpstr);
	if(pInfo){
		arr.push_back(pInfo);
	}
}

/*
格式:
1.ci_track: GD0105,GD0108,G0202,G0204,G0206
2.normal: [D0102],[D0103]
3.reverse: D0101,D0104
说明:
1.进路区段，G表示普通轨道，GD表示道岔轨道
2.定位道岔，不带括号的表示进路经过道岔，带方括号的表示侧防
3.反位道岔，不带括号的表示进路经过道岔，带方括号的表示侧防
*/

void Parse_RouteTrack(IATSStateRoute * pObj,LPCTSTR
{
	if (0 == _tcsicmp(ci_track,_T("NA")) || 0 == _t
	{
		return ;
	}

	WStrVct vct;
	WSeparate(_T(','),ci_track,vct);
	WForStl(vct)
	{
		auto pTrack = LoadTrack((*it).c_str());
		auto bDW = true;
		auto sw = pTrack->GetSwitch();
		if ( sw)
		{
			if (_tcsstr(reverse,sw->GetName()))
			{
				bDW = false;
			}
		}
		pObj->m_aRouteTrack.push_back( LoadLogicTrac
	}
}

void Parse_RouteTrackXioa(IATSStateRoute * pObj,LPCT
{
	if (0 == _tcsicmp(ci_track,_T("无")) || 0 == _t
		return ;
	}
	if(_tcscmp(ci_track,"9G_DWZT(A~Q)") == 0){
		int a = 0;
	}
	// lyc:新增这需要去掉侧防道岔，不


	auto fn_进路添加逻辑轨道=[&](LP
	{
		if(_tcscmp(str,_T("3G_DWZT
			int a = 0;
		}

		auto pTrack = LoadTrackXio

		auto bDW = true;
		auto sw = pTrack->GetSwitch
		bool flag = false;// 侧防-
		if ( sw)
		{
			// 判断轨道区段中这个道岔
			bDW = IsTrackInSwitchD
		}
		if(flag == false){
			pObj->AddRouteTrack(Lo
		}
	};

	WStrVct vct;
	WSeparate(_T('、'),ci_track,vct
	DealChineseCommas(vct);

	WForStl(vct)
	{
		// 这里需要处理带-的特殊组合
		auto trackName = (*it);
		if(-1 != trackName.find("-

		auto pTrack = LoadTrack
		ASSERT(pTrack);

		WStrVct trackNameArray
		SeparateAndCombineXioa

		if(pObj->GetWay() == W
			std::reverse(track
		}
		WForStl(trackNameArray
			fn_进路添加逻辑轨道(
		}
	}
	else{
		// 不同
		fn_进路添加逻辑轨道((*it).c_str());
	}
}
}

void Parse_TurnbackSection(ARRAY_TRACK & arr,LPCTSTR lpstr)
{
	Parse_TrackArray(arr,lpstr);
	WForStl(arr)
	{
		(*it)->SetEnableTurnback(true);
	}
}

/*
格式: Y/NA
*/
bool Parse_Bool(LPCTSTR lpstr)
{
	if (0 == _tcsicmp(lpstr,_T("NA")) || 0 == _tcsicmp(lpstr,_T("")))
	{
		return false;
	}

	return !_tcscmp(lpstr,_T("Y"));
}

bool Parse_BoolXioa(LPCTSTR lpstr)
{
	if (0 == _tcsicmp(lpstr,_T("无")) || 0 == _tcsicmp(lpstr,_T("")))
	{
		return false;
	}

	return !_tcscmp(lpstr,_T("V"));
}

// 格式:
// <F3_XZ至Z1_XZ开放,Z1_XZ开放>5DG_XZ

IATSStateProtectTrack*LoadProtectTrackXioa(LPCTSTR lpName)
{
	if(_tcscmp(lpName,_T("<F3_XZ至Z1_XZ开放,Z1_XZ开放>5DG_XZ")) == 0){
		int a = 0;
	}

	auto fn_分离字符串=[&](WStr& src,WStr&str1,WStr&str2)
	{
		WStrVct vct;
		WSpan(src,_T("< >"));
		WSeparate(_T('*'),src.c_str(),vct);// *号作为分割符
		WForStl(vct)
		{
			WStr tmp = (*it);
			if( -1 != tmp.find("开放")){
				WSpan(tmp,_T("开放"));
				if (!str1.empty())
				{
					str1 += _T("**");
				}
				str1 += tmp;
			}
			else{
				if (!str2.empty())
				{
					str2 += _T("**");
				}
				str2 += tmp;
			}
		}
	};

	auto pInfo = FindStateObj(IATSStateProtectTrack,lpName);
	if ( !pInfo )
	{
		int Id=0;
		CString name(lpName);

		// 这里特殊处理一下文字
		CString tailLable;
		if(name.Right(1) == ")"){// 表示有限制区段
			tailLable = name.Right(5);
			name = name.Mid(0,name.GetLength()-5);
			int a = 0;
		}

		pInfo = CREATE_STATEOBJ2<IATSStateProtectTrack>(lpName,Id);
		WStrVct vct;
		WSeparate(_T('>'),name,vct);
		if (vct.size()==2)
		{
			vct[0] += _T(">");
			if(-1 == vct[0].find("开放")){
				// 不存在开放
				auto pProtectSwitch = LoadProtectSwitchXioa(vct[0].c_str());
				pInfo->SetProtectSwitch(pProtectSwitch);
		}
		else{// 找到开放
			WStr str1;// 存在开放
			WStr str2;// 逻辑轨道
			fn_分离字符串(vct[0],str1,str2);

			// 处理逻辑轨道
			if(!str2.empty()){// 保护道岔
				auto pProtectSwitch = LoadProtectSwitchXioa(str
				pInfo->SetProtectSwitch(pProtectSwitch);
			}
			if(!str1.empty()){// 保护信号机，进路
				auto pProtectSignalRoute = LoadProtectSignalRou
				pInfo->SetSingalRoute(pProtectSignalRoute);
			}

		}
		pInfo->SetTrack(LoadTrackXioa(vct[1].c_str()));// 2-6DG
	}else
	{ // 无条件的普通轨道: 5G_XA
		pInfo->SetTrack(LoadTrackXioa(vct[0].c_str()));
	}
	// 特殊处理: 如果有限制的话
	if(tailLable.GetLength()){
		auto firstNum = tailLable.Mid(1,1);
		auto lasttNum = tailLable.Mid(3,1);
		pInfo->m_pLimitSection = lasttNum[0] - firstNum[0]+1;
		int a = 0;
	}
}
return pInfo;
}


// 格式:
//9G_XA、<11_XA>7-11DG_XA、<F9_XA至XC_XA开放>13DG_XA、<F11_XA开放,F9
// 9G_XZ、11G_XZ、<(7_XZ)>7DG_XZ、<F11_XZ至XC_XZ开放>9DG_XZ、<11_XZ,
void Parse_ApproachXioa(LPCTSTR SignalName,LPCTSTR lpStr,bool bCBTC
{
	auto name = SignalName;// 始端信号机名字
	auto pInfo = LoadSignalXioa(name);// 信号机
	if (pInfo)
	{
		// 处理特殊情况
		if(_tcscmp(lpStr,_T("开放即构成接近闭锁")) == 0){
			pInfo->SetOpenLock(true);
			return;
		}
	}
	// 由于接近区段中CBTC和非CBTC不一样所以，接近
	WStr StrTemp = WFmt(_T("%s-%d"),SignalNam
	auto pApp = LoadApproach(StrTemp.c_str())
	if(bCBTC){
		pInfo->SetApproachObjCBTC(pApp);
	}
	else{
		pInfo->SetApproachObj(pApp);
	}

	pApp->SetWay(pInfo->GetWay());

	// 本站?
	if ( lpStr != "" && lpStr != "无" )
	{
		WStrVct vct;
		WSeparate(_T('、'),lpStr,vct);
		DealChineseCommas(vct);

		ARRAY_PROTECT_TRACK arr;
		WForStl(vct)
		{
			WReplace(*it,_T(","),_T("*"));//
			auto pt = LoadProtectTrackXioa((*
			ASSERT(pt);
			arr.push_back(pt);
		}
		pApp->AddSASA(arr);// 里面有去重操作
	}

	}

}

void Parse_Approach(DB_Approach*pDB)
{
	auto name = pDB->Signal_Name.c_str();// 始端信
	auto id = _ttoi(pDB->No.c_str());
	auto pInfo = LoadSignal(name);// 信号机
	if (pInfo)
	{
		auto pApp = LoadApproach(name);
		pInfo->SetApproachObj(pApp);
		pApp->SetWay(pInfo->GetWay());

		// 本站?
		if ( !pDB->Approach_Section_Local_Station
		{
			WStrVct vct;
			WSeparate(_T(','),pDB->Approach_Section
			WForStl(vct)
			{
				auto pt = LoadProtectTrack((*it).c_str());
				pApp->AddLocalStationApproachSection(pt);
			}
		}
	}

	// 邻站?
	if ( !pDB->Approach_Section_Adjacent_Station.empty() && pDB->Approach_Section_Adjacent_Station !
	{
		WStrVct vct;
		WSeparate(_T(','),pDB->Approach_Section_Adjacent_Station.c_str(),vct);
		WForStl(vct)
		{
			auto pt = LoadProtectTrack((*it).c_str());
			pApp->AddAdjacentStationApproachSection(pt);
		}
	}
}
}

//////////////////////////////////////////////////////////////////
//自动折返


IATSStateCycle*LoadCycle(LPCTSTR lpName)
{
	auto pInfo = FindStateObj(IATSStateCycle,lpName);
	if (!pInfo)
	{
		pInfo = CREATE_STATEOBJ2<IATSStateCycle>(lpName,0);
	}
	return pInfo;
}


void Parse_Cycle_Strike_in_Section(IATSStateCycleItem*pItem,LPCTSTR lpstr)
{
	pItem->m_bZF = true;

	if ( 0 == _tcsicmp(lpstr,_T("NA")) || 0 == _tcsicmp(lpstr,_T("")))
	{
		return;
	}

	WStrVct vct;
	WSeparate(_T(','),lpstr,vct);
	WForStl(vct)
	{
		auto sec = LoadTrack((*it).c_str());
		if (sec)
			pItem->m_aStrike_in_Section.push_back(sec);
		else ASSERT(0);
	}

	pItem->m_bZF = pItem->m_aStrike_in_Section.empty();
}

void Parse_Cycle_List_of_CI_Block_Clear(IATSStateCycleItem*pItem,LPCTSTR lpstr)
{
	if ( 0 == _tcsicmp(lpstr,_T("NA")) || 0 == _tcsicmp(lpstr,_T("")))
	{
		return;
	}

	WStrVct vct;
	WSeparate(_T(','),lpstr,vct);
	WForStl(vct)
	{
		auto sec = LoadTrack((*it).c_str());
		if (sec)
			pItem->m_aList_of_CI_Block_Clear.push_back(sec);
		else
			ASSERT(0);
	}
}

void Parse_Cycle_Route_Not_Set(IATSStateCycle*pCycle,LPCTSTR lpstr)
{
	if ( 0 == _tcsicmp(lpstr,_T("NA")) || 0 == _tcsicmp(lpstr,_T("")))
	{
		return;
	}

	WStrVct vct;
	WSeparate(_T(','),lpstr,vct);
	WForStl(vct)
	{
		auto temp(*it);

		int type = 1;
		if ( -1 != temp.find(_T("(基本进线)")))
		{
			WReplace(temp,_T("(基本进线)"),_T(""));
			pCycle->AddBasicRouteSet(LoadRoute(temp.c_str()));
		}else if ( -1 != temp.find(_T("(通过进线)")))
		{
			WReplace(temp,_T("(通过进线)"),_T(""));
			pCycle->AddFleetRouteSet(LoadRoute(temp.c_str()));
		}else if ( -1 != temp.find(_T("(折返进线)")))
		{
			WReplace(temp,_T("(折返进线)"),_T(""));
			pCycle->AddCycleRouteSet(LoadRoute(temp.c_str()));
		}else
		{
			pCycle->AddBasicRouteSet(LoadRoute(temp.c_str()));
		}
	}
}
void Parse_Cycle_Conflicting_Cycle(IATSStateCycle*pCycle,LPCTSTR lpstr)
{
	if ( 0 == _tcsicmp(lpstr,_T("NA")) || 0 == _tcsicmp(lpstr,_T("")))
	{
		return;
	}

	WStrVct vct;
	WSeparate(_T(','),lpstr,vct);
	WForStl(vct)
	{
		auto ptr = LoadCycle((*it).c_str());
		ASSERT(ptr);
		if (ptr)
		{
			pCycle->AddConflict(ptr);
		}
	}
}


void Parse_Cycle_Turnback_Section(IATSStateCycleItem*pItem,LPCTSTR lpstr)
{
	if ( 0 == _tcsicmp(lpstr,_T("NA")) || 0 == _tcsicmp(lpstr,_T("")))
	{
		return;
	}
	//pItem->SetTurnbackTrack(FindStateObj(IATSStateTrack,lpstr));
}


void Parse_Cycle_Priority_Route(IATSStateCycleItem*pItem,LPCTSTR lpstr)
{
	if ( 0 == _tcsicmp(lpstr,_T("NA")) || 0 == _tcsicmp(lpstr,_T("")))
	{
		return;
	}

	WStrVct vct;
	WSeparate(_T(','),lpstr,vct);
	WForStl(vct)
	{
		auto route = LoadRoute((*it).c_str());
		ASSERT(route);
		pItem->SetPrioRoute(route);
	}
}

void Parse_Cycle_ARS(IATSStateCycleItem*pItem,LPCTSTR lpstr)
{
	if ( 0 == _tcsicmp(lpstr,_T("NA")) || 0 == _tcsicmp(lpstr,_T("")))
	{
		return;
	}

	if(!_tcscmp(lpstr,_T("Y")))
	{
		pItem->SetEnableARS(true);
	}
}

void Parse_Cycle_Route_Type(IATSStateCycleItem*pItem,LPCTSTR lpstr)
{
	if ( 0 == _tcsicmp(lpstr,_T("NA")) || 0 == _tcsicmp(lpstr,_T("")))
	{
		return;
	}
	if ( !_tcscmp(lpstr,_T("EZ")))
		pItem->SetEZ();
	else if ( !_tcscmp(lpstr,_T("OJ")))
		pItem->SetOJ();
	else if ( !_tcscmp(lpstr,_T("OZ")))
		pItem->SetOZ();
	else if ( !_tcscmp(lpstr,_T("AJ")))
		pItem->SetAJ();
	else if ( !_tcscmp(lpstr,_T("AZ")))
		pItem->SetAZ();
}

void Parse_Cycle_Item(IATSStateCycleItem*pItem,DB_Cycle*pDB)
{
	pItem->m_pRoute = LoadRoute(pDB->Route.c_str());
	Parse_Cycle_Strike_in_Section(pItem,pDB->Strike_in_Section.c_str());
	Parse_Cycle_List_of_CI_Block_Clear(pItem,pDB->List_of_CI_Block_Clear.c_str());
	Parse_Cycle_Turnback_Section(pItem,pDB->Turnback_Section.c_str());
	Parse_Cycle_Priority_Route(pItem,pDB->Priority_Route.c_str());
	Parse_Cycle_ARS(pItem,pDB->Auto_Route_Strike.c_str());
	Parse_Cycle_Route_Type(pItem,pDB->Route_Type.c_str());
}

void Parse_Cycle(DB_Cycle*pDB)
{
	auto name = pDB->Name.c_str();
	auto id = _ttoi(pDB->No.c_str());
	auto pInfo = LoadCycle(name);
	if (0 == pInfo->GetID())
	{
		pInfo->SetID(id);
		WStrVct vct;
		WSeparate(_T('-'),pDB->Route.c_str(),vct);
		int sid=0,lid=0;
		if (!vct.empty())
		{
			sid = _ttoi(vct[0].substr(1,2).c_str());
			auto pStation = FindStation(sid);
			if (pStation)
			{
				pInfo->SetStationId(pStation->GetStationId());
				pInfo->SetInterlockId(pStation->GetInterlockId());
			}
		}
		Parse_Cycle_Route_Not_Set(pInfo,pDB->Route_Not_Set.c_str());
		Parse_Cycle_Conflicting_Cycle(pInfo,pDB->Conflicting_Cycle.c_str());
	}

	auto pItem = FindStateObj(IATSStateCycleItem,pDB->Route.c_str());
	if (!pItem)
	{
		pItem = CREATE_STATEOBJ2<IATSStateCycleItem>(pDB->Route.c_str(),id);
	}

	pInfo->AddItem(pItem);

	Parse_Cycle_Item(pItem,pDB);
}

//////////////////////////////////////////////////////////////////
//

void Parse_FD(DB_FD*pDB)
{
	auto name = pDB->Designation.c_str();
	auto id = _ttoi(pDB->No.c_str());
	auto pInfo = FindStateObj(IATSStateFD,name);
	if (!pInfo)
	{
		auto pObj = CREATE_STATEOBJ2<IATSStateFD>(name,id);
		Parse_TrackArray(pObj->m_aStaticAreaSection,pDB->Static_Area_Section.c_str());
		pObj->m_pSection = LoadTrack(pDB->FD_Section.c_str());
		pObj->SetStationId(pObj->m_pSection->GetStationId());
		pObj->SetInterlockId(pObj->m_pSection->GetInterlockId());
		pObj->m_pSection->SetFD(pObj);
	}
}

void Parse_FD2(DB_FD*pDB)
{
	auto pInfo = LoadFD(pDB->Designation.c_str());
	if (pInfo)
	{
		pInfo->m_pRequestRelatedFloodGate = LoadFD(pDB->Request_Related_Flood_Gate.c_str());
		pInfo->m_pAuthorizeRelatedFloodGate = LoadFD(pDB->Authorize_Related_Flood_Gate.c_str());
		WStrVct vct;
		WSeparate(_T(','),pDB->Routes_Enter_the_FD_Area.c_str(),vct);
		WForStl(vct)
		{
			auto route = LoadRoute((*it).c_str());
			if ( route)
			{
				pInfo->m_aRoutesEntertheFDArea.push_back(route);
			}
		}
	}
}

//////////////////////////////////////////////////////////////////
//保护进路

IATSStateOverlapBase* LoadOverlapBase(LPCTSTR lpName)
{
	WStr name(lpName);
	auto pInfo = FindStateObj(IATSStateOverlapBase,name.c_str());
	if (!pInfo)
	{
		int Id=0;
		pInfo = CREATE_STATEOBJ2<IATSStateOverlapBase>(name.c_str(),Id);
	}
	return pInfo;
}

IATSStateOverlapItem* LoadOverlapItem(LPCTSTR lpName)
{
	auto pInfo = FindStateObj(IATSStateOverlapItem,lpName);
	if (!pInfo)
	{
		int Id=0;
		pInfo = CREATE_STATEOBJ2<IATSStateOverlapItem>(lpName,Id);
	}
	return pInfo;
}

void Parse_OverlapSectionXioa_Help(LPCTSTR name,WStr& str_0,WStr& st
{
	// 暂时不管[]带动道岔
	if(!_tcscmp(name,"5_XA、3_XA、[2_XA]、1_XA、[4_XA]"))
	{
		int a = 0;
	}

	WStrVct SwitchArry;
	if ( 0 != _tcscmp(name,_T("无")) && 0 != _tcscmp(name,_T("")))
	{
		WSeparate(_T('、'),name,SwitchArry);
	}
	DealChineseCommas(SwitchArry);

	auto fn=[&](WStrVct &ar)
	{
		WForStl(ar)
		{
			auto temp(*it);
			int ty = 0;
			WStr * p = &str_0;
			if ( -1 != temp.find(_T("["))){
				ty = 1;
				p = &str_1;
			}
			else if ( -1 != temp.find(_T("{"))){
				AfxMessageBox("存在花括号!!!");
				//ty = 2;
				//p = &str_2;
			}

			WSpan(temp,_T("[]{}()"));// 删除字符串中，所有的[]{}()字符
			if (!(*p).empty())
			{
				*p += _T("*");
			}

			if ( -1 == (*it).find(_T("(")))
			{
				*p += temp; // 定位
			}else
			{
				*p += WFmt(_T("(%s)"),temp.c_str());// 反位
			}
		}
	};

	fn(SwitchArry);//5_XA 3_XA [2_XA] 1_XA [4_XA]
}

void Parse_OverlapSectionXioa_Help2(WStr& track,WStrVct& arr,WStrVct& comStr)
{
	// 一个匹配lambad
	auto MatchTrack = [&](const WStr& switchName)
	{
		bool found = false;

		WForStl(arr)
		{
			WStr tmp = (*it);
			WSpan(tmp,"()");

			if (_tcscmp(InsertDGSwitch(tmp.c_str()),switchName.c_str()) == 0)
			{
				comStr.emplace_back(
					_T("<") + (*it) + _T(">") + switchName);
				found = true;
			}
		}
	}

	if (!found)
	{
		comStr.push_back(switchName);
	}
};

	// 1-5DG_XA 5_XA (3_XA) (2_XA)
	if(track.find("-") != -1){
		WStrVct trackNameArray;
		SeparateAndCombineXioa(track,trackNameArray);
		WForStl(trackNameArray){
			MatchTrack((*it).c_str());
		}
	}
	else{
		MatchTrack(track);
	}
}


// 解析保护区段
void Parse_OverlapSectionXioa(IATSStateRoute * pRoute,DB_RouteXioa* pDB)
{
	if ( pDB->Overlap_Name == _T("无") || pDB->Overlap_Name.empty())
	{
		return;
	}

	IATSStateOverlapItem * pItem = nullptr;
	if (pDB->Overlap_Lock_Switch.empty() || pDB->Overlap_Lock_Switch == _T("无"))
	{// 没有防护道岔时
		auto na = WFmt(_T("0%s_%1"),pDB->Overlap_Name.c_str());// 011G_XZ_11G_XZ
		pItem = LoadOverlapItem(na.c_str());
		pItem->SetWay(pRoute->GetWay());
		pItem->SetBase(pRoute->m_pOverlap);
		pItem->m_pProtectTrack = LoadProtectTrackXioa(pDB->Overlap_Name.c_str());
	}
	else{// 有防护道岔时

		WStr str_0;
		WStr str_1;
		WStr strTemp(pDB->Overlap_Lock_Switch);// 锁闭道岔
		WStr strName = pDB->Overlap_Name.c_str();// 保护区段
		if(_tcscmp(strName.c_str(),_T("1-5DG_XA、2-6DG_XA")) == 0){
			int a = 0;
		}
		// 特殊处理: 雄安联锁表第20条进路信息
		if(_tcscmp(strName.c_str(),_T("1DG_ZG")) == 0){
			WStr t;
			t += "默认方向：";
			t += strTemp;
			strTemp = t;
		}

		if(-1 != strTemp.find(": ")){
			int m = strTemp.find(": ");
			auto strTemp2 = strTemp.substr(m,-1);
			strTemp2.erase(0,2);
			Parse_OverlapSectionXioa_Help(strTemp2.c_str(),str_0,str_1);

			WStrVct trackProtect;
			WSeparate(_T('*'),str_0.c_str(),trackProtect);

			// 2. 创建重叠项，绑定基础区段
			auto na = WFmt(_T("0%s_%d"),pDB->Terminal_Signal.c_str(),pRoute->m_pOverlap->GetItemCount()+1);
			pItem = LoadOverlapItem(na.c_str());
			pItem->SetWay(pRoute->GetWay());
			pItem->SetBase(pRoute->m_pOverlap);
			// step1: 先判断是否有多条
			WStrVct comStr;// 最终需要记录的数字
			if(-1 != strName.find('、')){// 多条
				WStrVct trackArry;
				WSeparate(_T('、'),strName.c_str(),trackArry);
				DealChineseCommas(trackArry);// 解决中文字符问题
				for(int i = 0;i < trackArry.size();i++){
					Parse_OverlapSectionXioa_Help2(trackArry[i],trackProtect,comStr);
				}
			}
			else{// 一条
				Parse_OverlapSectionXioa_Help2(pDB->Overlap_Name,trackProtect,comStr);
			}

			for(int i = 0; i < comStr.size();i++){// 主区段
				pItem->m_pProtectTrackArray.push_back(LoadProtectTrackXioa(comStr[i].c_str()));
			}

			if ( !str_1.empty())// 侧防表
			{
				str_1.insert(str_1.begin(),_T('<'));
				str_1.push_back(_T('>'));
				pItem->m_pDefendSwitch = LoadProtectSwitchXioa(str_1.c_str());// 传递格式<2_XA*3_XA>
			}

		}
	}
	ASSERT(pItem);

	// 分支-这里解析: 超限检查区段
	Parse_ProtectTrackArrayXioa(pItem->m_aFoulingSection,pDB->Overlap_Overlimit_inspection_section.c_str());

	// 分支-这里解析: 敌对信号机
	Parse_DDXioa(pItem->dd,pDB->Overlap_Conflicting_Signal.c_str());

	// 分支-这里解析: SPK人防开关
	Parse_SPKXioa(pItem->spk,pDB->Overlap_SPKS_Check.c_str());

	// 分支-这里解析: 延迟解锁时间
	pItem->m_delayTime = _ttoi(pDB->Overlap_Delayed_Unlock_Time.c_str());

	// 分支-这里解析: 新增行走时间
	pItem->m_runTime = _ttoi(pDB->Overlap_Running_Time.c_str());

	pRoute->m_pOverlap->AddItemXioa(pItem);
}

void Parse_OverlapSection(IATSStateRoute * pRoute,DB_Overlap*pDB)
{
	if ( pDB->Overlap_Section == _T("NA" || pDB->Overlap_Section.empty()))
	{
		return;
	}

	if ( !_tcsicmp(pRoute->GetName(),"S2813-X2811"))
	{
		int a = 0;
	}

	if ( pDB->Overlap_Section.size() > 8)
	{
		int a=0;
	}

	if ( pDB->Protect_Switch_Combination == _T("NA" || pDB->Protect_Switch_Combination.empty()))
	{// 当防护道岔是空或NA时，进入
		auto na = WFmt(_T("0%s_%1"),pDB->Overlap_Name.c_str());// 等价于 "0" + 重叠名称 + "_" + 重叠名称
		auto pItem = LoadOverlapItem(na.c_str());
		pItem->SetWay(pRoute->GetWay());
		pItem->SetBase(pRoute->m_pOverlap);
		pItem->m_pProtectTrack = LoadProtectTrack(pDB->Overlap_Section.c_str());
		pRoute->m_pOverlap->AddItem(pItem);
	}else
	{// 当防护道岔有数据时

		WStr swName;
		// 获取要建立保护区段的轨道
		auto pTrack = FindStateObj(IATSStateTrack,pDB->Overlap_Section.c_str());// GD0405
		if (pTrack)
		{
			auto pSwitch = pTrack->GetSwitch();// 得到轨道的道岔
			if (pSwitch)
			{
				swName = pSwitch->GetName();// D0403
			}
		}

		if (swName.empty())
			return;

		WStrVct vct;
		WSeparate(_T(','),pDB->Protect_Switch_Combination.c_str(),vct);// 返回道岔
		WForStl(vct)// <D0401*D0403> <(D0401)*(D0403)>
		{
			// 1. 生成当前组合对应的重叠唯一名称
			auto na = WFmt(_T("0%s_%d"),pDB->Overlap_Name.c_str(),it-vct.begin()+1);// 0终端信号机名字_1
			auto temp(*it);
			temp += pDB->Overlap_Section;// <D0401*D0403>GD0405

			// 2. 创建重叠项，绑定基础区段
			auto pItem = LoadOverlapItem(na.c_str());
			pItem->SetWay(pRoute->GetWay());
			pItem->SetBase(pRoute->m_pOverlap);
			pItem->m_pProtectTrack = LoadProtectTrack(temp.c_str());

			// 3. 处理侧防道岔: 移除当前区段自身道岔
			auto def(*it);
			def.erase(def.begin(),def.begin()+1);
			def.pop_back();

			WStrVct vct2;// D0401*D0403
			WSeparate(_T('*'),def.c_str(),vct2);// D0401 D0403

			WStr defswitch;
			WForStl2(vct2,iy)
			{
				// 跳过和当前区段自身道岔同名的项
				if (-1 == (*iy).find(swName))
				{
					if (!defswitch.empty())
						defswitch += _T("*");
					defswitch += *iy;
				}
			}

			// 加载侧防道岔并入库
			if (!defswitch.empty())
			{
				defswitch.insert(defswitch.begin(),_T('<'));
				defswitch.push_back(_T('>'));
				pItem->m_pDefendSwitch = LoadProtectSwitch(defswitch.c_str());// <D0401*D0403>
			}

			pRoute->m_pOverlap->AddItem(pItem);
		}
	}
}

// 雄安: 保护进路的CBTC
void Parse_OverlapXioaCBTC(IATSStateRoute* pObj,DB_RouteXioa_CBTC* pDB)
{
	auto pRoute = pObj;
	if(pRoute)
	{
		auto pOverlapBase = pRoute->m_pOverlap;
		ASSERT(pOverlapBase);

		// 解析-延时解锁时间 和
		// 这个延迟解锁时间，在一个进路的保护区段的每个分支都是一样，可能会重复，但无影响
		auto arrFrok = pOverlapBase->m_aItem;
		for(int i = 0;i < arrFrok.size();i++){
			IATSStateOverlapItem* tmp = arrFrok[i];
			arrFrok[i]->m_delayTimeCBTC = _ttoi(pDB->Overlap_Delayed_Unlock_Time.c_str());
			arrFrok[i]->m_runTimeCBTC = _ttoi(pDB->Overlap_Running_Time.c_str());
		}

		// 解析cBTC下的触发区段-ats
		Parse_ProtectTrackArrayXioa(pOverlapBase->m_aStrikeInSectionCBTC,pDB->Auto_ATS.c_str());
	}
}

void Parse_OverlapXioa(IATSStateRoute* pObj,DB_RouteXioa* pDB)
{
	auto pRoute = pObj;
	auto id = _ttoi(pDB->No.c_str());// 编号
	auto name = pDB->Route_Name.c_str();

	if(id == 9 && (0 == _tcscmp(_T("Z7_XAHZL至XC_XAHZL"),name))){
		int a = 0;
	}

	if(pRoute)
	{
		auto pOverlapBase = pRoute->m_pOverlap;
		ASSERT(pOverlapBase);

		//侧防道岔、保护区段，超限检查区段，敌对信号机，延迟解锁时间，行走时间
		Parse_OverlapSectionXioa(pRoute,pDB);

		// 非CBTC-触发建立区段: ATS
		Parse_ProtectTrackArrayXioa(pOverlapBase->m_aStrikeInSection,pDB->Auto_ATS.c_str());

		/// 触发解锁区段，联锁表中只有一个其他都是重复的
		if(pOverlapBase->m_aReleaseTrackNonCBTC.empty()){
			Parse_ProtectTrackArrayXioa(pOverlapBase->m_aReleaseTrackNonCBTC,pDB->Overlap_Delay_Unlock_Trigger_Section
		}
	}
}

void Parse_Overlap(DB_Overlap*pDB)
{
	auto name = pDB->Overlap_Name;
	auto id = _ttoi(pDB->No.c_str());
	auto pRoute = LoadRoute(pDB->Strike_Route.c_str());

	if (pRoute)
	{
		auto pOverlapBase = pRoute->m_pOverlap;
		ASSERT(pOverlapBase);

	//侧防道岔、保护区段
	Parse_OverlapSection(pRoute,pDB);//Overlap所在区段

	//侵限区段
	Parse_ProtectTrackArray(pOverlapBase->m_aFoulingSection,pDB->Fouling_Section.c_str());

	//触发进路
	pOverlapBase->m_pStrikeRoute = LoadRoute(pDB->Strike_Route.c_str());

	// 触发建立区段
	Parse_ProtectTrackArray(pOverlapBase->m_aStrikeInSection,pDB->Strike_in_Section_Local_Station.c_str());
	Parse_ProtectTrackArray(pOverlapBase->m_aStrikeInSection,pDB->Strike_in_Section_Adjacent_Station.c_str());

	// 触发解锁区段
	Parse_ProtectTrackArray(pOverlapBase->m_aReleaseTrackNonCBTC,pDB->Release_Track_Non_CBTC.c_str());
	Parse_ProtectTrackArray(pOverlapBase->m_aReleaseTrackCBTC,pDB->Release_Track_CBTC.c_str());
	if ( pDB->Sequential_Occupancy_Trigger_Track.size() >2)
	{
		int a= 0;
	}
	}
}

//序号ID
void Parse_Route_No(IATSStateRoute*pRoute,LPCTSTR lpstr)
{
	if ( 0 == _tcsicmp(lpstr,_T("NA")) || 0 == _tcsicmp(lpstr,_T("")))
	{
		return;
	}
}

//进路名称
void Parse_Route_Route_Name(IATSStateRoute*pRoute,LPCTSTR lpstr)
{
	if ( 0 == _tcsicmp(lpstr,_T("NA")) || 0 == _tcsicmp(lpstr,_T("")))
	{
		return;
	}
}

//始端信号
void Parse_Route_Original_Signal(IATSStateRoute*pRoute,LPCTSTR lpstr)
{
	if ( 0 == _tcsicmp(lpstr,_T("NA")) || 0 == _tcsicmp(lpstr,_T("")))
	{
		return;
	}

	pRoute->m_pOriginalSignal = LoadSignal(lpstr);
}
//进路终端按钮
void Parse_Route_Terminal_Signal(IATSStateRoute*pRoute,LPCTSTR lpstr)
{
	if ( 0 == _tcsicmp(lpstr,_T("NA")) || 0 == _tcsicmp(lpstr,_T("")))
	{
		return;
	}

	pRoute->m_pTerminalSignal= LoadSignal(lpstr);
}


//
/*
格式:
lpstr: D0101,[D0104],D0103,[D0102],D0105
bDW: 参数表示, true为定位防护, false为反位防护
特别说明:默认为进路道岔, 带方括号表示侧防道岔, 带花括号表示带动道岔
*/

void Parse_Route_Switch(IATSStateRoute*pRoute,LPCTSTR lpstr,bool bDW)
{
	if ( 0 == _tcsicmp(lpstr,_T("NA")) || 0 == _tcsicmp(lpstr,_T("")))
	{
		return;
	}

	WStrVct vct;
	WSeparate(_T(','),lpstr,vct);
	WForStl(vct)
	{
		auto temp(*it);
		int ty = 0;
		if ( -1 != temp.find(_T("[")))
			ty = 1;
		else if ( -1 != temp.find(_T("{")))
			ty = 2;

		WSpan(temp,_T("[]{}"));
		auto gd = s_ptr->DCtoGD(temp.c_str());// 得到轨道名字
		ASSERT(gd);
		if (gd)
		{
			auto pObj = LoadLogicTrack(gd,bDW);
			ASSERT(pObj);
			if ( pObj)
			{
				switch(ty)
				{
				case 0:
				{//进路道岔
					pRoute->m_pRouteSwitch->Add(pObj);
				}break;
				case 1:
				{//侧防道岔
					pRoute->m_pDefendSwitch->Add(pObj);
				}break;
				case 2:
				{//带动道岔
					pRoute->m_pFollowSwitch->Add(pObj);
				}break;
				}
			}
		}
	}
}

// 解析道岔
void Parse_Route_Switch2(IATSStateRoute*pRoute,LPCTSTR normal,LPCTSTR reverse)
{

	if(!_tcscmp(pRoute->GetName(),"X0103-S0105"))
	{
		int a= 0;
	}

	WStrVct dws;
	if ( 0 != _tcsicmp(normal,_T("NA")) && 0 != _tcsicmp(normal,_T("")))
	{
		WSeparate(_T(','),normal,dws);
	}

	WStrVct fws;
	if ( 0 != _tcsicmp(reverse,_T("NA")) && 0 != _tcsicmp(reverse,_T("")))
	{
		WSeparate(_T(','),reverse,fws);
	}


	WStr str_0,str_1,str_2;


	auto fn=[&](WStrVct &ar,bool bDW)
	{
		WForStl(ar)
		{
			auto temp(*it);
			int ty = 0;
			WStr * p = &str_0;
			if ( -1 != temp.find(_T("["))){
				ty = 1;
				p = &str_1;
			}
			else if ( -1 != temp.find(_T("{"))){
				ty = 2;
				p = &str_2;
			}

			WSpan(temp,_T("[]{}"));// 删除字符串中，所有的[]{}字符
			if (!(*p).empty())
			{
				*p += _T("*");
			}

			if (bDW)
			{
				*p += temp;
			}else
			{
				*p += WFmt(_T("(%s)"),temp.c_str());
			}
		}
	};

	fn(dws,true);//D0106,[D0108]
	fn(fws,false);//D0101,D0104

	if ( !str_0.empty())// D0106*(D0101)*(D0104)
	{
		str_0.insert(str_0.begin(),_T('<'));
		str_0.push_back(_T('>'));
		pRoute->m_pRouteSwitch = LoadProtectSwitch(str_0.c_str());// 进路道岔
	}

	if ( !str_1.empty())// D0108
	{
		str_1.insert(str_1.begin(),_T('<'));
		str_1.push_back(_T('>'));
		pRoute->m_pDefendSwitch = LoadProtectSwitch(str_1.c_str());// 防护/侧防道岔
	}

	if ( !str_2.empty())
	{
		str_2.insert(str_2.begin(),_T('<'));
		str_2.push_back(_T('>'));
		pRoute->m_pFollowSwitch = LoadProtectSwitch(str_2.c_str());// 带动道岔
	}
}


//ATP侧防区段
void Parse_Route_Fouling_ATP_Block(IATSStateRoute*pRoute,LPCTSTR lpstr)
{
	if ( 0 == _tcsicmp(lpstr,_T("NA")) || 0 == _tcsicmp(lpstr,_T("")))
	{
		return;
	}
}

//敌对进路
void Parse_Route_Conflicting_Route(IATSStateRoute*pRoute,LPCTSTR lpstr)
{
	if ( 0 == _tcsicmp(lpstr,_T("NA")) || 0 == _tcsicmp(lpstr,_T("")))
	{
		return;
	}

}

//敌对防护
void Parse_Route_Conflicting_Overlap(IATSStateRoute*pRoute,LPCTSTR lpstr)
{
	if ( 0 == _tcsicmp(lpstr,_T("NA")) || 0 == _tcsicmp(lpstr,_T("")))
	{
		return;
	}
}


//进路建立-CBTC区段出清
void Parse_Route_Route_Set_CBTC_CI_Block_Clear(IATSStateRoute*pRoute,LPCTSTR lpstr)
{
	if ( 0 == _tcsicmp(lpstr,_T("NA")) || 0 == _tcsicmp(lpstr,_T("")))
	{
		return;
	}
}


/*
进路建立-其他条件
格式:
S1401-X1301
G1305-FDG,
G1305-FDGCA,
G1305-FDGCR,
G1305-FDGCR,
G1403-FDG,
G1403-FDGCA,
G1403-FDGCR

FJL1-SC

S3707-LXJ,
S3707-ZCJ,

XL1S2-LXJ,
XL1S2-ZCJ
*/
void Parse_Route_Route_Set_Other_Condition(IATSStateRoute*pRoute,LPCTSTR lpstr)
{
	if ( 0 == _tcsicmp(lpstr,_T("NA")) || 0 == _tcsicmp(lpstr,_T("")))
	{
		return;
	}


	WStr ss(lpstr);
	WTrim(ss);

	//TRACE("1.Route_Route_Set_Other_Condition------------\n");
	//TRACE("进路建立其他条件%s: %s\n",pRoute->GetName(),ss.c_str());
	//TRACE("2.Route_Route_Set_Other_Condition------------\n\n");

	WStrVct vct;
	WSeparate(_T(','),lpstr,vct);
	WForStl(vct)
	{
		WStrVct vct2;
		WSeparate(_T('-'),(*it).c_str(),vct2);
		ASSERT(2 ==vct2.size());
		if (2 == vct2.size())
		{
			auto &type = vct2[1];
			auto &name = vct2[0];
			if ( -1 != type.find(_T("FDG")))
			{//G1305-FDG,G1305-FDGCA,G1305-FDGCR
				auto fd = LoadFD((*it).c_str());
				if ( fd )
				{
					pRoute->m_RouteSet.fd.push_back(fd);
				}

			}else if ( -1 != type.find(_T("TYTG")))
			{//WSH2-TYTG

			}
			else if ( -1 != type.find(_T("SC")))
			{//FJL1-SC
				auto pSig = LoadSignal(name.c_str());
				if ( pSig )
				{
					pRoute->m_RouteSet.sc.push_back(pSig);
				}
			}else if ( -1 != type.find(_T("ZCJ")))
			{//S3707-LXJ,S3707-ZCJ
				auto pSig = LoadSignal(name.c_str());
				if ( pSig )
				{
					pRoute->m_RouteSet.zcj.push_back(pSig);
				}

			}else if ( -1 != type.find(_T("LXJ")))
			{//S3707-LXJ,S3707-ZCJ
				auto pSig = LoadSignal(name.c_str());
				if ( pSig )
				{
					pRoute->m_RouteSet.lxj.push_back(pSig);
				}
			}
		}
	}
}

// 解析雄安-其他联锁对象
void Parse_Route_Signal_Clear_ConditionXioa(IATSStateRoute::SIGNAL_CLEAR& sclr,LPCTSTR lpstr)
{
	if ( 0 == _tcsicmp(lpstr,_T("无")) || 0 == _tcsicmp(lpstr,_T("")))
	{
		return;
	}

	// push_back时去重
	auto functin2 = [&](ARRAY_TRACK& pArray,IATSStateTrack* ptr){
		auto it = std::find(pArray.begin(),pArray.end(),ptr);
		if (it == pArray.end())
		{
			pArray.push_back(ptr);
		}
	};

	auto functin3 = [&](ARRAY_SPK& pArray,IATSStateSPK* ptr){
		auto it = std::find(pArray.begin(),pArray.end(),ptr);
		if (it == pArray.end())
	{
		pArray.push_back(ptr);
	}
};

auto functin4 = [&](ARRAY_SIGNAL& pArray,IATSStateSignal* ptr){
	auto it = std::find(pArray.begin(),pArray.end(),ptr);
	if (it == pArray.end())
	{
		pArray.push_back(ptr);
	}
};

auto functin1 = [&](ARRAY_TRACK& pArray,WStr pStr,int m){
	auto na =  pStr.substr(0,m);
	char way = na.back();
	int bWay = 0;
	if(way == 'X'){
		bWay = 1;
	}
	else if(way == 'S'){
		bWay = 2;
	}

	CString temp2 = pStr.c_str();
	auto sId = _ttoi(temp2.Left(2));
	auto pStation = FindStation(sId);
	if(bWay == 1){
		auto tmp_array = pStation->GetDockXioa(false);// 下行
		WForStl(tmp_array){
			auto psd_track = (*it)->GetTrack();
			if(psd_track){
				//pArray.push_back(psd_track);
				functin2(pArray,psd_track);
			}
		}
	}
	else if(bWay == 2){
		auto tmp_array = pStation->GetDockXioa(true);// 上
		WForStl(tmp_array){
			auto psd_track = (*it)->GetTrack();
			if(psd_track){
				//pArray.push_back(psd_track);
				functin2(pArray,psd_track);
			}
		}
	}
	else{
		WStr psdName = na;
		if(-1 != psdName.find(_T("X"))){
			WReplace(psdName,_T("X"),_T("PSD"));
		}else if(-1 != psdName.find(_T("S"))){
			WReplace(psdName,_T("S"),_T("PSD"));
		}

		auto ptr = LoadDockXioa(psdName.c_str());
		if(ptr){
			auto psd_track = ptr->GetTrack();
			if(psd_track){
				//pArray.push_back(psd_track);
				functin2(pArray,psd_track);
			}
		}
	}
};

WStrVct vct;
WSeparate(_T('、'),lpstr,vct);
DealChineseCommas(vct);
auto psd_track = (IATSStateTrack*)0;
WForStl(vct)
{
	auto temp(*it);
	if(-1 != temp.find(_T("联络线xx信号机不同时开放"))){
		int a = 0;
	}
	else if(-1 != temp.find(_T("大兴机场"))){
		int a = 0;
	}
	else if ( -1 != temp.find(_T("不"))) //XFQ_xz不同时开放
	{
		auto m = temp.find(_T("不"));
		if ( -1 != m)
		{
			auto na = temp.substr(0,m);
			if ( 0 == _tcsicmp(na.c_str(),_T("JD1"))
				|| 0 == _tcsicmp(na.c_str(),_T("JD2"))
				|| 0 == _tcsicmp(na.c_str(),_T("JD3"))){
				continue;// 不处理车辆段的信号机
			}

			auto mtx = LoadSignalXioa(na.c_str());
			if ( mtx )
			{
				//sclr.mtx.push_back(mtx);
				functin4(sclr.mtx,mtx);
			}
		}
	}
	else if ( -1 != temp.find(_T("SPKS")))// 13站SPKS3
	{
		auto spk = LoadSPKXioa(temp.c_str());
		if ( spk )
		{
			//sclr.spk.push_back(spk);
			functin3(sclr.spk,spk);
		}
	}
	else if ( -1 != temp.find(_T("紧")))// 13站X1紧急关闭
	{
		auto m = temp.find(_T("紧"));
		if ( -1 != m)
		{
			functin1(sclr.esb,temp,m);
		}
	}
	else if ( -1 != temp.find(_T("PSD")))// 15站PSD1
	{
		auto ptr = LoadDockXioa(temp.c_str());
		if(ptr){
			auto psd_track = ptr->GetTrack();
			if(psd_track){
				//sclr.psd.push_back(psd_track);
				functin2(sclr.psd,psd_track);
			}
		}
	}
	else if ( -1 != temp.find(_T("扣")))// 13站X1扣车
	{
		auto m = temp.find(_T("扣"));
		if ( -1 != m)
		{
			functin1(sclr.kc,temp,m);
		}

	}
	else if(-1 != temp.find(_T("站联"))){
		// ?
	}
	else if(-1 != temp.find(_T("联络线"))){
		// ?
	}
}

}


void Parse_Route_Signal_Clear_Condition(IATSStateRoute::SIGNAL_CLEAR& sclr,LPCTSTR lpstr)
{
	if ( 0 == _tcsicmp(lpstr,_T("NA")) || 0 == _tcsicmp(lpstr,_T("")))
	{
		return;
	}


	WStrVct vct;
	WSeparate(_T(','),lpstr,vct);

	auto psd_track = (IATSStateTrack*)0;

	WForStl(vct)
	{
		auto temp(*it);

		if ( -1 != temp.find(_T("与"))) //不能x0107不能同时开放
		{
			auto m = temp.find(_T("不"));
			if ( -1 != m)
			{
				auto na = temp.substr(2,m-2);
				auto mtx = LoadSignal(na.c_str());
				ASSERT(mtx);
				if ( mtx )
				{
					sclr.mtx.push_back(mtx);
				}
			}
		}else if ( -1 != temp.find(_T("-ZF")))
		{//S0307-X0305-ZF
			//WReplace(temp,_T("-ZF"),_T(""));
			auto na = temp.substr(0,temp.size()-_tcslen(_T("-ZF")));
			auto rt = LoadRoute(na.c_str());
			ASSERT(rt);
			if ( rt)
			{
				sclr.zf.push_back(rt);
			}
		}else
		{
			WStrVct vct2;
			WSeparate(_T('-'),(*it).c_str(),vct2);
			//ASSERT(2 ==vct2.size());
			if (2 == vct2.size())
			{
				auto &type = vct2[1];
				auto &name = vct2[0];
				if ( -1 != type.find(_T("FDG")))
				{//G1305-FDG,G1305-FDGCA,G1305-FDGCR
					auto fd = LoadFD((*it).c_str());
					if ( fd )
					{
						sclr.fd.push_back(fd);
					}
				}else if ( -1 != type.find(_T("SPKS")))
				{//SPKS1002-SPKS
					auto spk = LoadSPK((*it).c_str());
					if ( spk )
					{
						sclr.spk.push_back(spk);
					}
				}else if ( -1 != type.find(_T("PSD")))
				{//G1304-PSD
					auto sec = LoadTrack(name.c_str());
					if ( sec )
					{
						sclr.psd.push_back(sec);
						psd_track = sec;
					}
				}else if ( -1 != type.find(_T("ESB")))
				{//G1304-ESB
					auto sec = LoadTrack(name.c_str());
					if ( sec )
					{
						sclr.esb.push_back(sec);
						psd_track = sec;
					}
				}else if ( -1 != type.find(_T("KC")))
				{//S2502-KC
					auto sig = LoadSignal(name.c_str());
					if ( sig )
					{
						if (psd_track)
						{
							sclr.kc.push_back(psd_track);
						}
					}
				}else if ( -1 != type.find(_T("Overlap")))
				{
					sclr.ov = true;
				}else if ( -1 != type.find(_T("TYTG")))
				{
					int a = 0;

				}else if ( -1 != type.find(_T("XCGZ")))
				{
					int a = 0;

				}else if ( -1 != type.find(_T("TYXC")))
				{
					int a = 0;
				}else if ( -1 != type.find(_T("XCJX")))
				{
					int a = 0;
				}else if ( -1 != type.find(_T("SC")))
				{//FJL1-SC
					auto pSig = LoadSignal(name.c_str());
					if ( pSig )
					{
						sclr.sc.push_back(pSig);
					}
				}else if ( -1 != type.find(_T("ZCJ")))
				{//S3707-LXJ,S3707-ZCJ
					auto pSig = LoadSignal(name.c_str());
					if ( pSig )
					{
						sclr.zcj.push_back(pSig);
					}

				}else if ( -1 != type.find(_T("LXJ")))
				{//S3707-LXJ,S3707-ZCJ
					auto pSig = LoadSignal(name.c_str());
					if ( pSig )
					{
						sclr.lxj.push_back(pSig);
					}
				}
				else
				{
					ASSERT(0);
				}
			}else
			{
				TRACE("格式不对: %s\n",temp.c_str());
			}
		}
	}
}

// 雄安-非CBTC的其他对象的解析
void Parse_Route_Signal_Clear_Non_CBTC_Othe_ConditionXioa(IATSStateRoute*pRoute,LPCTSTR lpstr)
{
	if ( 0 == _tcsicmp(lpstr,_T("无")) || 0 == _tcsicmp(lpstr,_T("")))
	{
		return;
	}

	Parse_Route_Signal_Clear_ConditionXioa(pRoute->m_SignalClearCBI,lpstr);
}

// 雄安-CBTC的其他对象的解析
void Parse_Route_Signal_Clear_CBTC_Othe_ConditionXioa(IATSStateRoute*pRoute,LPCTSTR lpstr)
{
	if ( 0 == _tcsicmp(lpstr,_T("无")) || 0 == _tcsicmp(lpstr,_T("")))
	{
		return;
	}

	Parse_Route_Signal_Clear_ConditionXioa(pRoute->m_SignalClearCTC,lpstr);
}


void Parse_Route_Signal_Clear_Non_CBTC_Othe_Condition(IATSStateRoute*pRoute,LPCTSTR lpstr)
{
	if ( 0 == _tcsicmp(lpstr,_T("NA")) || 0 == _tcsicmp(lpstr,_T("")))
	{
		return;
	}

	Parse_Route_Signal_Clear_Condition(pRoute->m_SignalClearCBI,lpstr);
}


//信号开放-CBTC其他条件, 如ESB, PSD,扣车, 关闭信号的折返进路是否办理等
void Parse_Route_Signal_Clear_CBTC_Other_Condition(IATSStateRoute*pRoute,LPCTSTR lpstr)
{
	if ( 0 == _tcsicmp(lpstr,_T("NA")) || 0 == _tcsicmp(lpstr,_T("")))
	{
		return;
	}

	Parse_Route_Signal_Clear_Condition(pRoute->m_SignalClearCTC,lpstr);
}

//信号灯显示-非CBTC->GREEN\YELLOW
int Parse_Signal_Aspect_Non_CBTC(LPCTSTR lpstr)
{
	if ( 0 == _tcsicmp(lpstr,_T("NA")) || 0 == _tcsicmp(lpstr,_T("")))
	{
		return ASPECT_ERROR;
	}
	if ( !_tcscmp(lpstr,_T("GREEN")))
	{
		return ASPECT_GREEN;
	}else if (!_tcscmp(lpstr,_T("YELLOW")))
	{
		return ASPECT_YELLOW;
	}else
{
	ASSERT(0);
}
return ASPECT_ERROR;
}

// lyc: 解析雄安显示的CBTC
int Parse_Signal_Aspect_Non_CBTC_Xioa(LPCTSTR lpstr)
{
	if ( 0 == _tcsicmp(lpstr,_T("NA")) || 0 == _tcsicmp(lpstr,_T("")))
	{
		return ASPECT_ERROR;
	}
	if ( !_tcscmp(lpstr,_T("L")))
	{
		return ASPECT_GREEN;
	}else if (!_tcscmp(lpstr,_T("U")))
	{
		return ASPECT_YELLOW;
	}else
	{
		ASSERT(0);
	}
	return ASPECT_ERROR;
}

//引导开放其他条件
void Parse_Route_Call_On_Other_Condition(IATSStateRoute*pRoute,LPCTSTR lpstr)
{
	if ( 0 == _tcsicmp(lpstr,_T("NA")) || 0 == _tcsicmp(lpstr,_T("")))
	{
		return;
	}

	WStrVct vct;
	WSeparate(_T(','),lpstr,vct);
	WForStl(vct)
	{
		auto temp(*it);
		if ( -1 != temp.find(_T("不能同时开放")))
		{
		}else if ( -1 != temp.find(_T("KC")))
		{

		}else if ( -1 != temp.find(_T("ZF")))
		{

			/*
			WReplace(temp,_T("-SPKS"));
			WReplace(temp,_T("SPKS"));
			pRoute->m_aSignal_Clear_Non_CBTC_CI_SPK.push_back(LoadDock(temp.c_str()));
			*/
	}
}

}

//进路中同向的区间信号机
void Parse_Route_Same_Direction_Space_Signals_in_the_Route(IATSStateRoute*pRoute,LPCTSTR lpstr)
{
	if ( 0 == _tcsicmp(lpstr,_T("NA")) || 0 == _tcsicmp(lpstr,_T("")))
	{
		return;
	}
}

//进路方向:X\S  1-S;2-X
int Parse_Way(LPCTSTR lpstr)
{
	if ( 0 == _tcsicmp(lpstr,_T("NA")) || 0 == _tcsicmp(lpstr,_T("")))
	{
		return 0;
	}
	if ( !_tcscmp(lpstr,_T("S")))
	{
		return WAY_UP;
	}else if ( !_tcscmp(lpstr,_T("X")))
	{
		return WAY_DN;
	}else
	{
		ASSERT(0);
	}

	//IATSStateTD

	return 0;
}


//备注
void Parse_Route_Remarks(IATSStateRoute*pRoute,LPCTSTR lpstr)
{
	if ( 0 == _tcsicmp(lpstr,_T("NA")) || 0 == _tcsicmp(lpstr,_T("")))
	{
		return;
	}
}


void Parse_Route(DB_Route* pDB)
{
	auto name = pDB->Route_Name.c_str();
	auto id = _ttoi(pDB->No.c_str());

	if (!_tcsicmp(name,_T("S8002-X8012")))
	{
		int a= 0;
	}

	auto pObj = LoadRoute(name);
	if (pObj)
	{
		if ( -1 !=  pDB->Route_Name.find("S0106-X0108"))
		{
			int a = 0;
		}


	CWTick t;

	//进路ID
	pObj->SetRouteID(id);

	//是否有折返功能: Y\N
	pObj->m_bEnabledZF = Parse_Bool(pDB->Turnback_Route.c_str());

	//始端信号
	pObj->m_pOriginalSignal = LoadSignal(pDB->Original_Signal.c_str());
	pObj->m_pOriginalSignal->AddRoute(pObj);

	//进路终端按钮
	pObj->m_pTerminalSignal = LoadSignal(pDB->Terminal_Signal.c_str());

	//进路锁闭的阻挡信号机(终端信号)
	pObj->m_pDestinationSignal = LoadSignal(pDB->Destination_Signal.c_str());
	pObj->m_pDestinationSignal->AddBackRoute(pObj);

	//非CBTC信号显示: GREEN\YELLOW
	pObj->m_nSignalAspect = Parse_Signal_Aspect_Non_CBTC(pDB->Signal_Aspect_Non_CBTC.c_str());

	//保护区段
	WStr Overlap(pDB->Destination_Signal);
	Overlap.insert(Overlap.begin(),_T('0'));
	pObj->m_pOverlap = LoadOverlapBase(Overlap.c_str());
	pObj->m_pOverlap->SetRoute(pObj);

	//CBTC信号显示: NA()

	//是否有扣车功能: Y\N
	pObj->m_bEnabledKC = Parse_Bool(pDB->Train_Hold.c_str());

	//是否为通过进路: Y\N
	pObj->m_bEnabledFR = Parse_Bool(pDB->Fleet_Route.c_str());

	//是否有引导进路: Y\N
	pObj->m_bEnabledYD = Parse_Bool(pDB->Call_On.c_str());

	//进路方向:X\S
	pObj->m_nTD = Parse_Way(pDB->Traffic_Direction.c_str());
	pObj->SetWay(pObj->m_nTD);
	pObj->m_pOriginalSignal->SetWay(pObj->GetWay());
	pObj->m_pDestinationSignal->SetWay(pObj->GetWay());


	//进路道岔防护
	SETTICK
		Parse_Route_Switch2(pObj,pDB->Switch_Normal.c_str(),pDB->Switch_Reverse.c_str());
	OUTTICK(STRTICK(Parse_Route_Switch2))

	//进路内方区段
	SETTICK
		Parse_RouteTrack(pObj,pDB->CI_Block_in_the_Route.c_str(),pDB->Switch_Normal.c_str(),pDB->Switch_Reverse.c_str());
	OUTTICK(STRTICK(CI_Block_in_the_Route))

		//侵限区段(基本都是GDXXXX,存在少量的<DXXXX>GDXXXX, 可以忽略不计,没必要用IATSStateProtectTrack,直接IATSStateTrack)
		if ( pDB->Fouling_Section.size() > 2)
		{
			//TRACE("----- %s\n",pDB->Fouling_Section.c_str());
		}
		SETTICK
			Parse_TrackArray(pObj->m_aFoulingSection,pDB->Fouling_Section.c_str());
		OUTTICK(STRTICK(Fouling_Section))

			//ATP侧防区段
			SETTICK
			Parse_Route_Fouling_ATP_Block(pObj,pDB->Fouling_ATP_Block.c_str());
		OUTTICK(STRTICK(Fouling_ATP_Block))

			//敌对进路
			SETTICK
			Parse_Route_Conflicting_Route(pObj,pDB->Conflicting_Route.c_str());
		OUTTICK(STRTICK(Conflicting_Route))

			//敌对防护
			SETTICK
		Parse_Route_Conflicting_Overlap(pObj,pDB->Conflicting_Overlap.c_str());
		OUTTICK(STRTICK(Conflicting_Overlap))

		//非CBTC区段出清
		SETTICK
		Parse_TrackArray(pObj->m_RouteSet.cq_cbi,pDB->Route_Set_Non_CBTC_CI_Block_Clear.c_str());
		OUTTICK(STRTICK(Route_Set_Non_CBTC_CI_Block_Clear))

		//CBTC区段出清
		SETTICK
		Parse_TrackArray(pObj->m_RouteSet.cq_ctc,pDB->Route_Set_CBTC_CI_Block_Clear.c_str());
		OUTTICK(STRTICK(Route_Set_CBTC_CI_Block_Clear))


		//进路建立其他条件
		SETTICK
		Parse_Route_Route_Set_Other_Condition(pObj,pDB->Route_Set_Other_Condition.c_str());
		OUTTICK(STRTICK(Route_Set_Other_Condition))


		//信号开放非cBTC区段出清
		SETTICK
		Parse_TrackArray(pObj->m_SignalClearCBI.cq,pDB->Signal_Clear_Non_CBTC_CI_Block_Clear.c_str());
		OUTTICK(STRTICK(Signal_Clear_Non_CBTC_CI_Block_Clear))


		//信号开放非cBTC防护区段出清
		SETTICK
		Parse_TrackArray(pObj->m_SignalClearCBI.cq,pDB->Signal_Clear_Non_CBTC_Protection_Section_Clear.c_str());
		OUTTICK(STRTICK(Signal_Clear_Non_CBTC_Protection_Section_Clear))


		//信号开放非cBTC其他条件

		if (pDB->Signal_Clear_Non_CBTC_Othe_Condition.size() > 120)
		{
			int a= 0;
		}

		if ( -1 !=  pDB->Route_Name.find("S0106-X0108"))
		{//特殊处理, 去掉跨线保护区段
			WReplace(pDB->Signal_Clear_Non_CBTC_Othe_Condition,_T(",\nS033704-Overlap"),_T(""));
		}

		SETTICK
			Parse_Route_Signal_Clear_Non_CBTC_Othe_Condition(pObj,pDB->Signal_Clear_Non_CBTC_Othe_Condition.c_str());
		OUTTICK(STRTICK(Signal_Clear_Non_CBTC_Othe_Condition))
	if ( t.Get(0) > 10)
	{
		auto n = pDB->Signal_Clear_Non_CBTC_Othe_Condition.size();
		int a= 0;
	}


	//CBTC模式下开放此信号需要出清的进路内方区段 (不包含侵限区段)
	SETTICK
		Parse_TrackArray(pObj->m_SignalClearCTC.cq,pDB->Signal_Clear_CBTC_CI_Block_Clear.c_str());
	OUTTICK(STRTICK(Signal_Clear_CBTC_CI_Block_Clear))


	//CBTC模式下开放信号的其他条件, 如ESB, PSD,扣车, 关闭信号的折返进路是否办理等
	SETTICK
		Parse_Route_Signal_Clear_CBTC_Other_Condition(pObj,pDB->Signal_Clear_CBTC_Other_Condition.c_str());
	OUTTICK(STRTICK(Signal_Clear_CBTC_Other_Condition))

	//折返区段
	SETTICK
		Parse_TurnbackSection(pObj->m_aTurnbackSection,pDB->Turnback_Section.c_str());
	OUTTICK(STRTICK(Turnback_Section))


	//引导开放其他条件
	SETTICK
		Parse_Route_Call_On_Other_Condition(pObj,pDB->Call_On_Other_Condition.c_str());
	OUTTICK(STRTICK(Call_On_Other_Condition))

	//进路中同向的区间信号机
	SETTICK
		Parse_Route_Same_Direction_Space_Signals_in_the_Route(pObj,pDB->Same_Direction_Space_Signals_in_the_Route.c_str());
	OUTTICK(STRTICK(Same_Direction_Space_Signals_in_the_Route))

	//进路始端信号机外方第一区段
	SETTICK
		Parse_ProtectTrackArray(pObj->m_aSectionOutsideRoute,pDB->CI_Block_Before_the_Route_Original_Signal.c_str());
	OUTTICK(STRTICK(CI_Block_Before_the_Route_Original_Signal))

	//备注
	SETTICK
		Parse_Route_Remarks(pObj,pDB->Remarks.c_str());
	OUTTICK(STRTICK(Remarks))


	auto pFirst = pObj->GetFirstTrack();// 第一个轨道
	auto pLast = pObj->GetLastTrack();// 第二个轨道

	if (WAY_DN == pObj->GetWay())
	{
		if (pFirst)
		{// 如果是下行进路, 始端信号机挂在第一根轨道左侧
			pFirst->SetLeftSignal(pObj->GetStart());
		}

		if (pLast)
		{
			pLast->SetRightSignal(pObj->GetDestination());
		}
	}else
	{
		if (pFirst)
		{
			pFirst->SetRightSignal(pObj->GetStart());
		}

		if (pLast)
		{
			pLast->SetLeftSignal(pObj->GetDestination());
		}
	}
}
}


int Parse_Switch_Type(LPCTSTR lpstr)
{
	if(!_tcscmp(lpstr,_T("DD")))
	{
		return 1;
	}else if (!_tcscmp(lpstr,_T("SD")))
	{
		return 2;
	}else if (!_tcscmp(lpstr,_T("DX")))
	{
		return 3;
	}
	return 0;
}

void Parse_Switch(DB_Switch*pDB)
{
	auto name = pDB->Switch.c_str();
	auto pInfo = LoadSwitch(name);// 创建道岔
	ASSERT(pInfo);

	// 找到道岔所属轨道
	auto pTrack = LoadTrack(pDB->CI_Block_of_the_Switch.c_str());
	if (pTrack)
	{
		// 道岔和轨道, 关联
		pInfo->SetTrack(pTrack);
		pTrack->SetSwitch(pInfo);
	}else
	{
		int a = 0;
	}


	auto fn = [&](IATSStateSwitch::CONFIG*nr,LPCTSTR Switch_Type,LPCTSTR Called_by_Overlap,LPCTSTR Related_Switch,LPCTSTR Deadlocking_Block)
	{
		if(!nr->init)
		{
			nr->type = Parse_Switch_Type(pDB->Switch_Type.c_str());// 解析道岔类型
			WStrVct vct;
			WSeparate(_T(','),Called_by_Overlap,vct);// 由防护进路控制,分割
			WForStl(vct)
			{
				if ( !(*it).empty() && (*it)!= _T("NA") )
				{
					auto p = LoadSignal((*it).c_str());// 不是NA, 这个是信号机?
					if (p)
					{
						nr->overlap.push_back(p);// 记录防护信号机
					}
				}
			}
			vct.clear();
			WSeparate(_T(','),Related_Switch,vct);// 相关道岔,分割
			WForStl(vct)
			{
				if ( !(*it).empty() && (*it)!= _T("NA") )
				{
					auto p = LoadSwitch((*it).c_str());
					if (p)
					{
						nr->related.push_back(p);// 记录关联道岔
					}
				}
			}

			vct.clear();
			WSeparate(_T(','),Deadlocking_Block,vct);// 死锁区段, 分割
			WForStl(vct)
			{
				auto gd(*it);
				auto n = (*it).find(_T("-"));
				if (-1 != n)
				{
					gd = (*it).substr(0,n);// GD0106-NG变成GD0106
				}
				auto p = LoadTrack(gd.c_str());
				if (p)
				{
					nr->deadlock.push_back(p);// 记录死锁区段/轨道
				}
			}

			nr->init = true;
		}
	};

	// 让这个道岔的上下行信息结构体, 记录
	auto pSwitch = (IATSStateSwitch*)pInfo;
	if ( pSwitch )
	{
		if (-1 != pDB->Position_of_the_Switch_Called.find(_T("Normal to Reverse")))// 定位
		{
			fn(&pSwitch->m_dwInfo,pDB->Switch_Type.c_str(),pDB->Called_by_Overlap.c_str(),pDB->Related_Switch.c_str(),pDB->Deadlocking_Block.c_str());

		}else if (-1 != pDB->Position_of_the_Switch_Called.find(_T("Reverse to Normal")))// 反位
		{
			fn(&pSwitch->m_fwInfo,pDB->Switch_Type.c_str(),pDB->Called_by_Overlap.c_str(),pDB->Related_Switch.c_str(),pDB->Deadlocking_Block.c_str());
		}

	}
}

void Parse_TD_Route_Name(IATSStateTD*pRoute,LPCTSTR lpstr)
{
	if ( 0 == _tcsicmp(lpstr,_T("NA")) || 0 == _tcsicmp(lpstr,_T("")))
	{
		return;
	}
}


void Parse_TD_Inner_TDJ_setting(IATSStateTD*pRoute,LPCTSTR lpstr)
{
	if ( 0 == _tcsicmp(lpstr,_T("NA")) || 0 == _tcsicmp(lpstr,_T("")))
	{
		return;
	}
}
//格式: GD0405-FG-STD,GD0405-RG-STD, GD0403-RG-STD,  GD0403-FG-STD,G040
//STD-上行; XTD-下行
void Parse_TD_Inner_TD_setting(IATSStateTD*pTD,LPCTSTR lpstr)
{
	if ( 0 == _tcsicmp(lpstr,_T("NA")) || 0 == _tcsicmp(lpstr,_T("")))
	{
		return;
	}

	if ( 0 == _tcsicmp(pTD->GetRoute()->GetName(),_T("X2806-S2808")))
	{
		int a = 0;
	}

	WStrVct vct;
	WSeparate(_T(','),lpstr,vct);
	std::map<WStr,int> mCnt;
	WForStl(vct)
	{
		WStrVct vct2;
		WSeparate(_T('-'),(*it).c_str(),vct2);
		if (vct2.size()==3)
		{
			auto tf = mCnt.find(vct2[0]);
			if ( tf == mCnt.end() )
			{
				if ( vct2[1] != _T("FG"))
				{
					pTD->AddNR(vct2[0].c_str());
				}
				mCnt[vct2[0]] = 1;
			}else
			{
				tf->second++;
			}
		}
	}
}

void Parse_TD_COE_TDJ_Setting(IATSStateTD*pTD,LPCTSTR lpstr)
{
	if ( 0 == _tcsicmp(lpstr,_T("NA")) || 0 == _tcsicmp(lpstr,_T("")))
	{
		return;
	}

	WStrVct vct;
	WSeparate(_T(','),lpstr,vct);
	WForStl(vct)
	{
		auto temp(*it);
		WReplace(temp,_T("-STD"),_T(""));
		WReplace(temp,_T("-XTD"),_T(""));

		auto sec = LoadTrack(temp.c_str());
		ASSERT(sec);
		if ( sec)
		{
			pTD->m_aTurnbackSection.push_back(sec);
		}
	}
}


void Parse_TD(DB_TD*pDB)
{
	auto pRoute = LoadRoute(pDB->Route_Name.c_str());
	if (!pRoute)
	{
		TRACE(_T("TD %d 缺少进路%s\n"),_ttoi(pDB->No.c_str()),pDB->Route_Name.c_str());
		return;
	}

	std::map<WStr,WStrVct> mts;
	WStrVct vct;
	WSeparate(_T(','),pDB->Inner_TD_setting.c_str(),vct);
	WForStl(vct)
	{
		WStrVct vct2;
		WSeparate(_T('-'),(*it).c_str(),vct2);
		if (vct2.size() == 3 )
		{
			mts[vct2[0]].push_back(vct2[1]);
		}
	}

	auto way = pRoute->GetWay();
	WForStl(mts)
	{
		auto bFG = it->second[0]==_T("FG");
		auto nTD = bFG?way:(WAY_UP+WAY_DN-way);

		auto pTrack = FindStateObj(IATSStateTrack,it->first.c_str());
		if (pTrack)
		{
			auto pSwitch = pTrack->GetSwitch();
			if (pSwitch)
			{
				if (pSwitch->GetTD() != nTD)
				{
					pSwitch->SetTD(nTD);
					static int count = 0;
					count++;
					//TRACE("████████████████████ %3d\t%s\t%s\n",count,pSwitch->GetName(),nTD==WAY_UP?_T("<"):_T(">"));
				}
			}
		}
	}


/*

if ( pRoute->m_pTD)
{
TRACE(_T("TD %d 重复\n"),_ttoi(pDB->No.c_str()));
return;
}

return;

auto name = pDB->Route_Name.c_str();
auto id = _ttoi(pDB->No.c_str());
auto pInfo = FindStateObj(IATSStateTD,name);
if (!pInfo)
{
	pInfo = CREATE_STATEOBJ2<IATSStateTD>(name,id);
	pInfo->SetRoute(pRoute);
	Parse_TD_Inner_TD_setting(pInfo,pDB->Inner_TD_setting.c_str());
}


*/

int a= 0;
}


void Parse_Param(DB_PARAM*pDB)
{
	auto pInfo = FindIfStateObj(IATSStateParam,ptr,
	{
		return !!ptr;
	});

	if (!pInfo)
	{
		pInfo = CREATE_STATEOBJ2<IATSStateParam>(_T(""),0);
	}

	pInfo->AddParam(_ttoi(pDB->No.c_str()),pDB->Time_Abbreviation.c_str(),pDB->Specific_Time_Value.c_str(),pDB->Time_Name.c_str(),pDB->Remarks.c_str());
}


void Parse_Param(IATSStateParam * pInfo , DB_PARAM*pDB)
{
	if (pInfo)
	{
		pInfo->AddParam(_ttoi(pDB->No.c_str()),pDB->Time_Abbreviation.c_str(),pDB->Specific_Time_Value.c_str(),pDB->Time_Name.c_str(),pDB->Remarks.c_str());
	}
}

// 站台解析
void Parse_PSD(DB_PSD*pDB)
{
	auto pInfo = LoadDock(pDB->Remarks.c_str());
	if (pInfo)
	{
		//pInfo->SetLabel()
		auto pStation = pInfo->GetStation();
		if (pStation)
		{
			auto way = _ttoi(pDB->Remarks.substr(5,2).c_str())%2;
			pInfo->SetDesignation(pDB->Designation.c_str());
			if (0 == way%2)
			{//上行为双数
				pInfo->SetLabel(WFmt(_T("%s-上行站台"),pStation->GetLabel()).c_str());
				pInfo->SetWay(WAY_UP);
				pStation->SetDock(true,pInfo);
			}else
			{//下行为双数
				pInfo->SetLabel(WFmt(_T("%s-下行站台"),pStation->GetLabel()).c_str());
				pInfo->SetWay(WAY_DN);
				pStation->SetDock(false,pInfo);
			}

			auto pTrack = LoadTrack(pDB->CI_Block_of_Platform.c_str());
			if ( pTrack )
			{
				// 将站台? 屏蔽门和轨道关联起来
				pInfo->SetTrack(pTrack);
				pTrack->SetDock(pInfo);
			}
		}
	}
}

void Parse_SPK(DB_SPK*pDB)
{
	auto pInfo = LoadSPK(pDB->Designation.c_str());
	if (pInfo)
	{
		auto sec = LoadTrack(pDB->CI_Block_of_SPKS.c_str());
		ASSERT(sec);
		if ( sec )
		{
			pInfo->SetTrack(sec);
		}
	}
}

IATSStateDcid* LoadDcid(LPCTSTR Dcid)
{
	auto pInfo = FindStateObj(IATSStateDcid,Dcid);
	if (!pInfo)
	{
		int Id=0,StationId=0,InterlockId=0;

		WStr str = Dcid;
		if (str.size()==6)
			str.erase(0,2);

		StationId = _ttoi(str.substr(0,2).c_str());
		auto pStation = FindStation(StationId);

		if (pStation)
		{
			InterlockId = pStation->GetStationId();
		}
		pInfo = CREATE_STATEOBJ2<IATSStateDcid>(Dcid,Id,pStation);
		WStr track = Dcid;
		track.erase(0,2);
		track.insert(0,_T("G"));
		auto pTrack = LoadTrack(track.c_str());
		ASSERT(pTrack);
		pInfo->SetTrack(pTrack);
		pTrack->SetDcid(pInfo);
	}
	return pInfo;
}

IATSStateRoute * LoadRoute(LPCTSTR lpName)
{
	auto pInfo = FindStateObj(IATSStateRoute,lpName);
	if (!pInfo)
	pInfo = CREATE_STATEOBJ2<IATSStateRoute>(lpName,0);
	auto v = *(TCHAR*)lpName;
	if (v==_T('X'))
		pInfo->m_nTD = WAY_DN;
	else
		pInfo->m_nTD = WAY_UP;
	pInfo->m_nSignalAspect = ASPECT_GREEN;
}
return pInfo;
}

bool IsParseRoute(LPCTSTR lpName)
{
	std::vector<LPCTSTR> vecRoute;
	vecRoute.push_back(_T("F7_DSBDS至XQ15_YQLK"));
	vecRoute.push_back(_T("F1_ZG至JD1"));
	vecRoute.push_back(_T("F1_ZG至JD2"));
	vecRoute.push_back(_T("F2_ZG至JD2"));
	vecRoute.push_back(_T("XFQ9_YQLK至XFQ_DSBDS"));
	vecRoute.push_back(_T("SQ16_YQLK至SQ_DSBDS"));
	vecRoute.push_back(_T("F13_DSBDS至F7_DSBDS"));
	vecRoute.push_back(_T("F8_DSBDS至F6_DSBDS"));
	vecRoute.push_back(_T("F14_DSBDS至F8_DSBDS"));
	vecRoute.push_back(_T("F11_YQLK至F13_YQLK (JXKXYQL) "));
	vecRoute.push_back(_T("F12_YQLK至F14_YQLK (JXKXYQL) "));

	// find_if: 遍历每个元素, 用lstrcmp比较字符串内容
	auto it = std::find_if(vecRoute.begin(), vecRoute.end(), [&](LPCTSTR strItem) {
		// lstrcmp返回0代表两个字符串串完全相等
		return lstrcmp(strItem, lpName) == 0;
	});
	return it != vecRoute.end();
}

IATSStateRoute * LoadRouteXioa(LPCTSTR lpName)
{
	// lyc:不处理一些进路
	if(IsParseRoute(lpName)){
		return nullptr;
	}
	if(_tcscmp(lpName,_T("Z2_XA至")) == 0){
		int a = 0;
	}

	auto pInfo = FindStateObj(IATSStateRoute,lpName);
	if (!pInfo)
	{
		pInfo = CREATE_STATEOBJ2<IATSStateRoute>(lpName,0);
		auto v = *(TCHAR*)lpName;
		// 方向: 第一个字符是 x == 下行
		if (v==_T('X'))
			pInfo->m_nTD = WAY_DN;
		else
			pInfo->m_nTD = WAY_UP;
		pInfo->m_nSignalAspect = ASPECT_GREEN;// 默认绿灯
	}
	return pInfo;
}

IATSStateSwitch* LoadSwitch(LPCTSTR lpName)
{
	WStr name(lpName);
	if ( -1 !=  name.find(_T("GD")))
	{//映射
		name = s_ptr->GDtoDC(lpName);
	}

	auto gd = s_ptr->DCtoGD(lpName);
	if (gd)
	{
		int a= 0;
	}

	if (!_tcsicmp(lpName,"D1K1"))
	{
		int a= 0;
	}
	if ( name.empty())
	{
		TRACE(_T("缺失 %6s 道岔\n"),lpName);
		return 0;
	}

	if ( WReplace(name,_T("("),_T("")) > 0)
	{
		WReplace(name,_T(")"),_T(""));
	}

	if ( name =="D8001")
	{
		int a= 0;
	}

	auto pInfo = FindStateObj(IATSStateSwitch,name.c_str());
	if ( !pInfo )
	{
	int Id=0,StationId=0,InterlockId=0;
	StationId = _ttoi(name.substr(1,2).c_str());
	auto pStation = FindStation(StationId);
	if (pStation)
	{
		InterlockId = pStation->GetInterlockId();
	}else
	{
		ASSERT(0);
	}
	pInfo = CREATE_STATEOBJ2<IATSStateSwitch>(name.c_str(),Id,pStation);
}


return pInfo;
}


IATSStateTrack* LoadTrack(LPCTSTR lpName)
{
	if (_tcsstr(lpName,_T("GD")))
	{
		INT A = 0;
	}
	if(!_tcsicmp(lpName,_T("110203")))
	{
		INT A = 0;
	}

	auto pInfo = FindStateObj(IATSStateTrack,lpName);
	if ( !pInfo )
	{
		int Id=0,StationId=0,InterlockId=0;
		CString name(lpName);

		if(_tcsstr(lpName,_T("GD")))// 道岔
			StationId = _ttoi(name.Mid(2,2));
		else// 普通轨道
			StationId = _ttoi(name.Mid(1,2));

		auto pStation = FindStation(StationId);
		if (pStation)
		{
			InterlockId = pStation->GetInterlockId();
		}else
		{
			//ASSERT(0);
		}

		pInfo = CREATE_STATEOBJ2<IATSStateTrack>(name,Id,pStation);
	}

	return pInfo;
}

// 格式: 7G_XAHZL
IATSStateTrack* LoadTrackXioa(LPCTSTR lpName)
{
	if(_tcscmp(_T("3G_DWZT"),lpName) == 0){
		int a = 0;
	}
	WStrVct vct;
	WSeparate(_T('_'),lpName,vct);
	ASSERT(vct.size() == 2);// 限制格式

	// 7G_XA
	auto SwitchName = vct[0].c_str();// 7G
	auto Label = vct[1].c_str();// XA

	auto pInfo = FindStateObj(IATSStateTrack,lpName);
	if (!pInfo)
	{
		int Id=0,StationId=0,InterlockId=0;
		CString name(lpName);
		auto pStation = FindStation(Label);
		if ( pStation )
		{
			InterlockId = pStation->GetInterlockId();
		}else
		{
			ASSERT(0);
		}
		pInfo = CREATE_STATEOBJ2<IATSStateTrack>(name,Id,pStation);
	}
	return pInfo;
}


IATSStateLogicTrack* LoadLogicTrackXioa(IATSStateTrack * pTrack,bool bDW)
{
	auto pRouteTrack = FindIfStateObj(IATSStateLogicTrack,ptr,
	{
		return 0==_tcscicmp(pTrack->GetName(),ptr->GetName()) && ptr->IsDW()==bDW;
	});

	if (!pRouteTrack)
	{
		pRouteTrack = CREATE_STATEOBJ2<IATSStateLogicTrack>(pTrack->GetName(),pTrack->GetID(),pTrack->GetStaPtr());
		pRouteTrack->Init(pTrack,bDW);
	}
	return pRouteTrack;
}


IATSStateLogicTrack* LoadLogicTrackXioa(LPCTSTR na,bool bDW)
{
	if(!_tcsicmp(na,"7DG_XAHZL")){
		int a = 0;
	}

	auto pTrack = LoadTrackXioa(na);// 7DG_XAHZL
	if (pTrack)
	{
		return LoadLogicTrackXioa(pTrack,bDW);// 定位, 反位也是查找条件
	}
	return 0;
}

IATSStateLogicTrack* LoadLogicTrack(LPCTSTR na,bool bDW)
{
	auto pTrack = LoadTrack(na);
	if (pTrack)
	{
		return LoadLogicTrack(pTrack,bDW);
	}
	return 0;
}

IATSStateLogicTrack* LoadLogicTrack(IATSStateTrack * pTrack,bool bDW)
{
	auto pRouteTrack = FindIfStateObj(IATSStateLogicTrack,ptr,
	{
		return 0==_tcscicmp(pTrack->GetName(),ptr->GetName()) && ptr->IsDW()==bDW;
	});

	if (!pRouteTrack)
	{
		pRouteTrack = CREATE_STATEOBJ2<IATSStateLogicTrack>(pTrack->GetName(),pTrack->GetID(),pTrack->GetStaPtr());
		pRouteTrack->Init(pTrack,bDW);
	}

	return pRouteTrack;
}


IATSStateDock* LoadDockXioa(LPCTSTR lpName)
{
	if(-1 != _tcscmp(lpName,_T("11站PSD1"))){
		int a = 0;
	}

	auto pInfo = FindStateObj(IATSStateDock,lpName);
	if ( !pInfo )
	{
		int Id=0,StationId=0,InterlockId=0;
		CString name(lpName);
		StationId = _ttoi(name.Left(2));

		auto pStation = FindStation(StationId);
		if ( pStation )
		{
			InterlockId = pStation->GetInterlockId();
		}else
		{
			//ASSERT(0);
		}

		pInfo = CREATE_STATEOBJ2<IATSStateDock>(name,Id,pStation);
		pInfo->SetStation(pStation);
	}
	return pInfo;
}


IATSStateDock* LoadDock(LPCTSTR lpName)
{


	auto pInfo = FindStateObj(IATSStateDock,lpName);
	if ( !pInfo )
	{
		int Id=0,StationId=0,InterlockId=0;
		CString name(lpName);
		StationId = _ttoi(name.Mid(3,2));
		if (_tcslen(name)==9)//跨线PSD033701
			StationId = _ttoi(name.Mid(5,2));

		auto pStation = FindStation(StationId);
		if ( pStation )
		{
			InterlockId = pStation->GetInterlockId();
		}else
		{
			//ASSERT(0);
	}

	pInfo = CREATE_STATEOBJ2<IATSStateDock>(name,Id,pStation);
	pInfo->SetStation(pStation);
}
return pInfo;
}

// 格式: 3G_XAHZL
IATSStateDock* LoadVirtualDockXioa(LPCTSTR lpName,int way, LPCTSTR type,LPCTSTR label)
{
	auto pInfo = FindStateObj(IATSStateDock,lpName);
	if ( !pInfo )
	{
		int Id=0,StationId=0,InterlockId=0;
		CString name(lpName);
		WStrVct vct;
		WSeparate(_T('_'),lpName,vct);
		ASSERT(vct.size() == 2);

		auto SwitchName = vct[0].c_str();
		auto Station_Label = vct[1].c_str();
		auto pStation = FindStation(Station_Label);
		ASSERT(pStation);

		pInfo = CREATE_STATEOBJ2<IATSStateDock>(name,Id,pStation);

		pInfo->SetDockType(type);
		pInfo->SetLabel(label);
		pInfo->SetStation(pStation);
		auto pTrack = LoadTrackXioa(lpName);
		if (pTrack)
		{
			pTrack->SetDock(pInfo);
		}
		pInfo->SetTrack(pTrack);
		pInfo->SetWay(way);
	}
	return pInfo;
}


IATSStateDock* LoadVirtualDock(LPCTSTR lpName,int way, LPCTSTR type,LPCTSTR label)
{
	auto pInfo = FindStateObj(IATSStateDock,lpName);
	if (!pInfo)
	{
		int Id=0,StationId=0,InterlockId=0;
		CString name(lpName);
	StationId = _ttoi(name.Mid(1,2));
	auto pStation = FindStation(StationId);
	if ( pStation )
	{
		InterlockId = pStation->GetInterlockId();
	}else
	{
		//ASSERT(0);
	}

	pInfo = CREATE_STATEOBJ2<IATSStateDock>(name,Id,pStation);
	pInfo->SetDockType(type);
	pInfo->SetLabel(label);
	pInfo->SetStation(pStation);
	auto pTrack = LoadTrack(lpName);
	if (pTrack)
	{
		pTrack->SetDock(pInfo);
	}
	pInfo->SetTrack(pTrack);
	pInfo->SetWay(way);

}
return pInfo;
}


IATSStateSPK* LoadSPK(LPCTSTR lpName)
{
	if (!lpName || 0 == _tcsicmp(lpName,_T("")))
	{
		return 0;
	}

	WStr str = lpName;
	auto n = str.find(_T("-"));
	if (-1 != n)// 删除-后面所有字符
	{
		str.erase(n,-1);
	}

	auto pInfo = FindStateObj(IATSStateSPK,str.c_str());
	if ( !pInfo )
	{
		CString name(str.c_str());
		int Id=0,StationId=0,InterlockId=0;
		StationId = _ttoi(name.Mid(4,2));
		auto pStation = FindStation(StationId);
		if ( pStation )
		{
			InterlockId = pStation->GetInterlockId();
		}else
		{
			OutputDebugString(WFmt(_T("※※※※LoadSPK: %s\n"),name).c_str());
			//ASSERT(0);
		}
	pInfo = CREATE_STATEOBJ2<IATSStateSPK>(name,Id,pStation);
	}
	return pInfo;
}

// 格式: 11站SPKS1
IATSStateSPK* LoadSPKXioa(LPCTSTR lpName)
{
	if (!lpName || 0 == _tcsicmp(lpName,_T("")))
	{
		return 0;
	}
	if (0 == _tcsicmp(lpName,_T("大兴机场站SPKS1")))
	{
		int a = 0;
		return nullptr;
	}
	if (0 == _tcsicmp(lpName,_T("大兴机场站SPKS2")))
	{
		int a = 0;
		return nullptr;
	}

	WStr str = lpName;
	auto pInfo = FindStateObj(IATSStateSPK,str.c_str());
	if ( !pInfo )
	{
		CString name(str.c_str());
		int Id=0,StationId=0,InterlockId=0;

		StationId = _ttoi(name.Left(2));
		auto pStation = FindStation(StationId);
		if ( pStation )
		{
			InterlockId = pStation->GetInterlockId();
		}else
		{
			//OutputDebugString(WFmt(_T("※※※※LoadSPK: %s\n"),name).c_str());
			ASSERT(0);
		}
		pInfo = CREATE_STATEOBJ2<IATSStateSPK>(name,Id,pStation);
	}
	return pInfo;
}
IATSStateZC* LoadZC(LPCTSTR lpName)
{
	if (!lpName || 0 == _tcsicmp(lpName,_T("")))
	{
		return 0;
	}

	auto pInfo = FindStateObj(IATSStateZC,lpName);
	if ( !pInfo )
	{
		CString name(lpName);
		int id=0;
		auto c = name.GetAt(name.GetLength()-1);// ZC1
		id = c-'0';// 1
		pInfo = CREATE_STATEOBJ2<IATSStateZC>(name,id);
	}
	return pInfo;
}


IATSStateFD* LoadFD(LPCTSTR lpName)
{
	auto name = lpName;
	auto pInfo = FindStateObj(IATSStateFD,lpName);
	if (!pInfo)
	{

	}
	return pInfo;
}

IATSStateStation* LoadStation(DB_Station* pDB)
{
	auto pInfo = FindStateObj(IATSStateStation,pDB->Name);
	if ( !pInfo )
	{
		int Id=0,StationId=0,InterlockId=0;
		CString name(pDB->Name);
		bool bInterlock = false;

		Id = pDB->Id;
		StationId = pDB->StationId;
		InterlockId = pDB->InterlockId;
		bInterlock = !!pDB->Type;

		pInfo = CREATE_STATEOBJ2<IATSStateStation>(name,Id);
		//pInfo->SetStationType(pDB->Type);
		pInfo->SetLabel(pDB->Label);
		//pInfo->SetTurnbackType(pDB->TurnbackType);

		auto pZC = LoadZC(pDB->ZoneControl);
		if ( pZC)
		{
			pZC->AddStation(pInfo);
			pInfo->SetZC(pZC);
		}

		auto pUpDock = LoadDock(pDB->UpDock);
		auto pDnDock = LoadDock(pDB->DnDock);
		pInfo->SetDock(!!1,pUpDock);
		pInfo->SetDock(!!0,pDnDock);


		auto pUpTrack = LoadTrack(pDB->UpTrack);
		auto pDnTrack = LoadTrack(pDB->DnTrack);

		if(pUpTrack)
		{
			pUpTrack->SetDock(pUpDock);
			WStr na = pUpTrack->GetName();
			na.erase(0,1);
			pUpDock->SetSPK(LoadSPK(WFmt(_T("SPKS%sESA"),na.c_str()).c_str()));
		}

		if(pDnTrack)
		{
			pDnTrack->SetDock(pDnDock);
			WStr na = pDnTrack->GetName();
			na.erase(0,1);
			pDnDock->SetSPK(LoadSPK(WFmt(_T("SPKS%sESA"),na.c_str()).c_str()));
		}

		pUpDock->SetTrack(pUpTrack);
		pDnDock->SetTrack(pDnTrack);

		pUpDock->SetLabel(WFmt(_T("%s-上行站台"),pDB->Label).c_str());
		pUpDock->SetDockType(_T("大站台"));
		pDnDock->SetLabel(WFmt(_T("%s-下行站台"),pDB->Label).c_str());
		pDnDock->SetDockType(_T("大站台"));
	}
	return pInfo;
}

// 加载信号机
// 格式: F9_DWZT
IATSStateSignal* LoadSignalXioa(LPCTSTR lpName)
{
	// 处理一下信号机名字: F9_DWZT
	WStrVct vct;
	WSeparate(_T('_'),lpName,vct);
	ASSERT(vct.size()==2);
	auto SignalName = vct[0].c_str();// F9
	auto Label = vct[1].c_str();// DWZT

	auto pInfo = FindStateObj(IATSStateSignal,lpName);
	if (!pInfo)
	{
		int Id=0,StationId=0,InterlockId=0;
		CString name(lpName);

		auto pStation = FindStation(Label);
		if ( pStation )
		{
			InterlockId = pStation->GetInterlockId();
		}else
		{
			ASSERT(0);
		}
		pInfo = CREATE_STATEOBJ2<IATSStateSignal>(name,Id,pStation);

		// 在后面设置进路方向时, 同时设置了进路方向
		//auto way = _tcsstr(lpName,_T("X"))?WAY_DN:WAY_UP;
		//pInfo->SetWay(way);

	}
	return pInfo;
}

IATSStateSignal* LoadSignal(LPCTSTR lpName)
{
	auto pInfo = FindStateObj(IATSStateSignal,lpName);
	if (!pInfo)
	{
		int Id=0,StationId=0,InterlockId=0;
		CString name(lpName);
		StationId = _ttoi(name.Mid(1,2));
		auto pStation = FindStation(StationId);
		if ( pStation )
		{
			InterlockId = pStation->GetInterlockId();
		}else
		{
			//ASSERT(0);
		}
		pInfo = CREATE_STATEOBJ2<IATSStateSignal>(name,Id,pStation);
		auto way = _tcsstr(lpName,_T("S"))?WAY_UP:WAY_DN;
		pInfo->SetWay(way);
	}
	return pInfo;
}

// 创建敌对信号机对象
// 格式: <7_XA,9_XA>F5_XA
// <8XA,(10XA)>SC_XA
// F3_DWZT
IATSStateSignalConflict* LoadSignalConflict(LPCTSTR lpName)
{
	if ( 0 == _tcscmp(lpName,_T("<(1_ZG)>F1_ZG")))
	{
		int a = 0;
	}

	// 处理一下信号机名字: F9_DWZT 或者是 <7_XA,9_XA>F5_XA
	WStrVct vct;
	WSeparate(_T('_'),lpName,vct);
	if(vct.size() >= 2){
		//auto SignalName = vct[0].c_str();// F9
		auto Label = vct.back().c_str();// DWZT

		auto pInfo = FindStateObj(IATSStateSignalConflict,lpName);
		if (!pInfo)
		{
			int Id=0,StationId=0,InterlockId=0;
			CString name(lpName);
			// StationId = _ttoi(name.Mid(1,2));

			auto pStation = FindStation(Label);
			if ( pStation )
			{
				InterlockId = pStation->GetInterlockId();
			}else
			{
				int a = 0;// 原始数据有问题
				return nullptr;
				//ASSERT(0);
			}
			pInfo = CREATE_STATEOBJ2<IATSStateSignalConflict>(name,Id,pStation);
			InitConflictSignal(pInfo,lpName);
		}
		return pInfo;
	}
	return nullptr;
}

// 格式<D0401*D0403>GD0405
IATSStateProtectTrack*LoadProtectTrack(LPCTSTR lpName)
{
	//WStr name2 = lpName;
	//WStr name2 = WFmt(_T("%s_ProtectTrack"),lpName);
	auto pInfo = FindStateObj(IATSStateProtectTrack,lpName);
	if ( !pInfo )
	{
		int Id=0;
		CString name(lpName);
		pInfo = CREATE_STATEOBJ2<IATSStateProtectTrack>(lpName,Id);
		WStrVct vct;
		WSeparate(_T('>'),lpName,vct);
		if (vct.size()==2)
		{
			vct[0] += _T(">");
			auto pProtectSwitch = LoadProtectSwitch(vct[0].c_str());
			pInfo->SetProtectSwitch(pProtectSwitch);
			pInfo->SetTrack(LoadTrack(vct[1].c_str()));
		}else
		{
			pInfo->SetTrack(LoadTrack(vct[0].c_str()));
		}
	}
	return pInfo;
}

IATSStateProtectSwitch*LoadProtectSwitch(LPCTSTR lpName)
{
	if(!_tcsicmp("<(D0101)*(D0104)>",lpName))
	{
		int a= 0;
	}
	WStr str(lpName);
	WSpan(str,_T("<>"));
	WStrVct vct;
	WSeparate(_T('*'),str.c_str(),vct);
	std::sort(vct.begin(),vct.end(),[&](WStr &a,WStr & b)->bool
	{
		return a < b;
	});

	WStr name2;
	WForStl(vct)
	{
		if (!name2.empty())
			name2 += _T("*");
		name2 += *it;
	}

/*
auto pInfo = FindIfStateObj(IATSStateProtectSwitch,ptr,
{
auto n = ptr->GetCount();
auto m = 0;
for ( auto i = 0 ; i < n; i++ )
{
auto tr = ptr->GetAt(i);
auto sw = tr->GetSwitch();
if ( sw )
{
WForStl(vct)
{
auto bDW = -1 == (*it).find(_T('('));
if ( -1 != (*it).find(sw->GetName()) && bDW == tr->IsDW())
{
m++;
break;
}
}
}
}

if ( m == n && m == vct.size())
{
return true;
}

return false;
});
*/

auto pInfo = FindStateObj(IATSStateProtectSwitch,name2.c_str());
if ( !pInfo )
{
	int Id=0;
	pInfo = CREATE_STATEOBJ2<IATSStateProtectSwitch>(name2.c_str(),Id);
	Parse_ProtectSwitch(pInfo,lpName);
}else
{
	int a =0;
}
return pInfo;
}


IATSStateApproach*LoadApproach(LPCTSTR lpName)
{
	auto name = WFmt(_T("%s"),lpName);// WFmt(_T("%s_Approach"),lpName);
	auto pInfo = FindStateObj(IATSStateApproach,name.c_str());
if ( !pInfo )
{
	int Id=0;
	pInfo = CREATE_STATEOBJ2<IATSStateApproach>(name.c_str(),Id);
	//Parse_ProtectSwitch(pInfo,lpName);
}
return pInfo;
}

void Parse_ProtectSignalRoute(IATSStateProtectSingalRoute* pInfo,LPCTSTR lpName)
{
	if(!_tcscmp(lpName,_T(""))){
		int b = 0;
	}
	WStrVct vct;
	WSeparate(_T('*'),lpName,vct);
	for(int i = 0;i < vct.size();i++){
		if(-1 != vct[i].find(_T("至"))){
			// 进路
			auto ptr = LoadRouteXioa(vct[i].c_str());
			if(ptr){
				pInfo->m_RouteArray.push_back(ptr);
			}
		}
		else{
			// 信号机
			auto ptr = LoadSignalXioa(vct[i].c_str());
			if(ptr){
				pInfo->m_SignalArray.push_back(ptr);
			}
		}
	}

}

IATSStateProtectSingalRoute*LoadProtectSingalRoute(LPCTSTR lpName)
{
	auto name = WFmt(_T("%s"),lpName);
	auto pInfo = FindStateObj(IATSStateProtectSingalRoute,name.c_str());
	if ( !pInfo )
	{
		int Id=0;
		pInfo = CREATE_STATEOBJ2<IATSStateProtectSingalRoute>(name.c_str(),Id);
		Parse_ProtectSignalRoute(pInfo,lpName);
	}
	return pInfo;
}

void Parse_Other_STATION(DB_EXCEL_STATION * pDB)
{
auto pInfo = FindStateObj(IATSStateStation,pDB->Name.c_str());
if (!pInfo)
{
	int id=0,sid=0,lid=0;
	id = _ttoi(pDB->No.c_str());
	sid = _ttoi(pDB->Sid.c_str());
	lid = _ttoi(pDB->Lid.substr(2,2).c_str());
	pInfo = CREATE_STATEOBJ<IATSStateStation>(pDB->Name.c_str(),id,sid,lid);
	auto pZC = LoadZC(pDB->ZC.c_str());
	if (pZC)
	{
		pInfo->SetZC(pZC);
		pZC->AddStation(pInfo);
	}
	pInfo->SetTurnbackType(_ttoi(pDB->TurnType.c_str()));
}
}

void Parse_Other_EVA(DB_EXCEL_EVA * pDB)
{
	//配置里有大小写混合, 统一变为首字母大写
	auto Sec = pDB->Sec;
	if (*Sec.begin() > 97)
	{
		*Sec.begin()=_T('S');
	}

	auto pSec = FindStateObj(IATSStateEVA,Sec.c_str() );
if (!pSec)
{
	int Id=0,StationId=0,InterlockId=0;
	WStrVct vct;
	WSeparate(_T('_'),Sec.c_str(),vct);
	ASSERT(vct.size()==3);
	StationId = _ttoi(vct[1].c_str());
	auto pStation = FindStation(StationId);
	if ( pStation )
	{
		InterlockId = pStation->GetInterlockId();
	}else
	{
		//ASSERT(0);
	}
	pSec = CREATE_STATEOBJ2<IATSStateEVA>(Sec.c_str(),Id,pStation);
}

IATSStateReq * pReq = nullptr;
if (!pDB->Req.empty())
{
	pReq = FindStateObj(IATSStateReq,pDB->Req.c_str() );

if (!pReq)
{
	int Id=0,StationId=0,InterlockId=0;
	WStrVct vct;
	WSeparate(_T('_'),pDB->Req.c_str(),vct);
	ASSERT(vct.size()==3);
	StationId = _ttoi(vct[1].c_str());
	auto pStation = FindStation(StationId);
	if ( pStation )
	{
		InterlockId = pStation->GetInterlockId();
	}else
	{
		//ASSERT(0);
	}
	pReq = CREATE_STATEOBJ2<IATSStateReq>(pDB->Req.c_str(),Id,pStation);
	}
}

if (pReq && pSec )
{
	pReq->AddSec(pSec);
	pSec->AddReq(pReq);
}


ARRAY_TRACK vTrack;
if ( !pDB->Zones.empty())
{
	WStrVct vct;
	WSeparate(_T(';'),pDB->Zones.c_str(),vct);
	std::map<WStr,WStr> mct;
	WForStl(vct)
	{
		auto na = *it;
		auto n = (*it).find(_T("_"));
		if ( -1 != n)
		{
			na = (*it).substr(0,n);
		}
		mct[na] = na;
	}

	WForStl(mct)
	{
		auto pTrack = LoadTrack(it->second.c_str());
		if (pTrack)
		{
			vTrack.push_back(pTrack);
		}
	}

if (pReq)
{
	WForStl(vTrack)
	{
		(*it)->SetReq(pReq);
	}
}


if (!pDB->PSD.empty())
{
	if (-1 != pDB->PSD.find(_T("PSD")))
	{
		auto pDock = LoadDock(pDB->PSD.c_str());
		if (pDock)
		{
			pSec->SetDock(pDock);
			pDock->SetEVA(pSec);
		}
	}else if (-1 != pDB->PSD.find(_T("ZC")))
	{
		auto zceva = WFmt(_T("%s疏散"),pDB->PSD.c_str());
		auto pZCEVA = FindStateObj(IATSStateZCEVA,zceva.c_str());
		if (!pZCEVA)
		{
			WStr name = pDB->PSD.substr(2,-1);
			auto zc1 = *name.begin() - _T('0');
			auto zc2 = *name.rbegin() - _T('0');
			auto pNormal = FindStateObj(IATSStateZC,WFmt(_T("ZC%d"),zc1).c_str());
			auto pFault = FindStateObj(IATSStateZC,WFmt(_T("ZC%d"),zc2).c_str());
			auto pZCEVA = CREATE_STATEOBJ2<IATSStateZCEVA>(zceva.c_str(),0);
			pZCEVA->Attach(pNormal,pFault);
			pZCEVA->SetSec(pSec);
			pSec->SetZCEVA(pZCEVA);
			WForStl(vTrack)
			{
				(*it)->SetZCEVA(pZCEVA);
			}
		}
	}
}

}


void Parse_Other_GAMA(DB_EXCEL_GAMA * pDB)
auto pInfo = FindStateObj(IATSStateGAMA,pDB->Name.c_str());
if(!pInfo)
{
	int Id=0,StationId=0,InterlockId=0;
	Id = _ttoi(pDB->No.c_str());
	StationId = _ttoi(pDB->Name.substr(2,2).c_str());
	auto pStation = FindStation(StationId);
	if ( pStation )
	{
		InterlockId = pStation->GetInterlockId();
	}else
	{
		//ASSERT(0);
	}
	pInfo = CREATE_STATEOBJ2<IATSStateGAMA>(pDB->Name.c_str(),Id,pStation);
	auto pZC = FindIfStateObj(IATSStateZC,ptr,
	{
		if (ptr->GetStation(StationId))
		{
			return true;
		}
});
pInfo->SetZC(pZC);
if (pZC)
{
	pZC->AddGAMA(pInfo);
}

WStrVct vct;
if (!pDB->Zones.empty())
{
	WSeparate(_T(';'),pDB->Zones.c_str(),vct);
}

std::map<WStr,WStr> mct;
WForStl(vct)
{
	auto na = *it;
	auto n = (*it).find(_T("_"));
	if ( -1 != n)
	{
		na = (*it).substr(0,n);
	}
	mct[na] = na;
}
	WForStl(mct)
	{
		auto pTrack = LoadTrack(it->second.c_str());
		if (pTrack)
		{
			pInfo->AddZones(pTrack);
			pTrack->SetGAMA(pInfo);
		}
	}
}


void SaveNumber(DBVALUE&str)
{
	for (auto it = str.begin(); it != str.end(); )
	{
		if ( !::isdigit(*it) && *it != '.')
			it = str.erase(it);
		else
			it++;
	}
}


void Parse_Other_YDQ(DB_EXCEL_YDQ * pDB)
{
	//轨道必须有效
	auto pTrack = FindStateObj(IATSStateTrack,pDB->Track.c_str());
	if (!pTrack)
		return;

	auto pInfo = FindStateObj(IATSStateYDQ,pDB->Name.c_str());
	if (!pInfo)
	{
		static int id = 0;
		id++;

		auto xb = _ttoi(pDB->Type.c_str());

		pInfo = CREATE_STATEOBJ2<IATSStateYDQ>(pDB->Name.c_str(),id,pTrack->GetStaPtr());

		pInfo->SetXB(xb);

		pTrack->AddYDQ(pInfo);

		if (xb != IATSStateYDQ::RB)
		{
			auto way = (0==(*pDB->Name.rbegin())%2)?WAY_UP:WAY_DN;

			pInfo->SetWay(way);

			auto sig(pDB->Name);
			sig.erase(0,2);

			if (way==WAY_UP)
				sig.insert(0,_T("S"));
			else
				sig.insert(0,_T("X"));

			auto pSignal = FindStateObj(IATSStateSignal,sig.c_str());
			if (pSignal)
			{
				pInfo->SetSignal(pSignal);
			}
		}

		auto mile(pDB->Mile);
		SaveNumber(mile);

		auto &si = pTrack->GetTrackLen()->GetDWGlb();;
		auto pos = _tstof(mile.c_str());
		auto start = si.start*1.0/100;


		if (pDB->Track=="G1705")
		{
			INT A= 0;
		}

		pInfo->SetPos(pos-start);
	}
}


void Parse_Other_DCID(DB_EXCEL_DCID * pDB)
{
	auto pInfo = FindStateObj(IATSStateDcid,pDB->Dcid.c_str());
	if (!pInfo)
	{
		int Id=0;
		WStr str = pDB->Dcid;
		if (str.size()==6)
			str.erase(0,2);
		auto sid = _ttoi(str.substr(0,2).c_str());// 车站id
		auto pStation = FindStation(sid);
		pInfo = CREATE_STATEOBJ2<IATSStateDcid>(pDB->Dcid.c_str(),Id,pStation);
		auto pTrack = LoadTrack(pDB->Zones.c_str());
		ASSERT(pTrack);
		pInfo->SetTrack(pTrack);
		pTrack->SetDcid(pInfo);
	}
}

// 格式: <Item Track="1G_XAHZL" Dcid="XAA"/>
void Parse_Other_DCID_Xioa(DB_EXCEL_DCID * pDB)
{
	auto pInfo = FindStateObj(IATSStateDcid,pDB->Dcid.c_str());
	if (!pInfo)
	{
		int Id = 0;
		WStr str = pDB->Zones;// 1G_XAHZL

		WStrVct vct2;
		WSeparate(_T('_'),str.c_str(),vct2);
		auto Label = vct2[1].c_str();// XAHZL

		auto pStation = FindStation(Label);
		ASSERT(pStation);

		pInfo = CREATE_STATEOBJ2<IATSStateDcid>(pDB->Dcid.c_str(),Id,pStation);
		auto pTrack = LoadTrackXioa(pDB->Zones.c_str());
		ASSERT(pTrack);

		// 目的地对象和轨道对象相互记录
		pInfo->SetTrack(pTrack);
		pTrack->SetDcid(pInfo);
	}
}

void Parse_Other_SPK(DB_EXCEL_SPKS * pDB)
{
	WStr name = pDB->Name;//WFmt(_T("%s-SPKS"),pDB->Name.c_str());
	auto pInfo = LoadSPK(name.c_str());
	if (pInfo)
	{
		WStrVct vct;
		if (!pDB->Zones.empty())
		{
			WSeparate(_T(';'),pDB->Zones.c_str(),vct);
		}

		std::map<WStr,WStr> mct;
		WForStl(vct)
		{
			auto na = *it;
			auto n = (*it).find(_T("_"));
			if ( -1 != n)
			{
				na = (*it).substr(0,n);
				auto gd = s_ptr->DCtoGD(na.c_str());
				if (gd)
					na = gd;
			}

			if (!na.empty())
			{
				mct[na] = na;
			}
		}

		WForStl(mct)
		{
			auto pTrack = LoadTrack(it->second.c_str());
			pInfo->AddZones(pTrack);
			if (pTrack)
			{
				pTrack->AddSPK(pInfo);
			}
		}
	}
}

void Parse_Other_ALARAM(DB_EXCEL_ALARM * pDB)
{
	if(_tcscmp(pDB->ID.c_str(),_T("IP_STR_CIRCUIT_OCCUPIED_UNEXPECTEDLY"))) == 0){
		int a = 0;
	}

	auto pInfo = FindStateObj(IATSStateAlarmItem,pDB->ID.c_str());
	if (!pInfo)
	{
		int Id=0;
		Id = _ttoi(pDB->No.c_str());
		pInfo = CREATE_STATEOBJ2<IATSStateAlarmItem>(pDB->ID.c_str(),Id);

		//移除字符串里的换行符号
		auto &str = pDB->resourceString;
		for (auto it = str.begin(); it != str.end();)
		{
			if ((*it)==0x0a)
				it = str.erase(it);
			else
				it++;
		}

	// 将警告状态和警告信息关联起来
	pInfo->SetDB(pDB);
	}
}


////////////////////////////////////////////////////////////////////////
//

CATSStateParse::CATSStateParse()
{
	s_ptr = this;
}

CATSStateParse::~CATSStateParse()
{
	s_ptr = nullptr;
}

bool CATSStateParse::Init()
{
	WStr db = ATSCfgSrv->GetValue("atsdb");
	if (db.empty())
	{
		AfxMessageBox(_T("缺失atsdb配置"));
		return false;
	}else
	{
		std::string buf;
		CATSFile::Read(WPath(WFmt(_T("\\%s"),db.c_str()).c_str()),buf);
		if (buf.empty())
		{
			AfxMessageBox(_T("缺失atsdb文件"));
			return false;
		}
	}

	CATSFile::Trace(db);
	auto file = WPath(WFmt(_T("\\%s"),db.c_str()).c_str());
	CATSFile::Parse(file.c_str(),CATSFile::from_file,[&](cstr &name,cstr &format,cstr &userdata,cstr &data)->bool
	{
		if (name=="interlock2" )
		{
			m_ilock.Input((void*)data.c_str(),data.size());// 苏州联锁表
		}else if (name=="other3")
		{
			m_other.Input((void*)data.c_str(),data.size());// 苏州基本表
		}
		return true;
	});
	// 状态的解析
	Parse();
	return true;
}

void Parse_Jcw(DB_EXCEL_JCW*pDB)
{
	auto name = pDB->Name.c_str();
	auto id = _ttoi(pDB->No.c_str());
	auto pInfo = CREATE_STATEOBJ2<IATSStateJCW>(pDB->Name.c_str(),id);
	WStrVct vct;
	WSeparate(_T(','),pDB->Zones.c_str(),vct);
	WForStl(vct)
	{
		auto pTrack = LoadTrack((*it).c_str());
		if (pTrack)
		{
			pTrack->SetJcw(pInfo);
			pInfo->AddTrack(pTrack);
		}
	}
}


//
struct DB_XML_STATION
{
	DBVALUE Name;//站名
	DBVALUE Label;//标签
	DBVALUE StationId;//站ID
	DBVALUE InterlockId;//所属联锁区ID
	DBVALUE PSD;//屏蔽门
	DBVALUE Park;//类型: 0, 1,
	DBVALUE TurnbackType;//折返类型 3-存在可选折返方式(1-仅有直股折返;2-仅有弯股折返;3-混合折返)
	DBVALUE ZoneControl;//区域控制器(ZC), 名称
	IATSStateStation * ptr;
};


void CATSStateParse::ReadStation(CWXml &xml)
{
	if(xml.FindElem(_T("root")))
	{
		xml.IntoElem();

		std::vector<DB_XML_STATION> vStation;
		if (xml.FindElem(_T("Station")))
		{
			xml.IntoElem();
while (xml.FindElem(_T("Item")))
{
	DB_XML_STATION db;
	db.Name = xml.GetAttrib(_T("Name"));
	db.Label = xml.GetAttrib(_T("Label"));
	db.StationId = xml.GetAttrib(_T("StationId"));
	db.InterlockId = xml.GetAttrib(_T("InterlockId"));
	db.PSD= xml.GetAttrib(_T("PSD"));
	db.Park= xml.GetAttrib(_T("Park"));
	db.TurnbackType = xml.GetAttrib(_T("TurnbackType"));
	db.ZoneControl = xml.GetAttrib(_T("ZoneControl"));
	vStation.push_back(db);
}
xml.OutOfElem();
}

//先创建出所有的车站，保证其他设备可以引用车站对象
WForStl(vStation)
{
	auto &db = *it;
	auto id = _ttoi(db.StationId.c_str());
	auto sid = id;
	auto lid = _ttoi(db.InterlockId.c_str());
	auto pStation = CREATE_STATEOBJ<IATSStateStation>(db.Name.c_str(),id,sid,lid);
	pStation->SetLabel(db.Label.c_str());
	pStation->SetTurnbackType(_ttoi(db.TurnbackType.c_str()));
	auto pZC = LoadZC(db.ZoneControl.c_str());
	if (pZC)
	{
	// 将车站和区域控制器(ZC)，相互关联
		pStation->SetZC(pZC);
		pZC->AddStation(pStation);
	}
	(*it).ptr = pStation;
}

//创建站台屏蔽门
WForStl(vStation)
{
	auto pStation = (*it).ptr;
	WStrVct vct;
	WSeparate(_T(','),(*it).PSD.c_str(),vct);
	WForStl(vct)
	{
		WStrVct vct2;
		WSeparate(_T('-'),(*it).c_str(),vct2);
		if (vct2.size()==2)
		{
			if(vct2[0].size() <= 5)
			{
vct2[0].insert(3,WFmt(_T("%02d"),pStation->GetStationId()).c_str(
}else
{
	int a= 0;
}

auto pDock = LoadDock(vct2[0].c_str());
auto bUpWay = 1 == (*vct2[0].rbegin())%2;
if (pDock)
{
	pDock->SetWay(bUpWay?WAY_UP:WAY_DN);
}

// 车站和站台相互关联
pStation->SetDock(bUpWay,pDock);
auto pTrack = LoadTrack(vct2[1].c_str());
if ( pTrack )
{
	// 将站台和轨道相互关联
	pDock->SetTrack(pTrack);
	pTrack->SetDock(pDock);
	WStr na = pTrack->GetName();
	na.erase(0,1);// 比如: G0103变成了0103
	// 将站台和区域紧急制动相互关联
	pDock->SetSPK(LoadSPK(WFmt(_T("SPK%sESA"),na.c_str()).c_str()));
	pDock->SetDockType(_T("大站台"));
}

auto Dcid = vct2[1];// 比如: G0103变成了0103
Dcid.erase(0,1);
if (Dcid.size() < 6)
{
	Dcid.insert(0,_T("11"));
}

DB_EXCEL_DCID db;
db.Dcid = Dcid;// 目的地码, 110103
db.Zones = vct2[1];// 站id/轨道, G0103

// 轨道和目的地相互关联
Parse_Other_DCID(&db);
	}
}

// 为什么要解析2次呢
if (xml.FindElem(_T("DcidTrack")))
{
	xml.IntoElem();
	while (xml.FindElem(_T("Item")))
	{
		auto Track = xml.GetAttrib(_T("Track"));
		auto Dcid = xml.GetAttrib(_T("Dcid"));
		auto Type = xml.GetAttrib(_T("Type"));
		DB_EXCEL_DCID db;
		db.Dcid = Dcid;
		db.Zones = Track;
		// 轨道和目的地相互关联
		Parse_Other_DCID(&db);
	}
	xml.OutOfElem();
	}

	xml.OutOfElem();
	}
}


LPCTSTR CATSStateParse::GDtoDC(LPCTSTR gd)
{
	auto pInfo = FindStateObj(IATSStateTrack,gd);
	if (pInfo)
	{
		if (pInfo->GetSwitch())
		{
			return pInfo->GetSwitch()->GetName();
		}
	}
	return 0;
}

LPCTSTR CATSStateParse::DCtoGD(LPCTSTR dc)
{
	auto pInfo = FindStateObj(IATSStateSwitch,dc);
	if (pInfo)
	{
		if (pInfo->GetTrack())
		{
			return pInfo->GetTrack()->GetName();
		}
	}
	return 0;
}

LPCTSTR CATSStateParse::DCtoGD_Xioa(LPCTSTR dc)
{
	auto pInfo = FindStateObj(IATSStateSwitch,dc);
	if (pInfo)
	{
		if (pInfo->GetTrack())
		{
			return pInfo->GetTrack()->GetName();
		}
	}
	return 0;
}


struct stRouteEx
{
	WStr RouteName;
	WStr DestinationSignal;
	WStr LogicTrack;
	int way;
	int aspect;
};


void CATSStateParse::CompleteStation()
{
	auto &xml = *ATSCfgSrv->GetXml(_T("ats_config"));
	ReadStation(xml);
}


static stRouteEx g_arRoute[]=
{
	{_T("X0101-X0103"),_T("X0103"),_T("G0101,G0103"),WAY_DN,ASPECT_GREEN},
	{_T("X0102-X0104"),_T("X0104"),_T("G0102,G0104"),WAY_DN,ASPECT_GREEN},
	{_T("S033704-X033702"),_T("S033606"),_T("GD033706,GD033704,G033702"),WAY_UP,ASPECT_GREEN},
	{_T("S033704-X033701"),_T("S033605"),_T("(GD033706),(GD033703),G033701"),WAY_UP,ASPECT_YELLOW},
	{_T("S033703-X033701"),_T("S033605"),_T("GD03375,GD033703,G033701"),WAY_UP,ASPECT_GREEN},
	{_T("S033703-X033702"),_T("S033606"),_T("(GD033705),(GD033704),G033702"),WAY_UP,ASPECT_YELLOW},
	{_T("X033701-S033703"),_T("X0109"),_T("GD033704,GD033706,G033707"),WAY_DN,ASPECT_GREEN},
	{_T("X033701-S033704"),_T("X0108"),_T("(GD033703),(GD033706),G033708"),WAY_DN,ASPECT_YELLOW},
	{_T("X033702-S033703"),_T("X0109"),_T("GD033703,GD033705,G033707"),WAY_DN,ASPECT_GREEN},
	{_T("X033702-S033704"),_T("X0108"),_T("(GD033704),(GD033706),G033708"),WAY_DN,ASPECT_YELLOW},
};

void CATSStateParse::CompleteRoute()
{
	//人为增加出段的进路，不然没法生成目的地路径
	for (auto i = 0 ; i < _countof(g_arRoute); i++)
	{
		auto &info = g_arRoute[i];
		auto ptr = LoadRoute(info.RouteName.c_str());
		WStrVct vSig;
		WSeparate(_T('-'),info.RouteName.c_str(),vSig);
		ptr->m_pOriginalSignal = LoadSignal(vSig[0].c_str());
		ptr->m_pTerminalSignal = LoadSignal(vSig[1].c_str());
		ptr->m_pDestinationSignal = LoadSignal(info.DestinationSignal.c_str());
		ptr->m_nTD = info.way;
		ptr->SetWay(info.way);
		ptr->m_nSignalAspect = info.aspect;
		ptr->m_pOriginalSignal->AddRoute(ptr);
		ptr->m_pDestinationSignal->AddBackRoute(ptr);

		WStr Overlap(info.DestinationSignal);
		Overlap.insert(Overlap.begin(),_T('O'));
		ptr->m_pOverlap = LoadOverlapBase(Overlap.c_str());
		ptr->m_pOverlap->SetRoute(ptr);


		WStrVct vTrack;
		WSeparate(_T(','),info.LogicTrack.c_str(),vTrack);
		WForStl(vTrack)
		{
			auto bDW = true;
			if ( -1 != (*it).find(_T('(')))
			{
				bDW = false;
				(*it).erase(0,1);
				(*it).pop_back();
			}

			auto pTrack = LoadLogicTrack((*it).c_str(),bDW);
			ptr->m_aRouteTrack.push_back(pTrack);
		}

		auto pFirst = ptr->GetFirstTrack();
		if (pFirst)
		{
			if (WAY_DN == ptr->GetWay())
				pFirst->SetLeftSignal(ptr->GetStart());
			else
				pFirst->SetRightSignal(ptr->GetStart());
		}
		auto pLast = ptr->GetLastTrack();
		if (pLast)
		{
			if (WAY_DN == ptr->GetWay())
				pLast->SetRightSignal(ptr->GetDestination());
			else
				pFirst->SetLeftSignal(ptr->GetDestination());
		}
	}
}
void CATSStateParse::CompleteDcid()
{

	ForEachStateObj(IATSStateDock,ptr,
	{
		auto pTrack = ptr->GetTrack();
		if (pTrack)
		{
			WStr dcid = pTrack->GetName();
			if (dcid.size()==5)
			{
				WReplace(dcid,_T("G"),_T("11"));
				LoadDcid(dcid.c_str());
			}
		}
	});

	//设置有效的目的地
	std::vector<DB_EXCEL_DCID*> vDcid;
	m_other.GetInfo()->ForEach<DB_EXCEL_DCID>([&](DB_EXCEL_DCID*ptr)->bool
	{
		vDcid.push_back(ptr);
		auto pDcid = FindStateObj(IATSStateDcid,ptr->Dcid.c_str());
		if (pDcid)
		{
			pDcid->SetEffect(true);
		}else
		{
			int a= 0;
		}
		return true;
	});


	ForEachStateObj(IATSStateDcid,ptr,
	{
		OutputDebugString(WFmt("%s\n",ptr->GetName()).c_str());
	});

	INT A =0;
}


static DB_PSD g_arPsd[]=
{
	{_T("1"),_T("G033707-PSD"),_T("G033707"),_T("WTZ03"),_T("PSD033707")},
	{_T("2"),_T("G033708-PSD"),_T("G033708"),_T("WTZ03"),_T("PSD033708")}
};
void CATSStateParse::CompletePsd()
{
	auto DCI = FindStateObj(IATSStateDcid,_T("033707"));
	for (auto i = 0 ; i < _countof(g_arPsd); i++)
	{
		auto &info = g_arPsd[i];
		//Parse_PSD(&info);
	}
}


void CATSStateParse::CompleteDock()
{

}

struct stTurnback
{
	int StationId;
	WStr Signal;
};

static stTurnback g_arTb[]=
{
	{1,_T("S0106")},
	{4,_T("S0412")},
	{15,_T("S1512")},
	{19,_T("X1903")},
	{24,_T("X2403")},
	{28,_T("X2807")},
};

void CATSStateParse::CompleteTurnback()
{
	/*
	for (auto i = 0 ; i < _countof(g_arTb); i++)
	{
		auto &info = g_arTb[i];
		auto pStation = FindStateStationObj(info.StationId);
		if (pStation)
		{
			auto pSignal = FindStateObj(IATSStateSignal,info.Signal.c_str());
			if (pSignal)
			{
				if ( 2 == pSignal->GetRouteCount())
				{
					auto pTurnback = CREATE_STATEOBJ2<IATSStateTurnback>(_T("S0106"),0,pStation);
					pStation->SetTurnback(pTurnback);
					auto p1 = pSignal->GetRouteAt(0);
					auto p2 = pSignal->GetRouteAt(1);
					if ( ASPECT_GREEN != p1->m_nSignalAspect)
					{
						std::swap(p1,p2);
					}
					pTurnback->SetStraRoute(p1);
					pTurnback->SetBendRoute(p2);
				}
			}
		}
}*/
}

// 公里标
struct QDGLB
{
	QDGLB(LPCTSTR na,int s,int e)
		:Name(na),Start(s),End(e),Len(abs(s-e))
	{
	}
	WStr Name;
	int Start;
	int End;
	int Len;
};

void CATSStateParse::CompleteGLB()
{
	//return;
	std::map<WStr,std::vector<QDGLB>> aGlb;// 区段名: 各个区段的公里标
	m_other.GetInfo()->ForEach<DB_EXCEL_GLB>([&](DB_EXCEL_GLB*ptr)->bool
	{
		auto &temp = ptr->Name;
		if (!temp.empty() && temp != _T("G1910-1") && -1 == temp.find(_T("GD")))
		{
			WStrVct vct;// G0202-1
			WSeparate(_T('-'),temp.c_str(),vct);// G0202 1
			aGlb[vct[0]].push_back(QDGLB(temp.c_str(),_ttoi(ptr->Start.c_str()),_ttoi(ptr->End.c_str())));
		}
		return true;
	});

	int tmp_count = 0;
	WForStl(aGlb)
	{
		tmp_count++;
		// G0202-1 G0202-2
		if ( it->first[0] == _T('G'))// 轨道
		{
			std::map<int,int> vSort;
			int len = 0;
			int vir = 1;
			WForStl2(it->second,iy)
			{
				WStrVct vct;// G0202-3
				WSeparate(_T('-'),(*iy).Name.c_str(),vct);// G0202 3
				if (vct.size() == 2)
				{
					if (iy != it->second.begin())
					{
						auto iu = iy-1;
						WStrVct vct2;
						WSeparate(_T('-'),(*iu).Name.c_str(),vct2);
						ASSERT(vct2.size()==2);
						if (vct2.size() != 2)
						{
							TRACE(">>>>>>>>>>>>>iy=%s,iu=%s\n",(*iy).Name.c_str(),(*iu).Name.c_str());
						}
						auto pre = _ttoi(vct2[1].c_str());
						auto cur = _ttoi(vct[1].c_str());
						for (auto i = pre+1; i < cur; i++)
						{
							len += (*iu).Len;
						}
					}
					vir = _ttoi(vct[1].c_str());
				}
				len += (*iy).Len;
				vSort[(*iy).Start] = 0;
				vSort[(*iy).End] = 0;
			}

			auto pTrack = FindStateObj(IATSStateTrack,it->first.c_str());// G0202
			if (pTrack)
			{
				if (!vSort.empty())
				{
					pTrack->GetTrackLen()->SetDWGlbInfo(vSort.begin()->first,vSort.rbegin()->first,vir,len);
					auto &glb = pTrack->GetTrackLen()->GetDWGlb();
					TRACE("Track = %s,Vir = %d,\tLen = %8d, Start = %8d, End = %8d\n",it->first.c_str(),vir,glb.len,glb.start,glb.end);
				}
			}
		}else if (it->first[0] == _T('D'))// 道岔
		{
			if (it->second.size() == 3)
			{
				int dwLen = 0,fwLen = 0;
				std::map<int,int> vDWSort,vFWSort;

				vDWSort[it->second[0].Start] = 0;
				vDWSort[it->second[0].End] = 0;
				vDWSort[it->second[1].Start] = 0;
				vDWSort[it->second[1].End] = 0;

				vFWSort[it->second[0].Start] = 0;
				vFWSort[it->second[0].End] = 0;
				vFWSort[it->second[2].Start] = 0;
				vFWSort[it->second[2].End] = 0;

				dwLen = it->second[0].Len + it->second[1].Len;
				fwLen = it->second[0].Len + it->second[2].Len;
				auto pSwitch = FindStateObj(IATSStateSwitch,it->first.c_str());
				if (pSwitch && pSwitch->GetTrack())
				{
					auto pLen = pSwitch->GetTrack()->GetTrackLen();
					if (pLen)
					{
						if (!vDWSort.empty())
						{
							pLen->SetDWGlbInfo(vDWSort.begin()->first,vDWSort.rbegin()->first,0,dwLen);
						}

						if (!vFWSort.empty())
						{// 这里为什么不是SetFWGlbInfo公里标
							pLen->SetDWGlbInfo(vFWSort.begin()->first,vFWSort.rbegin()->first,0,fwLen);
						}

						auto &dwGlb = pLen->GetDWGlb();
						auto &fwGlb = pLen->GetFWGlb();
						TRACE("SWITCH = %s, \tLen = %8d, Start = %8d, End = %8d 定位",it->first.c_str(),dwGlb.len,dwGlb.start,dwGlb.end);
					}
				}
			}
		}
	}
}

/*
ForEachStateObj(IATSStateSwitch,ptr,
{
	if (ptr)
	{
		pSwitch->SetDWVir(dwGlb.vir);
		pSwitch->SetFWVir(fwGlb.vir);

		pSwitch->GetTrack()->GetTrackLen()->SetDWVir(dwGlb.vir);
		pSwitch->GetTrack()->GetTrackLen()->SetFWVir(fwGlb.vir);
	}
});

*/
	auto tc = aGlb.find("G2602");
	int a= 0;
}


void CATSStateParse::CompleteSwitch()
{
	auto &xml = *ATSCfgSrv->GetXml(_T("ats_config"));
	if(xml.FindElem(_T("root")))
	{
		xml.IntoElem();
		////////////////////////////////////////////////////////////////////////////
		//道岔
		if (xml.FindElem(_T("Switch")))
		{
			xml.IntoElem();
			while (xml.FindElem(_T("Item")))
			{
				DB_Switch db;
				db.No = xml.GetAttrib(_T("No"));
				db.Switch = xml.GetAttrib(_T("Switch"));
				db.Position_of_the_Switch_Called = xml.GetAttrib(_T("Called"));
				db.CI_Block_of_the_Switch = xml.GetAttrib(_T("Track"));
				db.Deadlocking_Block = xml.GetAttrib(_T("Deadlocking_Block"));
				db.Called_by_Overlap = xml.GetAttrib(_T("Called_by_Overlap"));
				db.Automatic_Point = xml.GetAttrib(_T("Automatic_Point"));
				db.Fouling_ATP_Block = xml.GetAttrib(_T("Fouling_ATP_Block"));
				db.Switch_Type = xml.GetAttrib(_T("Switch_Type"));
				db.Related_Switch = xml.GetAttrib(_T("Related_Switch"));
				db.SPKS = xml.GetAttrib(_T("SPKS"));
				db.Remarks = xml.GetAttrib(_T("Remarks"));
				Parse_Switch(&db);
			}
			xml.OutOfElem();
		}

		xml.OutOfElem();
	}
}

void CATSStateParse::CompleteTrack()
{
	auto fnCp = [&](IATSStateSwitch * ptr)
	{
		auto qtr = ptr->GetTrack();
		if (!qtr)
		{
			WStr name(ptr->GetName());
			name.insert(name.begin()+1,_T('G'));
			qtr = FindStateObj(IATSStateTrack,name.c_str());
			if (qtr)
			{
				AfxMessageBox(WFmt(_T("%s轨道已存在,请给%s道岔换个轨道名称！"),name.c_str(),ptr->GetName()));
			}else
			{
				qtr = LoadTrack(name.c_str());
				ptr->SetTrack(qtr);
				qtr->SetSwitch(ptr);
			}
		}
	};

	ForEachStateObj(IATSStateSwitch,ptr,
	{
		fnCp(ptr);
	});
}

void CATSStateParse::CompleteTrain()
{

}

void CATSStateParse::CompleteGlobal()
{
	auto pGlobal = CREATE_STATEOBJ2<IATSStateGlobal>(_T("Global"),0);
}

struct DB_CLIENT
{
	DBVALUE No;
	DBVALUE User;
	DBVALUE Pswd;
	DBVALUE Workstation;
	DBVALUE Lid;
};


void CATSStateParse::CompleteHost()
{

}

void CATSStateParse::CompleteLimit()
{
	for (auto i = 0 ; i < 30; i++)
	{
		CREATE_STATEOBJ2<IATSStateTrackLimit>(WFmt(_T("QDXS%02d"),i+1).c_str(),0);
	}
}


void CATSStateParse::CompleteZCEVA()
{


}


void CATSStateParse::CompleteSystem()
{

}

struct _Ds
{
	int			id;
	WStr		user;
	WStr		pswd;
	int			atstype;
	int			sid;
	int			lid;
	WStr		wst;
	int			wid;
};

void CATSStateParse::CompleteLogin()
{
	std::vector<_Ds> vInfo;
	CWDBAide db;
	if (ATSCfgSrv->GetDBCon(_T("ats"),&db))
	{
		db.Encode(_T("utf8"));
		// lyc: 修改 sql
		auto sql = WFmtA("SELECT * FROM xioa_ats.ats_login as a \
				inner join (\
					SELECT id as wid2,name as name2,wtype_id as wtype_id2,\
					sid as sid2 from xioa_platform.workstation \
				) as c on a.wid=c.wid2 \
			inner join (\
				select id as wtype_id3,name as name3 ,\
				code from xioa_platform.worktype\
				) as d on c.wtype_id2 = d.wtype_id3");

		db.Select(sql.c_str(),[&](CWDBAide&aide)->bool
		{
			_Ds info;
			auto pInfo = &info;
			aide.GetValue("id",pInfo->id);
			aide.GetValue("user",pInfo->user);
			aide.GetValue("pswd",pInfo->pswd);
			aide.GetValue("name2",pInfo->wst);
			aide.GetValue("wid",pInfo->wid);

			WStr code;
			aide.GetValue("code",code);
			if (code=="CC")
			{
				pInfo->atstype = ATSTYPE_CC;
			}else if (code=="LC")
			{
				pInfo->atstype = ATSTYPE_LC;
			}else if (code=="TC")
			{
				pInfo->atstype = ATSTYPE_TC;
			}else if (code=="SC")
			{
				pInfo->atstype = ATSTYPE_SC;
			}else if (code=="MC")
			{
				pInfo->atstype = ATSTYPE_MC;
			}else
			{
				pInfo->atstype = ATSTYPE_XC;
			}
			aide.GetValue("sid2",pInfo->sid);
			vInfo.push_back(info);
			return true;
		});
}

/*

auto fnAdd = [&](int uid,LPCTSTR user,LPCTSTR pswd,int atstype,int sid,LPCTSTR wst)
{
	_Ds info;
	info.id = uid;
	info.user = user;
	info.pswd = pswd;
	info.atstype = atstype;
	info.sid = sid;
	info.wst = wst;
	vInfo.push_back(info);
};

if (vInfo.empty())
{
	int id = 0;
	fnAdd(++id, _T("DDZ"),	_T("123456"),ATSTYPE_CC, 0,_T("调度长工作台"));
	fnAdd(++id,_T("CC1101"),	_T("123456"),ATSTYPE_CC, 0,_T("调度员工台1"));
	fnAdd(++id,_T("CC1102"),	_T("123456"),ATSTYPE_CC, 0,_T("调度员工台2"));
	fnAdd(++id,_T("CC1103"),	_T("123456"),ATSTYPE_CC, 0,_T("调度员工台3"));
	fnAdd(++id,_T("CC1104"),	_T("123456"),ATSTYPE_CC, 0,_T("调度员工台4"));
	fnAdd(++id,_T("SC1101"),	_T("123456"),ATSTYPE_SC, 0,_T("大屏工作站"));
	fnAdd(++id,_T("TC1101"),	_T("123456"),ATSTYPE_SC, 0,_T("OCC教员"));
	ForEachStateObj(IATSStateStation,ptr,
	if (ptr->IsInterlock())
	{
		fnAdd(++id,WFmt(_T("ST11%02d"),ptr->GetStationId()).c_str(),_T("123456"),ATSTYPE_LC,ptr->GetStationId(),WFmt(_T("%s现地工作站1"),ptr->GetName()).c_str());
	}else
	{
		fnAdd(++id,WFmt(_T("ST11%02d"),ptr->GetStationId()).c_str(),_T("123456"),ATSTYPE_MC,ptr->GetStationId(),WFmt(_T("%s监视工作站1"),ptr->GetName()).c_str());
	}
	);
}
*/

//创建用户信息
WForStl(vInfo)
{
	auto sid = (*it).sid ;
	auto lid = 0;
	auto uid = (*it).id ;
	auto user = (*it).user.c_str() ;
	auto pswd = (*it).pswd.c_str() ;
	auto atstype = (*it).atstype ;
	auto wst = (*it).wst.c_str() ;
	auto wid = (*it).wid;
	if (sid > 0)
	{
		auto pStation = FindStateStationObj((*it).sid);
		if (pStation)
		{
			lid = pStation->GetInterlockId();
		}
	}

	// 创建用户状态
	auto pInfo = CREATE_STATEOBJ2<IATSStateUser>(user,uid);
	pInfo->SetTable(uid,user,pswd,atstype,sid,lid,wst,wid);
}


//创建登录状态
int id = 0;
ForEachStateObj(IATSStateUser,ptr,
{
	++id;
	auto pInfo = CREATE_STATEOBJ2<IATSStateLogin>(WFmt(_T("%d"),id).c_str(),id);
});
int a = 0;
}


void CATSStateParse::CompleteConfig()
{
	auto &xml = *ATSCfgSrv->GetXml(_T("ats_config"));
	if (1)
	{
		if(xml.FindElem(_T("root")))
		{
			xml.IntoElem();

			if (xml.FindElem(_T("ATS")))
			{
				xml.IntoElem();
				if (xml.FindElem(_T("Route")))
				{
					xml.IntoElem();
					while (xml.FindElem(_T("Item")))
					{
						auto bARS = _ttoi(xml.GetAttrib(_T("ARS")).c_str())>0;
						if (!bARS)
						{
							auto Name = xml.GetAttrib(_T("Name"));
							if (Name.size()>7)
							{
								auto n = Name.find(_T("-Z"));
								if (-1 != n)
								{
									Name.pop_back();
									Name.pop_back();
								}

								auto pRoute = FindStateObj(IATSStateRoute,Name.c_str());
								if (pRoute)
								{
									pRoute->m_iConfigARS = (-1!=n)?2:1;
								}
							}else
							{
								auto pSignal = FindStateObj(IATSStateSignal,Name.c_str());
								if (pSignal)
								{
									pSignal->GetRouteIf([&](IATSStateRoute*qtr)->bool
									{
										qtr->m_iConfigARS = qtr->IsEnabledZF()?2:1;
										return false;
	});
		}
		}
	}
	}
	xml.OutOfElem();
	}
	xml.OutOfElem();
}

////////////////////////////////////////////////////////////////////////
//公用参数



if (xml.FindElem(_T("CommonParm")))
{
	xml.IntoElem();
	while (xml.FindElem(_T("Item")))
	{
		static int id = 0;
		auto Name = xml.GetAttrib(_T("Name"));
		auto Min = xml.GetAttrib(_T("Min"));
		auto Max = xml.GetAttrib(_T("Max"));
		auto Cur = xml.GetAttrib(_T("Cur"));
		StateGlo->m_pCommon->AddParam(1,++id,Name.c_str(),_ttoi(Min.c_str()),_ttoi(Max.c_str()),
	}
	xml.OutOfElem();
}


if (xml.FindElem(_T("IndividualParm")))
{
	xml.IntoElem();
	while (xml.FindElem(_T("Item")))
	{
		static int id = 0;
		auto Name = xml.GetAttrib(_T("Name"));
		auto Min = xml.GetAttrib(_T("Min"));
		auto Max = xml.GetAttrib(_T("Max"));
		auto Cur = xml.GetAttrib(_T("Cur"));
		StateGlo->m_pCommon->AddParam(3,++id,Name.c_str(),_ttoi(Min.c_str()),_ttoi(Max.c_str()),
	}
	xml.OutOfElem();
}

////////////////////////////////////////////////////////////////////////
//虚拟站台
if (xml.FindElem(_T("DcidTrack")))
{
	xml.IntoElem();
	while (xml.FindElem(_T("Item")))
	{
		auto Track = xml.GetAttrib(_T("Track"));
		auto Type = xml.GetAttrib(_T("Type"));//<!-- Type:站台=1 折返轨=0 复合折返轨=3 -->
		auto L = xml.GetAttrib(_T("L"));
		auto R = xml.GetAttrib(_T("R"));


		if (!Track.empty())
		{
			WStr Label(Track);
			auto pTrack = FindStateObj(IATSStateTrack,Track.c_str());
			if (pTrack)
			{
				auto pStation =  pTrack->GetStaPtr();
				if (pStation)
				{
					Label = pStation->GetLabel();
				}
			}

			auto Des = Type==_T("0")?_T("折返轨"):(Type==_T("4")?_T("转换轨"):_T("站台"));
			Label += _T("-");
			Label += Des;

			if ( Type==_T("0") ||Type==_T("4"))
			{//转换轨和折返轨才是虚拟站台
				auto val = *Track.rbegin();
				auto way = L==R?(val%2==0?WAY_UP:WAY_DN):(L==_T("SSP")?WAY_UP:WAY_DN);
				auto ptr = LoadVirtualDock(Track.c_str(),way,Type.c_str(),Label.c_str());
				if (ptr)
				{
					ptr->SetSspL(L==_T("SSP")?SSP_OK:SSP_NO);
					ptr->SetSspR(R==_T("SSP")?SSP_OK:SSP_NO);
				}
			}
		}
	}
	xml.OutOfElem();
}


////////////////////////////////////////////////////////////////////////
//风机
if (xml.FindElem(_T("ISCS_FJ")))
{
	xml.IntoElem();
	while (xml.FindElem(_T("Item")))
	{
		auto name = xml.GetAttrib(_T("name"));
		WStrVct vct;
		WSeparate(_T('-'),name.c_str(),vct);
		if (vct.size()>2)
		{
			static int id = 0;
			auto sid = _ttoi(vct[1].substr(2,2).c_str());
			auto pStation = FindStateStationObj(sid);
			if (pStation)
			{
				auto pInfo = CREATE_STATEOBJ2<ISCSStateObj>(name.c_str(),++id,pStation);
				pInfo->SetIconType(ISCSStateObj::风机);
			}
		}
	}
	xml.OutOfElem();
}


////////////////////////////////////////////////////////////////////////
//火灾


if (xml.FindElem(_T("ISCS_HZ")))
{
	xml.IntoElem();
	while (xml.FindElem(_T("Item")))
	{
		auto name = xml.GetAttrib(_T("name"));
		if (name.size() == 4)
		{
			auto sid = _ttoi(name.substr(2,2).c_str());
			auto pStation = FindStateStationObj(sid);
			if (pStation)
			{
				static int id = 0;
				auto pInfo = CREATE_STATEOBJ2<ISCSStateObj>(name .c_str(),++id,pStation);
				pInfo->SetIconType(ISCSStateObj::火灾);
			}
		}

	}
	xml.OutOfElem();
}


////////////////////////////////////////////////////////////////////////
//水位
if (xml.FindElem(_T("ISCS_SHUIWEI")))
{
	xml.IntoElem();
	while (xml.FindElem(_T("Item")))
	{
		auto name = xml.GetAttrib(_T("name"));
		auto track = xml.GetAttrib(_T("track"));
		static int id = 0;
		auto pInfo = CREATE_STATEOBJ2<IATSStateSWBJ>(name.c_str(),++id,0);
		WStrVct vct;
		WSeparate(_T(','),track.c_str(),vct);
		WForStl(vct)
		{
			auto ptr = LoadTrack((*it).c_str());
			if (ptr)
			{
				ptr->SetSWBJ(pInfo);
				pInfo->AddTrack(ptr);
			}
		}
	}
	xml.OutOfElem();
}


////////////////////////////////////////////////////////////////////////
//温感

if (xml.FindElem(_T("ISCS_GWBJ")))
{
	xml.IntoElem();
	while (xml.FindElem(_T("Item")))
	{
		auto name = xml.GetAttrib(_T("name"));
		auto track = xml.GetAttrib(_T("track"));
		auto iscs = xml.GetAttrib(_T("iscs"));
		static int id = 0;
		auto pInfo = CREATE_STATEOBJ2<IATSStateGWBJ>(name.c_str(),++id,0);
		WStrVct vct;
		WSeparate(_T(','),track.c_str(),vct);
		WForStl(vct)
		{
			if (name=="GWGX15")
			{
				int a= 0;
			}

			auto ptr = LoadTrack((*it).c_str());
			if (ptr)
			{
		ptr->SetGWBJ(pInfo);
		pInfo->AddTrack(ptr);
	}
	}
	pInfo->AddIscs(iscs.c_str());

	}
	xml.OutOfElem();
}

////////////////////////////////////////////////////////////////////////
//模拟器

if (xml.FindElem(_T("MNQ")))
{
	xml.IntoElem();
	while (xml.FindElem(_T("Item")))
	{
		auto name = xml.GetAttrib(_T("name"));
		if (!name.empty())
		{
			CREATE_STATEOBJ2<IATSStateMNQ>(name.c_str(),0);
		}
	}
	xml.OutOfElem();
}


////////////////////////////////////////////////////////////////////////
//列车位状态

if (xml.FindElem(_T("TrainBits")))
{
	xml.IntoElem();
	while (xml.FindElem(_T("Item")))
	{
		auto name = xml.GetAttrib(_T("name"));
		auto mark = xml.GetAttrib(_T("mark"));
		auto bits = xml.GetAttrib(_T("bits"));
		IATSStateTrainBits::AddBits(name.c_str(),mark.c_str(),_ttoi(bits.c_str()));
	}
	xml.OutOfElem();
}


//变通进路
if (xml.FindElem(_T("BTR")))
{
	xml.IntoElem();
	while (xml.FindElem(_T("Item")))
	{
		auto name = xml.GetAttrib(_T("name"));
		auto track1 = xml.GetAttrib(_T("track1"));
		auto track2 = xml.GetAttrib(_T("track2"));

		auto only = xml.GetAttrib(_T("only"));
		auto pTurnback = CREATE_STATEOBJ2<IATSStateTurnback>(name.c
		pTurnback->InitConfigTrack(track1.c_str(),track2.c_str());
		pTurnback->SetOnly(_ttoi(only.c_str())>0);
	}
	xml.OutOfElem();
}

//车站左右关系
auto pre = (IATSStateStation*)0;


//默认当前站台到前方站台
pre = 0;
for(auto i = 1;  i <= 28; i++)
{
	auto cur = FindStateStationObj(i);
	if (pre)
	{
		pre->GetDock(false)->SetNorNextDock(cur->GetDock(false));
		cur->GetDock(false)->SetNorPrevDock(pre->GetDock(false));
		cur->GetDock(true)->SetNorNextDock(pre->GetDock(true));
		pre->GetDock(true)->SetNorPrevDock(cur->GetDock(true));
	}
	pre = cur;
}


//配置能到达前方上行站台
if (xml.FindElem(_T("NextPath")))
{
	xml.IntoElem();
	while (xml.FindElem(_T("Item")))
	{
		auto sid1 = _ttoi(xml.GetAttrib(_T("sid1")).c_str());
		auto sid2 = _ttoi(xml.GetAttrib(_T("sid2")).c_str());
		auto dnway = xml.GetAttrib(_T("dnway"))==_T("true");

		if (sid1 > sid2 )
		{
			std::swap(sid1,sid2);
		}

		auto pre = FindStateStationObj(sid1);
		auto cur = FindStateStationObj(sid2);

		if ( pre && cur )
		{
			if (dnway)
			{
				pre->GetDock(false)->SetRevNextDock(cur->GetDock(true));
			}else
			{
				cur->GetDock(true)->SetRevNextDock(pre->GetDock(false));
			}
		}
		xml.OutOfElem();
	}

	xml.OutOfElem();
	}
}

void CATSStateParse::CompleteParam()
{
	auto fnSetMaxTrain = [&](IATSStateDock * dock,LPCTSTR label)
	{
		if (dock)
		{
			auto way = dock->GetWay();
			auto qtr = StateGlo->m_pCommon->FindIfParam([&](stCommonItem*ptr)->bool
			{
				return *ptr->Type== 3 && !_tcsnicmp(label,ptr->Name,_tcslen(label)) && (_tcsstr(ptr->Name,_T("上行")))?(way==WAY_UP):(way==WAY_DN);
			});
			if (qtr)
			{
				dock->SetMaxTrain(qtr);
			}
		}
	};

	ForEachStateObj(IATSStateStation,ptr,
	{
		fnSetMaxTrain(ptr->GetDock(true),ptr->GetLabel());
		fnSetMaxTrain(ptr->GetDock(false),ptr->GetLabel());
	});
}

void CATSStateParse::CompleteOverlap()
{
	ForEachStateObj(IATSStateOverlapBase,ptr,
	{
		ptr->InitStrike();
});
}

void CATSStateParseXioa::CompleteOverlap()
{
	ForEachStateObj(IATSStateOverlapBase,ptr,
	{
		ptr->InitStrike();
	});
}

void CATSStateParse::CompleteSingal()
{
	ForEachStateObj(IATSStateSignal,ptr,
	{
		ptr->SortRoute();
	});
}


bool CATSStateParse::Parse()
{

	DB_EXCEL_ALARM * pre = nullptr;

	////////////////////////////////////////////////////////////////////////
	//报警配置表
	/*
	m_other.GetInfo()->ForEach<DB_EXCEL_ALARM>([&](DB_EXCEL_ALARM*ptr)->bool
	{
		WTrim(ptr->ID);
		auto rs = ptr->resourceString.empty();

		if (rs)
		{
			pre->resourceString += ptr->resourceString;
			pre->alarm_level += ptr->alarm_level;
			pre->site += ptr->site;
			pre->sound += ptr->sound;
			pre->sound_site += ptr->sound_site;
			pre->main_type += ptr->main_type;
			pre->sub_type += ptr->sub_type;
			pre->repeat += ptr->repeat;
			pre->speaktype += ptr->speaktype;
			pre->pop_cnt += ptr->pop_cnt;
			pre->ID += ptr->ID;

			ptr->resourceString.clear();
			ptr->alarm_level.clear();
			ptr->site.clear();
			ptr->sound.clear();
			ptr->sound_site.clear();
			ptr->main_type.clear();
			ptr->sub_type.clear();
			ptr->repeat.clear();
			ptr->speaktype.clear();
			ptr->pop_cnt.clear();
			ptr->ID.clear();
		}else
		{
			pre = ptr;
		}
		return true;
}); */


	m_other.GetInfo()->ForEach<DB_EXCEL_ALARM>([&](DB_EXCEL_ALARM*ptr)->bool
	{
		/*
		TRACE(_T("%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\n"),
			ptr->No.c_str(),
			ptr->resourceString.c_str(),
			ptr->alarm_level.c_str(),
			ptr->site.c_str(),
			ptr->sound.c_str(),
			ptr->sound_site.c_str(),
			ptr->main_type.c_str(),
			ptr->sub_type.c_str(),
			ptr->repeat.c_str(),
			ptr->speaktype.c_str(),
			ptr->pop_cnt.c_str(),
			ptr->ID.c_str());
		*/

		if (ptr->No=="511")
		{
			int a= 0;
		}

		if ( !ptr->ID.empty())
		{
			WTrim(ptr->ID);// 去掉 空格和制表符
			Parse_Other_ALARAM(ptr);// 解析报警基础信息
		}
		return true;
});

CWTick tick;

////////////////////////////////////////////////////////////////////////
//(Station)车站

/*
m_other.GetInfo()->ForEach<DB_EXCEL_STATION>([&](DB_EXCEL_STATION*ptr)->bool
{
	Parse_Other_STATION(ptr);
	return true;
});
*/

// 解析ats_config.xml中的车站
CompleteStation();

tick.Trace(WFmt("序列化车站,create=%-5d",StateMgr->GetCount()).c_str());
tick.Set(0);

////////////////////////////////////////////////////////////////////////
//PSD(站台门)，遍历联锁表，解析里面的站台
m_ilock.ForEach([&](ILockExcelInfo*pItem)
{
	TRACE("PSD %d\n",pItem->GetLid());
	pItem->ForEach<DB_PSD>([&](DB_PSD*ptr)->bool
	{
		Parse_PSD(ptr);
		return true;
	});
});

// 这个无用，上面那个已经，解析了站台
CompletePsd();

tick.Trace(WFmt("序列化站台,create=%-5d",StateMgr->GetCount()).c_str());
tick.Set(0);

////////////////////////////////////////////////////////////////////////
//Switch(道岔)
m_ilock.ForEach([&](ILockExcelInfo*pItem)
{
	TRACE("Switch %d\n",pItem->GetLid());
	pItem->ForEach<DB_Switch>([&](DB_Switch*ptr)->bool
	{
		Parse_Switch(ptr);
		return true;
	});

// 解析道岔
CompleteSwitch();

tick.Trace(WFmt("序列化道岔,create=%-5d",StateMgr->GetCount()).c_str());
tick.Set(0);

////////////////////////////////////////////////////////////////////////
//FD(防淹门)
m_ilock.ForEach([&](ILockExcelInfo*pItem)
{
	pItem->ForEach<DB_FD>([&](DB_FD*ptr)->bool
	{
		Parse_FD(ptr);
		return true;
	});
});

tick.Trace(WFmt("序列化防淹门,create=%-5d",StateMgr->GetCount()).c_str());
tick.Set(0);

////////////////////////////////////////////////////////////////////////
//SPK(人防开关)
m_ilock.ForEach([&](ILockExcelInfo*pItem)
{
	pItem->ForEach<DB_SPK>([&](DB_SPK*ptr)->bool
	{
		Parse_SPK(ptr);
		return true;
	});
});

tick.Trace(WFmt("序列化人防开关门,create=%-5d",StateMgr->GetCount()).c_str());
tick.Set(0);

////////////////////////////////////////////////////////////////////////
//Route(进路)
m_ilock.ForEach([&](ILockExcelInfo*pItem)
{
	pItem->ForEach<DB_Route>([&](DB_Route*ptr)->bool
	{
		Parse_Route(ptr);
		return true;
	});

});
CompleteRoute();// 人为增加出段的进路?
tick.Trace(WFmt("序列化进路,create=%-5d",StateMgr->GetCount()).c_str());
tick.Set(0);


////////////////////////////////////////////////////////////////////////
//Overlap(保护进路、敌对进路)
m_ilock.ForEach([&](ILockExcelInfo*pItem)
{
	pItem->ForEach<DB_Overlap>([&](DB_Overlap*ptr)->bool
	{
		Parse_Overlap(ptr);
		return true;
	});
});

m_ilock.ForEach([&](ILockExcelInfo*pItem)
{
	pItem->ForEach<DB_Route>([&](DB_Route*ptr)->bool
	{
		auto pObj = FindStateObj(IATSStateRoute,ptr->Route_Name.c_str());
		if (pObj)
		{
			Parse_Route_Conflicting_Route(pObj,ptr->Conflicting_Route.c_str());
			Parse_Route_Conflicting_Overlap(pObj,ptr->Conflicting_Overlap.c_str());
		}
		return true;
	});
});

tick.Trace(WFmt("序列化保护进路、敌对进路,create=%-5d",StateMgr->GetCount()).c_str());
tick.Set(0);


////////////////////////////////////////////////////////////////////////
//Approach(接近区段)
m_ilock.ForEach([&](ILockExcelInfo*pItem)
{
	pItem->ForEach<DB_Approach>([&](DB_Approach*ptr)->bool
	{
		Parse_Approach(ptr);
		return true;
	});
});

tick.Trace(WFmt("序列化接近区段,create=%-5d",StateMgr->GetCount()).c_str());
tick.Set(0);

////////////////////////////////////////////////////////////////////////
//Cycle(自动折返)
m_ilock.ForEach([&](ILockExcelInfo*pItem)
{
	pItem->ForEach<DB_Cycle>([&](DB_Cycle*ptr)->bool
	{
		Parse_Cycle(ptr);
		return true;
	});
});

m_ilock.ForEach([&](ILockExcelInfo*pItem)
{
	pItem->ForEach<DB_Cycle>([&](DB_Cycle*ptr)->bool
	{
		auto pObj = FindStateObj(IATSStateCycle,ptr->Name.c_str());
		if ( pObj)
		{
			Parse_Cycle_Conflicting_Cycle(pObj,ptr->Conflicting_Cycle.c_str());
		}

		return true;
	});
});

tick.Trace(WFmt("序列化自动折返,create=%-5d",StateMgr->GetCount()).c_str());
tick.Set(0);


////////////////////////////////////////////////////////////////////////
//TD(运行方向)
m_ilock.ForEach([&](ILockExcelInfo*pItem)
{
	pItem->ForEach<DB_TD>([&](DB_TD*ptr)->bool
	{
		Parse_TD(ptr);
		return true;
	});
});

/*
StateMgr->ForEach([&](IATSStateObj*obj)->bool
{
	auto ptr = (IATSStateTD*)obj;
	return true;
},CLASS_KEY<IATSStateTD>::KEY);
*/

tick.Trace(WFmt("序列化运行方向,create=%-5d",StateMgr->GetCount()).c_str());
tick.Set(0);

////////////////////////////////////////////////////////////////////////
//ESB(站台紧急)
m_ilock.ForEach([&](ILockExcelInfo*pItem)
{
	pItem->ForEach<DB_ESB>([&](DB_ESB*ptr)->bool
	{
		//Parse_ESB(ptr);
		return true;
	});
});

tick.Trace(WFmt("序列化站台紧急,create=%-5d",StateMgr->GetCount()).c_str());
tick.Set(0);


tick.Trace(WFmt("序列化屏蔽门,create=%-5d",StateMgr->GetCount()).c_str());
tick.Set(0);

////////////////////////////////////////////////////////////////////////
//TimeParam(时间参数)
m_ilock.ForEach([&](ILockExcelInfo*pItem)
{
	auto pStation = FindInterlock(pItem->GetLid());
	if ( pStation)
	{
		int id=pItem->GetLid();
		auto name = WFmt(_T("TP_%d"),pItem->GetLid());
		auto pInfo = CREATE_STATEOBJ2<IATSStateParam>(name.c_str(),id,pStation);
		pItem->ForEach<DB_PARAM>([&](DB_PARAM*ptr)->bool
		{
			Parse_Param(pInfo,ptr);
			return true;
		});
	}
});

tick.Trace(WFmt("序列化时间参数,create=%-5d",StateMgr->GetCount()).c_str());
tick.Set(0);

//FD(防淹门)
m_ilock.ForEach([&](ILockExcelInfo*pItem)
{
	pItem->ForEach<DB_FD>([&](DB_FD*ptr)->bool
	{
		Parse_FD2(ptr);
		return true;
	});
});

tick.Trace(WFmt("序列化防淹门,create=%-5d",StateMgr->GetCount()).c_str());
tick.Set(0);

////////////////////////////////////////////////////////////////////////
//Train(列车)

for (auto i = 0 ; i < 60; i++ )
{
	auto id = 1101+i;
	auto pTrain = CREATE_STATEOBJ2<IATSStateTrain>(WFmt(_T("%d"),id).c_str(),id);
}
tick.Trace(WFmtA("创建列车,count=%d,create=%-5d",60,StateMgr->GetCount()).c_str());
tick.Set(0);

auto N = StateMgr->GetCount();

////////////////////////////////////////////////////////////////////////
//Warn(报警)
for (auto i = 0 ; i < 200; i++ )
{
	CREATE_STATEOBJ2<IATSStateAlarmWork>(WFmt(_T("WARN%03d"),i+1).c_str(),i+1);
}
tick.Trace(WFmtA("创建报警,count=%d,create=%-5d",60,StateMgr->GetCount()).c_str());
tick.Set(0);

////////////////////////////////////////////////////////////////////////
//Host(主机)
for (auto i = 0 ; i < 100; i++ )
{
	CREATE_STATEOBJ2<IATSStateHost>(WFmt(_T("HOST%03d"),i+1).c_str(),i+1);
}
tick.Trace(WFmtA("创建服务器,count=%d,create=%-5d",60,StateMgr->GetCount()).c_str());
tick.Set(0);

////////////////////////////////////////////////////////////////////////
//EVA(区间疏散)
m_other.GetInfo()->ForEach<DB_EXCEL_EVA>([&](DB_EXCEL_EVA*ptr)->bool
{
	Parse_Other_EVA(ptr);
	return true;
});

tick.Trace(WFmtA("序列化EVA,create=%-5d",StateMgr->GetCount()).c_str());
tick.Set(0);

////////////////////////////////////////////////////////////////////////
//GAMA()
m_other.GetInfo()->ForEach<DB_EXCEL_GAMA>([&](DB_EXCEL_GAMA*ptr)->bool
{
	Parse_Other_GAMA(ptr);
	return true;
});

tick.Trace(WFmtA("序列化GAMA,create=%-5d",StateMgr->GetCount()).c_str());
tick.Set(0);

//目的地
// m_other.GetInfo()->ForEach<DB_EXCEL_DCID>([&](DB_EXCEL_DCID*ptr)->bool
// {
// 	return true;
// });
//

CompleteDcid();

////////////////////////////////////////////////////////////////////////
//SPK(控制区域)
tick.Trace(WFmtA("序列化DCID,create=%-5d",StateMgr->GetCount()).c_str());
tick.Set(0);

m_other.GetInfo()->ForEach<DB_EXCEL_SPKS>([&](DB_EXCEL_SPKS*ptr)->bool
{
	Parse_Other_SPK(ptr);
	return true;
});

tick.Trace(WFmtA("序列化SPKS,create=%-5d",StateMgr->GetCount()).c_str());
tick.Set(0);

////////////////////////////////////////////////////////////////////////
//补充道岔缺失的轨道,
CompleteTrack();


////////////////////////////////////////////////////////////////////////
//公里标
CompleteGLB();

tick.Trace(WFmtA("序列化公里标虚拟区段,create=%-5d",StateMgr->GetCount()).c_str());
tick.Set(0);


////////////////////////////////////////////////////////////////////////
//YDQ(应答器)
m_other.GetInfo()->ForEach<DB_EXCEL_YDQ>([&](DB_EXCEL_YDQ*ptr)->bool
{
	Parse_Other_YDQ(ptr);
	return true;
});

tick.Trace(WFmtA("序列化EVA,create=%-5d",StateMgr->GetCount()).c_str());
tick.Set(0);


////////////////////////////////////////////////////////////////////////
//JCW(接触网)
m_other.GetInfo()->ForEach<DB_EXCEL_JCW>([&](DB_EXCEL_JCW*ptr)->bool
{
	Parse_Jcw(ptr);
	return true;
});

////////////////////////////////////////////////////////////////////////
//配置折返变通
CompleteTurnback();

////////////////////////////////////////////////////////////////////////
//配置限速
CompleteLimit();


////////////////////////////////////////////////////////////////////////
//
CompleteZCEVA();


////////////////////////////////////////////////////////////////////////
//
CompleteGlobal();

CompleteLogin();

CompleteConfig();


CompleteParam();

CompleteOverlap();// 初始化触发保护区段中，触发解锁的轨道

CompleteSingal();

//AfxMessageBox(WFmt(_T("count %d"),StateMgr->GetCount()).c_str());

//ExportToMysql();


return true;
}


void CATSStateParse::ExportToMysql()
{
	/*
	auto sql = WFmtA("INSERT INTO s1_ats.ats_alarm(id,resourceString,alarm_level,site,sound,sound_site,main_type,sub_type,repeat2,speaktype,pop_cnt,idstr) values");
	WStrA val;
	m_other.GetInfo()->ForEach<DB_EXCEL_ALARM>([&](DB_EXCEL_ALARM*ptr)->bool
	{
		if (!val.empty())
			val += ",";

		val += WFmtA("('%s','%s','%s','%s','%s','%s','%s','%s','%s','%s','%s','%s')",
		ptr->No.c_str(),
		ptr->resourceString.c_str(),
		ptr->alarm_level.c_str(),
		ptr->site.c_str(),
		ptr->sound.c_str(),
		ptr->sound_site.c_str(),
		ptr->main_type.c_str(),
		ptr->sub_type.c_str(),
		ptr->repeat.c_str(),
		ptr->speaktype.c_str(),
		ptr->pop_cnt.c_str(),
		ptr->ID.c_str());
		return false;
	});

	WReplacePos(val,_T("%s"),_T("%%s"));
	sql += val;
	CWDBAide aide;
	if (ATSCfgSrv->GetDBCon(_T("ats"),&aide))
	{
		aide.Encode(_T("utf8"));
		aide.Insert(sql.c_str());
	}*/

	CWDBAide aide;
	if (!ATSCfgSrv->GetDBCon(_T("ats"),&aide))
		return;
	aide.Encode(_T("utf8"));
	/*
	auto del = WFmtA("DELETE FROM s1_ats.ats_alarm WHERE id=1");
	aide.Updte(del.c_str());
	auto sql = WFmtA("INSERT INTO s1_ats.ats_alarm(id,resourceString,alarm_level,site,sound,sound_site,main_type,sub_type,repeat2,speaktype,pop_cnt,idstr) values");
	std::string cc ="";
	aide.Insert(cc.c_str());

	int a= 0;

	*/
	// auto sql = WFmtA("INSERT INTO s1_ats.ats_alarm(id,resourceString,alarm_level,site,sound,sound_site,main_type,sub_type,repeat2,speaktype,pop_cnt,idstr)values");
	// lyc: 修改
	auto sql = WFmtA("INSERT INTO xioa_ats.ats_alarm(\
		id,resourceString,alarm_level,site,\
		sound,sound_site,main_type,sub_type,\
		repeat2,speaktype,pop_cnt,idstr)values");

	m_other.GetInfo()->ForEach<DB_EXCEL_ALARM>([&](DB_EXCEL_ALARM*ptr)->bool
	{
		auto val = WFmtA("('%s','%s','%s','%s','%s','%s','%s','%s','%s','%s','%s','%s')",
		ptr->No.c_str(),
		ptr->resourceString.c_str(),
		ptr->alarm_level.c_str(),
		ptr->site.c_str(),
		ptr->sound.c_str(),
		ptr->sound_site.c_str(),
		ptr->main_type.c_str(),
		ptr->sub_type.c_str(),
		ptr->repeat.c_str(),
		ptr->speaktype.c_str(),
		ptr->pop_cnt.c_str(),
		ptr->ID.c_str());
		WReplacePos(val,_T("%s"),_T("%%s"));
		auto str = sql+val;
		auto cnt = aide.Insert(str.c_str());

		return true;
});
}


////////////////////////////////////////////////////////////////////////
// 解析道岔防护
// 格式: <(7_XAHZL)>(5_XAHZL)>
void Parse_ProtectSwitchXioa(IATSStateProtectSwitch* pObj,LPCTSTR lpstr)
{
	if ( 0 == _tcsicmp(lpstr,_T("无")) || 0 == _tcsicmp(lpstr,_T("")))
	{
	return ;
}


if(!_tcsicmp(lpstr,"<(7_XAHZL)*(5_XAHZL)>")){
	int a = 0;
}


WStr str(lpstr);// <(7_XAHZL)*(5_XAHZL)>
WSpan(str,_T("<>"));// (7_XAHZL)*(5_XAHZL)
WStrVct vct;
WSeparate(_T('*'),str.c_str(),vct);//
WForStl(vct)
{
	auto temp(*it);
	auto bDW = true;

	if ( -1 != temp.find(_T("(")))
	{
		bDW = false;
	}

	WSpan(temp,_T("()"));// 7_XAHZL

	auto gd = s_ptr->DCtoGD(temp.c_str());// 3_XZ
	if(!gd){
		Parse_SwitchXioa(temp.c_str());
		gd = s_ptr->DCtoGD(temp.c_str());
	}
	ASSERT(gd);

	auto pRouteTrack = LoadLogicTrackXioa(gd,bDW);// 7DG_XAHZL
	if (pRouteTrack)
	{
		pObj->Add(pRouteTrack);// 保护道岔对象push记录这个逻辑轨道,道岔防护:侧防表
	}
}
}

// 辅助-解析道岔
// 格式<5_DWZT>
IATSStateProtectSwitch* LoadProtectSwitchXioa(LPCTSTR lpName)
{
	if (!_tcsicmp("<(7_XAHZL)*(5_XAHZL)>",lpName))

	{
		int a= 0;
	}
	WStr str(lpName);
	WSpan(str,_T("<>"));// (7_XAHZL)*(5_XAHZL)
	WStrVct vct;
	WSeparate(_T('*'),str.c_str(),vct);// (7_XAHZL) (5_XAHZL)
	std::sort(vct.begin(),vct.end(),[&](WStr &a,WStr & b)->bool
	{
		return a < b;
});

	WStr name2;
	WForStl(vct)
	{
		if (!name2.empty())
			name2 += _T("*");
		name2 += *it;
	}

	// name2 = (5_XAHZL)*(7_XAHZL)
	auto pInfo = FindStateObj(IATSStateProtectSwitch,name2.c_str());
	if ( !pInfo )
	{
		int Id=0;
		pInfo = CREATE_STATEOBJ2<IATSStateProtectSwitch>(name2.c_str(),Id);
		Parse_ProtectSwitchXioa(pInfo,lpName);
	}
	return pInfo;
}

// 解析进路道岔防护
// 格式: <(7_XAHZL)*(5_XAHZL)>
void Parse_Route_SwitchXioa(IATSStateRoute*pRoute,LPCTSTR name)
{
	if ( 0 == _tcsicmp(name,_T("无")) || 0 == _tcsicmp(name,_T("")))
	{
		return;
	}

	if (_tcsicmp(name,"") == 0)
	{
		int a= 0;
	}

	WStrVct SwitchArry;
	WSeparate(_T('、'),name,SwitchArry);
	DealChineseCommas(SwitchArry);

	// str_0进路道岔, str_1侧防道岔
	WStr str_0,str_1;

	auto fn=[&](WStrVct &ar)
	{
	WForStl(ar)
	{
		auto temp(*it);
		int ty = 0;
		WStr * p = &str_0;
		if ( -1 != temp.find(_T("["))){
			ty = 1;
			p = &str_1;
		}
		else if ( -1 != temp.find(_T("{"))){
			AfxMessageBox("存在花括号!!!");
		}

		WSpan(temp,_T("[]{}()"));// 删除字符串中，所有的[]{}()字符
		if (!(*p).empty())
		{
			*p += _T("*");
		}

		if ( -1 == (*it).find(_T("(")))// 如果没找到
		{
			*p += temp; // 定位
		}else
		{
			*p += WFmt(_T("(%s)"),temp.c_str());// 反位
		}
	}
};

fn(SwitchArry);

if ( !str_0.empty())
{
	str_0.insert(str_0.begin(),_T('<'));
	str_0.push_back(_T('>'));
	pRoute->m_pRouteSwitch = LoadProtectSwitchXioa(str_0.c_str());// 进路道岔
}

if ( !str_1.empty())
{
	str_1.insert(str_1.begin(),_T('<'));
	str_1.push_back(_T('>'));
	pRoute->m_pDefendSwitch = LoadProtectSwitchXioa(str_1.c_str());// 防护道岔
}
int a = 0;

}


////////////////////////////////////////////////////////////////////////
// 雄安状态解析
static CATSStateParseXioa * s_ptrXioa = nullptr;

// 解析道岔
// 格式: 5_DWZT
IATSStateSwitch* LoadSwitchXioa(LPCTSTR lpName)
{
	// 处理一下道岔: // 5_DWZT
	if (_tcscmp(lpName,"5_DWZT") == 0)
	{
		int a = 0;
	}

	WStrVct vct;
	WSeparate(_T('_'),lpName,vct);
	ASSERT(vct.size() == 2);

	auto SwitchName = vct[0].c_str();// 5
	auto Label = vct[1].c_str();// DWZT

	auto pInfo = FindStateObj(IATSStateSwitch,lpName);
	if (!pInfo)
	{
		int Id=0,StationId=0,InterlockId=0;
		CString name(lpName);
		auto pStation = FindStation(Label);
		if ( pStation )
		{
			InterlockId = pStation->GetInterlockId();
		}else
		{
			ASSERT(0);
		}
		pInfo = CREATE_STATEOBJ2<IATSStateSwitch>(name,Id,pStation);
	}
	return pInfo;
}

// 解析: 敌对信号机

void Parse_ConflictingSignalXioa(IATSStateRoute::SIGNAL_CLEAR& sclr,LPCTSTR name)
{
	if ( 0 == _tcsicmp(name,_T("无")) || 0 == _tcsicmp(name,_T("")))
	{
		return;
	}
	if(!_tcsicmp(name,_T("F3_DWZT、<1_DWZT>F1_DWZT"))){
		int a = 0;
	}
	if(!_tcsstr(name,_T("<7_XA,9_XA>F5_XA、<8XA,(10XA)>SCXA"))){
		int a = 0;
	}

	WStrVct arraySignal;
	if ( 0 != _tcsicmp(name,_T("无"))) && 0 != _tcsicmp(name,_T("")))
	{
		WSeparate(_T('、'),name,arraySignal);
	}
	DealChineseCommas(arraySignal);

	WForStl(arraySignal)
	{
		auto StrName(*it);
		auto Signal_dd = LoadSignalConflict(StrName.c_str());// 创建敌对信号机
		if ( Signal_dd )
		{
			sclr.dd.push_back(Signal_dd);
		}
	}
}

// 解析道岔
// 格式: 5_DWZT、[3_DWZT]
// (5_DWZT)、(3_DWZT)
// 1_DWZT
// (1_DWZT)
void Parse_SwitchXioa(LPCTSTR lpName)
{
	if (_tcscmp(lpName,"无") == 0 || _tcscmp(lpName,"") == 0)
	{
		return;
	}

	if (_tcscmp(lpName,"7_XA") == 0)
	{
		int a= 0;
	}

	WStrVct SwitchArry; // 5_DWZT、[3_DWZT]
	WSeparate(_T('、'),lpName,SwitchArry);
	DealChineseCommas(SwitchArry);// 5_DWZT [3_DWZT]

	for(int i = 0;i < SwitchArry.size();i++){
		auto name = SwitchArry[i];
		WSpan(name,_T("[]{}()"));// 删除字符串中，所有的[]{}()字符
	if(_tcscmp(name.c_str(),_T("7_XA"))==0){
		int a = 0;
	}

	auto pInfo = LoadSwitchXioa(name.c_str());// 创建道岔
	ASSERT(pInfo);

	auto pTrackStr = InsertDGSwitch(name.c_str());// 5_DWZT->5DG_DWZT

	auto pTrack = LoadTrackXioa(pTrackStr); // 创建道岔所属轨道
	if (pTrack)
	{
		// 道岔和轨道，关联
		pInfo->SetTrack(pTrack);
		pTrack->SetSwitch(pInfo);
	}else
	{
		ASSERT(0);
	}

	// 【无】让这个道岔的上下行信息结构体，记录死锁区段
	}
}

// 解析-自动折返进路
// 格式: XC_XAHZL至F3_XAHZL,F3_XAHZL至Z3_XAHZL,F1_XAHZL至SC2_XAHZL
void Parse_AutoReturnRouteXioa(DB_AutoReturnRouteXioa* pDB)
{
	auto name = pDB->Route_Name.c_str();// 进路名字

	auto id = _ttoi(pDB->No.c_str());// 编号

	int a = 0;
	WStrVct vct;
	WSeparate(_T(','),name,vct);// XC_XAHZL至F3_XAHZL,F3_XAHZL至Z3_XAHZL,F1_XAHZL至SC2_XAHZL
	WForStl(vct)
	{
		auto RouteName = (*it).c_str();
		auto pObj = LoadRouteXioa(RouteName);// 创建进路对象
		assert(pObj);
		if (pObj)
		{
			CWTick t;

			// 折返功能
			pObj->m_bEnabledZF = true;

		}
	}
}
void Parse_GuideRouteXioa(DB_GuideRouteXioa* pDB)
{
	// 原来有奇怪的数据，这里暂时屏蔽
	auto name = pDB->Route_Name.c_str();// 进路名字
	auto pObj = LoadRouteXioa(name);// 创建进路对象
	if (pObj)
	{
		CWTick t;

		// 引导进路
		pObj->m_bEnabledYD = true;
	}

}

// 解析进路-CBTC
void Parse_RouteXioa_CBTC(DB_RouteXioa_CBTC* pDB)
{
	auto name = pDB->Route_Name.c_str();// 进路名字
	auto id = _ttoi(pDB->No.c_str());// 编号

	// 对于车辆段的某条进路，由于信号机不在正线上，则跳过

	auto pObj = LoadRouteXioa(name);// 创建进路对象
	if (pObj){
		CWTick t;

		assert(pObj->m_pOriginalSignal);
		//if(pObj->m_pOriginalSignal == nullptr){
		//  return;// 原始数据有问题
		//}

		auto originalName = pObj->m_pOriginalSignal->GetName();
		if(id = 14 && ( _tcscmp(originalName,_T("XC_XAHZL"))) == 0)){
			int a = 0;
		}

		// 第三个参数表示是否是CBTC
		// CBTC的接近解锁时间和非CBTC的一样
		Parse_ApproachXioa(originalName,pDB->Approach_Section.c_str(),true);// 解析接近区段

		// 解析能安其他联锁对象-CBTC
		SETTICK
		Parse_Route_Signal_Clear_CBTC_Othe_ConditionXioa(pObj,pDB->Other_Interlock_object.c_str());
		OUTTICK(STRTICK(Parse_Route_Signal_Clear_CBTC_Othe_ConditionXioa))

	}
}

// 解析进路-非CBTC
void Parse_RouteXioa(DB_RouteXioa* pDB)
{
	auto name = pDB->Route_Name.c_str();// 进路名字
	auto id = _ttoi(pDB->No.c_str());// 编号

	if(id == 36 && (_tcscmp(name,_T("F5_XA至Z3_XA"))) == 0)){
		int a = 0;
	}

	auto pObj = LoadRouteXioa(name);// 创建进路对象

	if (pObj)
	{
		CWTick t;

		auto functin2 = [&](ARRAY_ROUTE& pArray,IATSStateRoute* ptr){
			auto it = std::find(pArray.begin(),pArray.end(),ptr);
			if (it == pArray.end())
			{
				pArray.push_back(ptr);
			}
		};

		// 进路ID
		pObj->SetRouteID(id);

		// 始端信号
		CString tmp = pDB->Original_Signal.c_str();
		CString endChar = tmp.Right(1);
		if (endChar == _T("A"))
		{
			pDB->Original_Signal.pop_back();// F9_DWZTA->F9_DWZT
		}
		pObj->m_pOriginalSignal = LoadSignalXioa(pDB->Original_Signal.c_str());
		pObj->m_pOriginalSignal->AddRoute(pObj);
		//functin2(pObj->m_pOriginalSignal->m_aRoute,pObj);// 去重

		//进路终端按钮
		tmp = pDB->Terminal_Signal.c_str();
		endChar = tmp.Right(1);
		if (endChar == _T("A"))
		{
			pDB->Terminal_Signal.pop_back();
		}
		pObj->m_pTerminalSignal = LoadSignalXioa(pDB->Terminal_Signal.c_str());

		// 特殊处理: 雄安的终端信号机，就可以处理为，阻挡信号机，因为是一样的
		pObj->m_pDestinationSignal = pObj->m_pTerminalSignal;
		// pObj->m_pDestinationSignal->AddBackRoute(pObj);
		functin2(pObj->m_pDestinationSignal->m_aBackRoute,pObj);// 去重


		//色灯显示: 1-GREEN;2-YELLOW
		pObj->m_nSignalAspect = Parse_Signal_Aspect_Non_CBTC_Xioa(pDB->Signal_show.c_str());

		// 保护区段
		WStr Overlap(pDB->Terminal_Signal);
		Overlap.insert(Overlap.begin(),_T('O'));
		pObj->m_pOverlap = LoadOverlapBase(Overlap.c_str());
		pObj->m_pOverlap->SetRoute(pObj);

		// 自动通过进路功能
		pObj->m_bEnabledFR = Parse_BoolXioa(pDB->Auto_Pass_Access_Function.c_str());

		// 进路方向:X\s
		pObj->m_nTD = Parse_Way(pDB->ROUTE_TD.c_str());
		pObj->SetWay(pObj->m_nTD);
		pObj->m_pOriginalSignal->SetWay(pObj->GetWay());
		pObj->m_pDestinationSignal->SetWay(pObj->GetWay());

		//进路道岔防护
		SETTICK
			Parse_Route_SwitchXioa(pObj,pDB->Switch.c_str());
		OUTTICK(STRTICK(Parse_Route_SwitchXioa))

		// 解析进路轨道防护
		SETTICK
			Parse_RouteTrackXioa(pObj,pDB->Track_Section.c_str(),pDB->Switch.c_str());
		OUTTICK(STRTICK(Parse_RouteTrackXioa))

		// 解析非CBTC中的敌对信号机
		SETTICK
			Parse_ConflictingSignalXioa(pObj->m_SignalClearCBI,pDB->Conflicting_Signal.c_str());
		OUTTICK(STRTICK(Parse_ConflictingSignalXioa))

		/// 解析非CBTC中的超限检查区段 = 侵限区段
		SETTICK
			Parse_TrackArrayXioa(pObj->m_aFoulingSection,pDB->Oversize_Inspection_Zone.c_str());
		OUTTICK(STRTICK(Parse_TrackArrayXioa))

		// 解析接近区段和延迟解锁时间-非CBTC
		pObj->m_nReleaseTimer = _ttoi(pDB->Delayed_Unlock_Time.c_str());
		Parse_ApproachXioa(pDB->Original_Signal.c_str(),pDB->Approach_Section.c_str(),false);

		// 析能安其他联锁对象-非CBTC
		SETTICK
			Parse_Route_Signal_Clear_Non_CBTC_Othe_ConditionXioa(pObj,pDB->Other_Interlock_object
		OUTTICK(STRTICK(Parse_Route_Signal_Clear_Non_CBTC_Othe_Condit

		// 解析-保护区段
		if(id == 20 && (_tcscmp(name,_T("CD1_ZG至F3_ZG"))) == 0)){
			// 不处理这个车辆段的
			int a = 0;
		}
		else if(id == 90 && (_tcscmp(name,_T("CD2_ZG至F6_ZG"))) == 0)){
			int a = 0;
		}
		else{
			Parse_OverlapXioa(pObj,pDB);
		}

		// 调整第一根和最后一根轨道上的信号机位置
		auto pFirst = pObj->GetFirstTrack();// 第一个轨道
		auto pLast = pObj->GetLastTrack();// 最后个轨道

		// 雄安的下行: 从右到左
		// 雄安的上行: 从左到右
		if (WAY_UP == pObj->GetWay())
		{
			if (pFirst)
			{// 如果是上行进路，始端信号机挂在第一根轨道左侧
				pFirst->SetLeftSignal(pObj->GetStart());
			}

			if (pLast)
			{
				pLast->SetRightSignal(pObj->GetDestination());
			}
		}else
		{
			if (pFirst)
			{
				pFirst->SetRightSignal(pObj->GetStart());
			}

			if (pLast)
			{
				pLast->SetLeftSignal(pObj->GetDestination());
			}
		}
	}
}

CATSStateParseXioa::CATSStateParseXioa()
{
	s_ptrXioa = this;
}

CATSStateParseXioa::~CATSStateParseXioa()
{
	s_ptrXioa = nullptr;
}

bool CATSStateParseXioa::Init()
{
	WStr db = ATSCfgSrv->GetValue("atsdb");
	if (db.empty())
	{
		AfxMessageBox(_T("缺失atsdb配置"));
		return false;
	}else
	{
		std::string buf;
		CATSFile::Read(WPath(WFmt( _T("\\%s"),db.c_str()).c_str()),buf);
		if (buf.empty())
		{
			AfxMessageBox(_T("缺失atsdb文件"));
			return false;
		}
	}

	CATSFile::Trace(db);
	auto file = WPath(WFmt( _T("\\%s"),db.c_str()).c_str());
	CATSFile::Parse(file.c_str(),CATSFile::from_file,[&](cstr &name,cstr &format,cstr &userdata,cstr &data)->bool
	{
		if (name=="Xioa_interlock" )
		{
			m_ilockXioa.Input((void*)data.c_str(),data.size());
		}
		return true;
	});

	// 状态的解析
	Parse();
	return true;
}

static stRouteEx g_arRouteXioa[]=
{
	{_T("VF2_XAHZL至F2_XAHZL"),_T("F2_XAHZL"),_T("2G_XAHZL"),WAY_UP,ASPECT_GREEN},
	{_T("VF1_XAHZL至F1_XAHZL"),_T("F1_XAHZL"),_T("3G_XAHZL"),WAY_UP,ASPECT_GREEN},
	{_T("VF5_XAHZL至F5_XAHZL"),_T("F5_XAHZL"),_T("1G_XAHZL"),WAY_UP,ASPECT_GREEN},
};

void CATSStateParseXioa::CompleteRoute()
{
//人为增加出段的进路，不然没法生成目的地路径
for (auto i = 0 ; i < _countof(g_arRouteXioa); i++)
{
	auto &info = g_arRouteXioa[i];
	auto ptr = LoadRouteXioa(info.RouteName.c_str());
	WStrVct vSig;
	WSeparate(_T('至'),info.RouteName.c_str(),vSig);
	ptr->m_pOriginalSignal = LoadSignalXioa(vSig[0].c_str());
	ptr->m_pTerminalSignal = LoadSignalXioa(vSig[1].c_str());
	ptr->m_pDestinationSignal = LoadSignalXioa(info.DestinationSignal.c_str());
	ptr->m_nTD = info.way;
	ptr->SetWay(info.way);
	ptr->m_nSignalAspect = info.aspect;
	ptr->m_pOriginalSignal->AddRoute(ptr);
	ptr->m_pDestinationSignal->AddBackRoute(ptr);

	WStr Overlap(info.DestinationSignal);
	Overlap.insert(Overlap.begin(),_T('O'));
	ptr->m_pOverlap = LoadOverlapBase(Overlap.c_str());
	ptr->m_pOverlap->SetRoute(ptr);


	WStrVct vTrack;
	WSeparate(_T(','),info.LogicTrack.c_str(),vTrack);
	WForStl(vTrack)
	{
		auto bDW = true;
		if ( -1 != (*it).find(_T('(')))
		{
			bDW = false;
			(*it).erase(0,1);
			(*it).pop_back();
		}

		auto pTrack = LoadLogicTrackXioa((*it).c_str(),bDW);
		ptr->m_aRouteTrack.push_back(pTrack);
	}

	// 调整第一根和最后一根轨道上的信号机位置
	auto pFirst = ptr->GetFirstTrack();// 第一个轨道
	auto pLast = ptr->GetLastTrack();// 最后个轨道

	// 雄安的下行: 从右到左
	// 雄安的上行: 从左到右
	if (WAY_UP == ptr->GetWay())
	{
		if (pFirst)
		{// 如果是上行进路，始端信号机挂在第一根轨道左侧
			pFirst->SetLeftSignal(ptr->GetStart());
		}
		if (pLast)
		{
			pLast->SetRightSignal(ptr->GetDestination());
		}
	}else
	{
		if (pFirst)
		{
			pFirst->SetRightSignal(ptr->GetStart());
		}

		if (pLast)
		{
			pLast->SetLeftSignal(ptr->GetDestination());
		}
	}
}

bool CATSStateParseXioa::Parse()
{
	CWTick tick;

	// 警告状态解析：IATSStateAlarmItem，暂无

	////////////////////////////////////////////////////////////////////////////////
	// 解析-车站，从ats_config.xml
	CompleteStation();// TODO:创建对象时，名字问题
	tick.Trace(WFmt("序列化车站,create=%-5d",StateMgr->GetCount()).c_str());
	tick.Set(0);

	////////////////////////////////////////////////////////////////////////////////
	// 这里最开始就要解析道岔、创建道岔和轨道
	m_ilockXioa.ForEach([&](ILockExcelInfoXioa* pItem)
	{
		pItem->ForEach<DB_RouteXioa>([&](DB_RouteXioa* ptr)->bool
		{
			// 解析道岔-这块要最开始就解析
			Parse_SwitchXioa(ptr->Switch.c_str());
			return true;
		});
	});
	int abc = 0;
	// 防淹门对象解析：IATSStateFD，暂无
	// SPK人防护开关对象解析：IATSStateSPK，暂无

	////////////////////////////////////////////////////////////////////////////////
	// 解析-自动折返进路
	m_ilockXioa.ForEach([&](ILockExcelInfoXioa* pItem)
	{
		pItem->ForEach<DB_AutoReturnRouteXioa>([&](DB_AutoReturnRouteXioa* ptr)->bool
		{
			Parse_AutoReturnRouteXioa(ptr);
			return true;
		});
});
	int a = 0;

	////////////////////////////////////////////////////////////////////////////////
	// 解析-进路-降级
	m_ilockXioa.ForEach([&](ILockExcelInfoXioa* pItem)
	{
		pItem->ForEach<DB_RouteXioa>([&](DB_RouteXioa* ptr)->bool
		{
			Parse_RouteXioa(ptr);
			return true;
		});
});
	////////////////////////////////////////////////////////////////////////////////
	///解析-进路-CBTC
	m_ilockXioa.ForEach([&](ILockExcelInfoXioa* pItem)
	{
		pItem->ForEach<DB_RouteXioa_CBTC>([&](DB_RouteXioa_CBTC* ptr)->bool
		{
			Parse_RouteXioa_CBTC(ptr);
			return true;
		});
});
	////////////////////////////////////////////////////////////////////////////////
	// 解析-引导进路
	m_ilockXioa.ForEach([&](ILockExcelInfoXioa* pItem)
	{
		pItem->ForEach<DB_GuideRouteXioa>([&](DB_GuideRouteXioa* ptr)->bool
		{
			Parse_GuideRouteXioa(ptr);
			return true;
		});
});
	////////////////////////////////////////////////////////////////////////////////
	// lyc:新增人为增加出端进路，不然没发生成目的路径
	CompleteRoute();

	////////////////////////////////////////////////////////////////////////////////
	//Train(列车)

	for (auto i = 0 ; i < 60; i++ )
	{
		//auto id = 1101+i;
		auto id = 1+i;
		auto pTrain = CREATE_STATEOBJ2<IATSStateTrain>(WFmt(_T("%03d"),id).c_str(),id);
		int a = 0;
	}

	tick.Trace(WFmtA("创建列车,count=%d,create=%-5d",60,StateMgr->GetCount()).c_str());
	tick.Set(0);

	auto N = StateMgr->GetCount();

	////////////////////////////////////////////////////////////////////////////////
	//Warn(报警)
	for (auto i = 0 ; i < 200; i++ )
	{
		CREATE_STATEOBJ2<IATSStateAlarmWork>(WFmt(_T("WARN%03d"),i+1).c_str(),i+1);
	}
	tick.Trace(WFmtA("创建报警,count=%d,create=%-5d",60,StateMgr->GetCount()).c_str());
	tick.Set(0);

	////////////////////////////////////////////////////////////////////////////////
	//Host(主机)
	for (auto i = 0 ; i < 100; i++ )
	{
		CREATE_STATEOBJ2<IATSStateHost>(WFmt(_T("HOST%03d"),i+1).c_str(),i+1);
	}
	tick.Trace(WFmtA("创建服务器,count=%d,create=%-5d",100,StateMgr->GetCount()).c_str());
	tick.Set(0);

	////////////////////////////////////////////////////////////////////////////////
	//配置限速
	CompleteLimit();

	CompleteOverlap();// 初始化触发保护区段中，触发解锁的轨道

	CompleteGlobal();// 全局类，统一关联其他设备

	CompleteLogin();// 登录信息，从数据库中

	CompleteConfig();// 完成所有配置信息
	return true;
}

void CATSStateParseXioa::CompleteStation()
{
	auto &xml = *ATSCfgSrv->GetXml(_T("ats_config"));
	ReadStation(xml);
}

struct DB_XML_STATION_XIOA
{
	DBVALUE Name;//站名
	DBVALUE Label;//标签
	DBVALUE StationId;//站ID
	DBVALUE InterlockId;//所属联锁区ID
	DBVALUE PSD;//屏蔽门
	DBVALUE Park;//类型: 0-正线，1-车辆段
	DBVALUE TurnbackType;//折返类型 3-存在可选折返方式(1-仅有直股折返;2-仅有弯股折返;3-混合折返)
	DBVALUE ZoneControl;//区域控制器(ZC)，名称
	IATSStateStation * ptr;
};

void CATSStateParseXioa::ReadStation(CWXml &xml)
{
	if(xml.FindElem(_T("root")))
	{
		xml.IntoElem();

		std::vector<DB_XML_STATION_XIOA> vStation;
		if (xml.FindElem(_T("Xioa_Station")))
		{
			xml.IntoElem();
			while (xml.FindElem(_T("Item")))
			{
				DB_XML_STATION_XIOA db;
				db.Name = xml.GetAttrib(_T("Name"));
				db.Label = xml.GetAttrib(_T("Label"));
				db.StationId = xml.GetAttrib(_T("StationId"));
				db.InterlockId = xml.GetAttrib(_T("InterlockId"));
				db.PSD= xml.GetAttrib(_T("PSD"));
				db.Park= xml.GetAttrib(_T("Park"));
				db.TurnbackType = xml.GetAttrib(_T("TurnbackType"));
				db.ZoneControl = xml.GetAttrib(_T("ZoneControl"));
				vStation.push_back(db);
			}
			xml.OutOfElem();
		}

		//先创建出所有的车站，保证其他设备可以引用车站对象
		WForStl(vStation)
		{
			auto &db = *it;
			auto id = _ttoi(db.StationId.c_str());
			auto sid = id;
			auto lid = _ttoi(db.InterlockId.c_str());
			auto pStation = CREATE_STATEOBJ<IATSStateStation>(db.Name.c_str(),id,sid,lid);
			pStation->SetLabel(db.Label.c_str());// 标签
			pStation->SetTurnbackType(_ttoi(db.TurnbackType.c_str()));// 折返类型
			auto pZC = LoadZC(db.ZoneControl.c_str());// 区域控制器
			if (pZC)
			{
				// 将车站和区域控制器(ZC)，相互关联
				pStation->SetZC(pZC);
				pZC->AddStation(pStation);
			}
			(*it).ptr = pStation;
		}

		//创建站台屏蔽门
		WForStl(vStation)
		{
			auto pStation = (*it).ptr;
			WStrVct vct;
			WSeparate(_T(','),(*it).PSD.c_str(),vct);
			WForStl(vct)// 11站PSD1-7G_XAHZL,11站PSD2-8G_XAHZL,11站PSD4-10G_XAHZL
			{
				WStrVct vct2;
				WSeparate(_T('-'),(*it).c_str(),vct2);// 11站PSD1 7G_XAHZL
				if (vct2.size()==2)
				{
					auto pDock = LoadDockXioa(vct2[0].c_str()); // 11站PSD1 创建屏蔽门站台，站台记录车站
					auto bUpWay = 0 == (*vct2[0].rbegin())%2;// 偶数是上行
					if (pDock)
					{
						pDock->SetWay(bUpWay?WAY_UP:WAY_DN);// 设置方向
						auto strLabel = bUpWay ? _T("上行站台") : _T("下行站台");
						//pDock->SetLabel(WFmt(_T("%s-%s"),pStation->GetLabel(),strLabel).c_str());
						pDock->SetLabel(WFmt(_T("%s-%s"),pStation->GetName(),strLabel).c_str());

						pDock->SetLabelXioa(WFmt(_T("%s-%s(%s)"),pStation->GetName(),strLabel,vct2[0].c_str()).c_str());
					}
					//pStation->SetDock(bUpWay,pDock);// 车站记录站台
					// lyc:修改
					pStation->SetDockXioa(bUpWay,pDock);// 车站记录站台

					// 处理轨道名7G_XAHZL
					auto pTrack = LoadTrackXioa(vct2[1].c_str());
					if ( pTrack )
					{
						// 将站台和轨道相互关联
						pDock->SetTrack(pTrack);
						pTrack->SetDock(pDock);
						WStr na = pTrack->GetName();// 7G_XAHZL
						//na.erase(0,1);

						// 将站台和区域紧急制动相互关联
						// lyc: 站台记录SPK好像没有什么用
						auto tmp_Name = (CString)pDock->GetName();// 11站PSD1
						// 11站PSD1 -> 11站SPKS1
						WStr SPKName = tmp_Name;
						WReplace(SPKName,_T("PSD"),_T("SPKS"));
						pDock->SetSPK(LoadSPKXioa(SPKName.c_str()));// 11站SPKS1
				pDock->SetDockType(_T("大站台"));
			}
		}
		}
	}
}

	// lyc: 雄安新增目的地状态对象的解析
	if (xml.FindElem(_T("Xioa_DcidTrack")))
	{
		xml.IntoElem();
		while (xml.FindElem(_T("Item")))
		{
			auto Track = xml.GetAttrib(_T("Track"));
			auto Dcid = xml.GetAttrib(_T("Dcid"));
			// auto Type = xml.GetAttrib(_T("Type"));
			DB_EXCEL_DCID db;
			db.Dcid = Dcid;
			db.Zones = Track;
			// 轨道和目的地相互关联
			Parse_Other_DCID_Xioa(&db);
		}
		xml.OutOfElem();
	}

	xml.OutOfElem();
	}
}

void CATSStateParseXioa::CompleteLimit()
{
	for (auto i = 0 ; i < 30; i++ )
	{
		CREATE_STATEOBJ2<IATSStateTrackLimit>(WFmt(_T("QDXS%02d"),i+1).c_str(),0);
	}
}

void CATSStateParseXioa::CompleteGlobal()
{
	auto pGlobal = CREATE_STATEOBJ2<IATSStateGlobal>(_T("Global"),0);
}

void CATSStateParseXioa::CompleteLogin()
{
	std::vector<_Ds> vInfo;
	CWDBAide db;
	if (ATSCfgSrv->GetDBCon(_T("ats"),&db))
	{
		db.Encode(_T("utf8"));
		// lyc: 修改 sql
		auto sql = WFmtA("SELECT * FROM xioa_ats.ats_login as a \
			inner join (\
				SELECT id as wid2,name as name2,wtype_id as wtype_id2,\
				sid as sid2 from xioa_platform.workstation \
			) as c on a.wid=c.wid2 \
			inner join (\
				select id as wtype_id3,name as name3 ,\
				code from xioa_platform.worktype\
			) as d on c.wtype_id2 = d.wtype_id3");

		db.Select(sql.c_str(),[&](CWDBAide&aide)->bool
		{
			_Ds info;
			auto pInfo = &info;
			aide.GetValue("id",pInfo->id);
			aide.GetValue("user",pInfo->user);
			aide.GetValue("pswd",pInfo->pswd);
			aide.GetValue("name2",pInfo->wst);
			aide.GetValue("wid",pInfo->wid);

			WStr code;
			aide.GetValue("code",code);
			if (code=="CC")
			{
				pInfo->atstype = ATSTYPE_CC;
			}else if (code=="LC")
			{
				pInfo->atstype = ATSTYPE_LC;
			}else if (code=="TC")
			{
				pInfo->atstype = ATSTYPE_TC;
			}else if (code=="SC")
			{
				pInfo->atstype = ATSTYPE_SC;
			}else if (code=="MC")
			{
				pInfo->atstype = ATSTYPE_MC;
			}else
			{
				pInfo->atstype = ATSTYPE_XC;
			}
			aide.GetValue("sid2",pInfo->sid);
			vInfo.push_back(info);
			return true;
		});
}

//创建用户信息
WForStl(vInfo)
{
	auto sid = (*it).sid ;
	auto lid = 0;
	auto uid = (*it).id ;
	auto user = (*it).user.c_str() ;
	auto pswd = (*it).pswd.c_str() ;
	auto atstype = (*it).atstype ;
	auto wst = (*it).wst.c_str() ;
	auto wid = (*it).wid;
	if (sid > 0)
	{
		auto pStation = FindStateStationObj((*it).sid);
		if (pStation)
		{
			lid = pStation->GetInterlockId();
		}
	}

	// 创建用户状态
	auto pInfo = CREATE_STATEOBJ2<IATSStateUser>(user,uid);
	pInfo->SetTable(uid,user,pswd,atstype,sid,lid,wst,wid);
	}

//创建登录状态
int id = 0;
ForEachStateObj(IATSStateUser,ptr,
{
	++id;
	auto pInfo = CREATE_STATEOBJ2<IATSStateLogin>(WFmt(_T("%d"),id).c_str(),id);
});
int a = 0;
}



void CATSStateParseXioa::CompleteConfig()
{
	auto &xml = *ATSCfgSrv->GetXml(_T("ats_config"));
	if (1)
	{
		if(xml.FindElem(_T("root")))
		{
			xml.IntoElem();

			if (xml.FindElem(_T("ATS")))
			{
				xml.IntoElem();
				if (xml.FindElem(_T("Route")))
				{
					xml.IntoElem();
					while (xml.FindElem(_T("Item")))
		{
			auto bARS = _ttoi(xml.GetAttrib(_T("ARS")).c_str())>0;
			if (!bARS)
			{
				auto Name = xml.GetAttrib(_T("Name"));
				if (Name.size()>7)
				{
					auto n = Name.find(_T("-Z"));
					if (-1 != n)
					{
						Name.pop_back();
						Name.pop_back();
					}

					auto pRoute = FindStateObj(IATSStateRoute,Name.c_str());
					if (pRoute)
					{
						pRoute->m_iConfigARS = (-1!=n)?2:1;
					}
				}else
				{
					auto pSignal = FindStateObj(IATSStateSignal,Name.c_str());
					if (pSignal)
					{
						pSignal->GetRouteIf([&](IATSStateRoute*qtr)->bool
						{
							qtr->m_iConfigARS = qtr->IsEnabledZF()?2:1;
							return false;
						});
					}
				}
			}
		}
		xml.OutOfElem();
	}
	xml.OutOfElem();
}

	////////////////////////////////////////////////////////////////////////////////
//公用参数


if (xml.FindElem(_T("CommonParm")))
{
	xml.IntoElem();
	while (xml.FindElem(_T("Item")))
	{
		static int id = 0;
		auto Name = xml.GetAttrib(_T("Name"));
		auto Min = xml.GetAttrib(_T("Min"));
		auto Max = xml.GetAttrib(_T("Max"));
		auto Cur = xml.GetAttrib(_T("Cur"));
		StateGlo->m_pCommon->AddParam(1,++id,Name.c_str(),_ttoi(Min.c_str()),_ttoi(Max.c_str()), _ttoi(Cur.c_str()));
	}
	xml.OutOfElem();
}

if (xml.FindElem(_T("IndividualParm")))
{
	xml.IntoElem();
	while (xml.FindElem(_T("Item")))
	{
		static int id = 0;
		auto Name = xml.GetAttrib(_T("Name"));
		auto Min = xml.GetAttrib(_T("Min"));
		auto Max = xml.GetAttrib(_T("Max"));
		auto Cur = xml.GetAttrib(_T("Cur"));
		StateGlo->m_pCommon->AddParam(3,++id,Name.c_str(),_ttoi(Min.c_str()),_ttoi(Max.c_str()), _ttoi(Cur.c_str()));
	}
	xml.OutOfElem();
}


	////////////////////////////////////////////////////////////////////////////////
//虚拟站台
if (xml.FindElem(_T("DcidTrackXioa")))
{
	xml.IntoElem();
	while (xml.FindElem(_T("Item")))
	{
		auto Track = xml.GetAttrib(_T("Track"));
		auto Type = xml.GetAttrib(_T("Type"));//<!-- Type:站台=1 折返轨=0 复合折返轨=3 -->
		auto Way = xml.GetAttrib(_T("Way"));// 方向
		auto L = xml.GetAttrib(_T("L"));
		auto R = xml.GetAttrib(_T("R"));

		if (!Track.empty())
		{
			WStr Label(Track);
			auto pTrack = FindStateObj(IATSStateTrack,Track.c_str());
			if (pTrack)
			{
				auto pStation = pTrack->GetStaPtr();
				if (pStation)
				{
					Label = pStation->GetLabel();
				}
			}
		auto Des = Type==_T("0")?_T("折返轨"):(Type==_T("4")?_T("转换轨"):_T("站
	Label += _T("-");
	Label += Des;

	if ( Type==_T("0") ||Type==_T("4"))
	{//转换轨和折返轨才是虚拟站台
		auto DockWay = WAY_UP;//上
		if(_tcscmp(Way.c_str(),_T("1")) == 0){
			DockWay = WAY_DN;
		}
		auto ptr = LoadVirtualDockXioa(Track.c_str(),DockWay,Type.c_str(),
		if (ptr)
		{
			ptr->SetSspL(L==_T("SSP")?SSP_OK:SSP_NO);
			ptr->SetSspR(R==_T("SSP")?SSP_OK:SSP_NO);
		}
	}
	}
}
xml.OutOfElem();
}

	////////////////////////////////////////////////////////////////////////////////
//风机
if (xml.FindElem(_T("ISCS_FJ")))
{
	xml.IntoElem();
	while (xml.FindElem(_T("Item")))
	{
		auto name = xml.GetAttrib(_T("name"));
		WStrVct vct;
		WSeparate(_T('-'),name.c_str(),vct);
		if (vct.size()>2)
		{
			static int id = 0;
			auto sid = _ttoi(vct[1].substr(2,2).c_str());
			auto pStation = FindStateStationObj(sid);
			if (pStation)
			{
				auto pInfo = CREATE_STATEOBJ2<ISCSStateObj>(name.c_str(),++id,pSta
				pInfo->SetIconType(ISCSStateObj::风机);
			}
		}
	}
	xml.OutOfElem();
}


	////////////////////////////////////////////////////////////////////////////////
//火灾

if (xml.FindElem(_T("ISCS_HZ")))
{
	xml.IntoElem();
	while (xml.FindElem(_T("Item")))
	{
		auto name = xml.GetAttrib(_T("name"));
		if (name.size() == 4)
		{
			auto sid = _ttoi(name.substr(2,2).c_str());
			auto pStation = FindStateStationObj(sid);
			if (pStation)
			{
				static int id = 0;
				auto pInfo = CREATE_STATEOBJ2<ISCSStateObj>(name .c_str(),++id,pStation);
				pInfo->SetIconType(ISCSStateObj::火灾);
			}
		}
	}
	xml.OutOfElem();
}


	////////////////////////////////////////////////////////////////////////////////
//水位

if (xml.FindElem(_T("ISCS_SHUIWEI")))
{
	xml.IntoElem();
	while (xml.FindElem(_T("Item")))
	{
		auto name = xml.GetAttrib(_T("name"));
		auto track = xml.GetAttrib(_T("track"));
		static int id = 0;
		auto pInfo = CREATE_STATEOBJ2<IATSStateSWBJ>(name.c_str(),++id,0);
		WStrVct vct;
		WSeparate(_T(','),track.c_str(),vct);
		WForStl(vct)
		{
			auto ptr = LoadTrack((*it).c_str());
			if (ptr)
			{
				ptr->SetSWBJ(pInfo);
				pInfo->AddTrack(ptr);
			}
		}
	xml.OutOfElem();
}

	////////////////////////////////////////////////////////////////////////////////
//温感

if (xml.FindElem(_T("ISCS_GWBJ")))
{
	xml.IntoElem();
	while (xml.FindElem(_T("Item")))
	{
		auto name = xml.GetAttrib(_T("name"));
		auto track = xml.GetAttrib(_T("track"));
		auto iscs = xml.GetAttrib(_T("iscs"));
		static int id = 0;
		auto pInfo = CREATE_STATEOBJ2<IATSStateGWBJ>(name.c_str(),++id,0);
		WStrVct vct;
		WSeparate(_T(','),track.c_str(),vct);
		WForStl(vct)
		{
			if (name=="GWGX15")
			{
				int a= 0;
			}

			auto ptr = LoadTrack((*it).c_str());
			if (ptr)
			{
				ptr->SetGWBJ(pInfo);
				pInfo->AddTrack(ptr);
			}
		}
		pInfo->AddIscs(iscs.c_str());

	}
	xml.OutOfElem();
}

	////////////////////////////////////////////////////////////////////////////////
//模拟器

if (xml.FindElem(_T("MNQ")))
{
	xml.IntoElem();
	while (xml.FindElem(_T("Item")))
	{
		auto name = xml.GetAttrib(_T("name"));
		if (!name.empty())
		{
			CREATE_STATEOBJ2<IATSStateMNQ>(name.c_str(),0);
		}
	}
	xml.OutOfElem();
}

	////////////////////////////////////////////////////////////////////////////////
//列车位状态

if (xml.FindElem(_T("TrainBits")))
{
	xml.IntoElem();
	while (xml.FindElem(_T("Item")))
	{
		auto name = xml.GetAttrib(_T("name"));
		auto mark = xml.GetAttrib(_T("mark"));
		auto bits = xml.GetAttrib(_T("bits"));
		IATSStateTrainBits::AddBits(name.c_str(),mark.c_str(),_ttoi(bits.c_str()));
	}
	xml.OutOfElem();
}


////变通进路
//if (xml.FindElem(_T("BTR")))
//{
//  xml.IntoElem();
//  while (xml.FindElem(_T("Item")))
//  {
//      auto name = xml.GetAttrib(_T("name"));
//      auto track1 = xml.GetAttrib(_T("track1"));
//      auto track2 = xml.GetAttrib(_T("track2"));
//
//      auto only = xml.GetAttrib(_T("only"));
//      auto pTurnback = CREATE_STATEOBJ2<IATSStateTurnback>(name.c_str(),0);
//      pTurnback->InitConfigTrack(track1.c_str(),track2.c_str());
//      pTurnback->SetOnly(_ttoi(only.c_str())>0);
//  }
//  xml.OutOfElem();
//}

////车站左右关系
//auto pre = (IATSStateStation*)0;


////默认当前站台到前方站台
//pre = 0;
//for(auto i = 1;  i <= 28; i++)
//{
//  auto cur = FindStateStationObj(i);
//  if (pre)
//  {
//      pre->GetDock(false)->SetNorNextDock(cur->GetDock(false));
//      cur->GetDock(false)->SetNorPrevDock(pre->GetDock(false));
//      cur->GetDock(true)->SetNorNextDock(pre->GetDock(true));
//      pre->GetDock(true)->SetNorPrevDock(cur->GetDock(true));
//  }
//  pre = cur;
//}


////配置能到达前方上行站台
//if (xml.FindElem(_T("NextPath")))
//{
//  xml.IntoElem();
//  while (xml.FindElem(_T("Item")))
//  {
//      auto sid1 = _ttoi(xml.GetAttrib(_T("sid1")).c_str());
//      auto sid2 = _ttoi(xml.GetAttrib(_T("sid2")).c_str());
//      auto dnway = xml.GetAttrib(_T("dnway"))==_T("true");
//
//      if (sid1 > sid2 )
//      {
//          std::swap(sid1,sid2);
//      }
//
//      auto pre = FindStateStationObj(sid1);
//      auto cur = FindStateStationObj(sid2);
//
//      if ( pre && cur )
//      {
//          if (dnway)
//          {
//              pre->GetDock(false)->SetRevNextDock(cur->GetDock(true));
//          }else
//          {
//              cur->GetDock(true)->SetRevNextDock(pre->GetDock(false));
//          }
//      }
//
//  }
//  xml.OutOfElem();
//}

	xml.OutOfElem();
	}
}
}
