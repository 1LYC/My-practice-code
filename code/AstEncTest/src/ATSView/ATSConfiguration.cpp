#include "stdafx.h"
#include "ATSConfiguration.h"
#include "..\ATSState\ATSStateParse.h"
#include "..\ATSPlan\ATSPlanWR.h"

extern WStr GetCellString(WXLNT_HANDLE h,int sheet,int row,int col);

static WStr out = atsdb;

void CATSConfiguration::Create()
{
    //Create2();
    return;

    WStr fileOther=WPath(_T("..\\doc\\S110703.xlsx"));
    WStr pathIlock=WPath(_T("..\\doc\\SZS1联锁表\\"));
    WStr filePlan=WPath(_T("..\\doc\\Z03022时刻表.xlsx"));
    WStr pathConfig=WPath(_T("\\Config\\"));

    CWTick tick;



    CATSFile::Trace(out.c_str());


    CATSFile::Parse(atsdb,CATSFile::from_file,[&](cstr &name,cstr &format,cstr &userdata,cstr &data)->bool
    {
    //    if (name=="z11007" || name=="z03023" )
    //    {
    //        CATSFile::AddDb(out.c_str(),(void*)data.c_str(),data.size(),name.c_str(),"excel","plan",true);
    //    }else
    //
    //    if (name=="other")
    //    {
    //        CATSFile::AddDb(out.c_str(),(void*)data.c_str(),data.size(),name.c_str(),"excel","base",true);
    //    }
    //
        return true;
    });
    return ;

    std::string buf;
    CATSFile::Read((pathConfig+_T("ats_config.xml")).c_str(),buf);
    if (buf.size() > 0)
    {
        CATSFile::AddDb(out.c_str(),(void*)buf.c_str(),buf.size(),"ats_config","xml","base",true);
    }

    CATSStateParseOther other;
    other.LoadExcel(fileOther.c_str());
    other.Output([&](void*data,int size)
    {
        CATSFile::AddDb(out.c_str(),data,size,"other","excel","base",true);
    });

    CATSStateParseILock ilock;
    ilock.LoadExcel((pathIlock+_T("唯亭站贯通前.xlsx")).c_str(),1);
    //ilock.LoadExcel((pathIlock+_T("唯亭站贯通后.xlsx")).c_str(),1);
    ilock.LoadExcel((pathIlock+_T("正仪站.xlsx")).c_str(),4);
    ilock.LoadExcel((pathIlock+_T("祖冲之公园站.xlsx")).c_str(),6);
    ilock.LoadExcel((pathIlock+_T("共青站.xlsx")).c_str(),8);
    ilock.LoadExcel((pathIlock+_T("玉山广场站.xlsx")).c_str(),11);
    ilock.LoadExcel((pathIlock+_T("顺帆北路站.xlsx")).c_str(),15);
    ilock.LoadExcel((pathIlock+_T("兵希站.xlsx")).c_str(),18);
    ilock.LoadExcel((pathIlock+_T("夏驾河公园站.xlsx")).c_str(),19);
    ilock.LoadExcel((pathIlock+_T("章基路南站.xlsx")).c_str(),21);
    ilock.LoadExcel((pathIlock+_T("菉葭站.xlsx")).c_str(),24);
    ilock.LoadExcel((pathIlock+_T("集善站.xlsx")).c_str(),26);
    ilock.LoadExcel((pathIlock+_T("花桥站.xlsx")).c_str(),28);
    ilock.LoadExcel((pathIlock+_T("朝阳路车辆段.xlsx")).c_str(),80);
    ilock.LoadExcel((pathIlock+_T("花桥停车场.xlsx")).c_str(),90);
    ilock.LoadExcel((pathIlock+_T("朝阳路试车线.xlsx")).c_str(),81);

    ilock.Output([&](void*data,int size)
    {
        CATSFile::AddDb(out.c_str(),data,size,"interlock","excel","base",true);
    });

    CATSStateParsePlan plan;
    plan.LoadExcel(filePlan.c_str());
    plan.Output([&](void*data,int size)
    {
        CATSFile::AddDb(out.c_str(),data,size,"z03022","excel","plan",true);
    });

    auto n = tick.Get(0);
    auto a = 0;
}

void CATSConfiguration::Create2()
{
    WStr fileOther=WPath(_T("..\\doc\\贯通后Base.xlsx"));
    WStr pathIlock=WPath(_T("..\\doc\\SZS1联锁表\\"));

    WStr filePlan=WPath(_T("..\\doc\\Z03022时刻表.xlsx"));
    WStr pathConfig=WPath(_T("\\Config\\"));

    CWTick tick;


    CATSFile::Trace(out.c_str());


    CATSFile read;

    std::string buf;
    read.Read("全线图0618",buf);
    if (buf.size() > 0)
    {
        CATSFile::AddDb(out.c_str(),(void*)buf.c_str(),buf.size(),"贯通后全线图","ats","map",true);
    }

    return;

/*
CATSStateParseILock ilock;
ilock.LoadExcel((pathIlock+_T("唯亭站贯通后.xlsx")).c_str(),1);
ilock.LoadExcel((pathIlock+_T("正仪站.xlsx")).c_str(),4);
ilock.LoadExcel((pathIlock+_T("祖冲之公园站.xlsx")).c_str(),6);
ilock.LoadExcel((pathIlock+_T("共青站.xlsx")).c_str(),8);
ilock.LoadExcel((pathIlock+_T("玉山广场站.xlsx")).c_str(),11);
ilock.LoadExcel((pathIlock+_T("顺帆北路站.xlsx")).c_str(),15);
ilock.LoadExcel((pathIlock+_T("兵希站.xlsx")).c_str(),18);
ilock.LoadExcel((pathIlock+_T("夏驾河公园站.xlsx")).c_str(),19);
ilock.LoadExcel((pathIlock+_T("章基路南站.xlsx")).c_str(),21);
ilock.LoadExcel((pathIlock+_T("菉葭站.xlsx")).c_str(),24);
ilock.LoadExcel((pathIlock+_T("集善站.xlsx")).c_str(),26);
ilock.LoadExcel((pathIlock+_T("花桥站.xlsx")).c_str(),28);
ilock.LoadExcel((pathIlock+_T("朝阳路车辆段.xlsx")).c_str(),80);
ilock.LoadExcel((pathIlock+_T("花桥停车场.xlsx")).c_str(),90);
ilock.LoadExcel((pathIlock+_T("朝阳路试车线.xlsx")).c_str(),81);
ilock.Output([&](void*data,int size)
{
    CATSFile::AddDb(out.c_str(),data,size,"interlock2","excel","base",true);
});
*/

CATSStateParseOther other;
other.LoadExcel(fileOther.c_str());

other.Output([&](void*data,int size)
{
    CATSFile::AddDb(out.c_str(),data,size,"other3","excel","base",true);
});

auto n = tick.Get(0);
auto a = 0;
}

// lyc:新增
void CATSConfiguration::CreateAtsILockXioa(LPCTSTR path)
{
    WStr db = ATSCfgSrv->GetValue("atsdb");
    CATSFile::Trace(db);
    WStr pathIlock=path;
    if (pathIlock.empty())
    {
        return;
    }
    CATSStateParseILockXioa ilock;
    ilock.LoadExcel((pathIlock+_T("\\雄安航站楼站联锁区联锁表v0.2.0.xlsx")).c_str(),1);
    ilock.LoadExcel((pathIlock+_T("\\雄安站联锁区联锁表v0.3.0.xlsx")).c_str(),2);
    ilock.LoadExcel((pathIlock+_T("\\霸州开发区站联锁区联锁表v0.2.0.xlsx")).c_str(),3);
    ilock.LoadExcel((pathIlock+_T("\\永清临空站联锁区联锁表v0.3.0.xlsx")).c_str(),4);

    /*ilock.LoadExcel((pathIlock+_T("\\雄安航站楼联锁表.xlsx")).c_str(),1);
ilock.LoadExcel((pathIlock+_T("\\雄安联锁表.xlsx")).c_str(),2);
ilock.LoadExcel((pathIlock+_T("\\霸州联锁表.xlsx")).c_str(),3);
ilock.LoadExcel((pathIlock+_T("\\永清联锁表.xlsx")).c_str(),4);*/

    ilock.Output([&](void*data,int size)
{
    CATSFile::AddDb(db.c_str(),data,size,"Xioa_interlock","excel","base",true);
});
CATSFile::Trace(db);
int a = 0;
}

void CATSConfiguration::CreateAtsILock(LPCTSTR path)
{

    WStr db = ATSCfgSrv->GetValue("atsdb");
    //CATSFile::Rename(db.c_str(),"interlock3","interlock2");
    CATSFile::Trace(db);
    //WStr pathIlock=WPath(_T("..\\doc\\SZS1联锁表\\"));
    WStr pathIlock=path;
    if (pathIlock.empty())
    {
    return;
}
CATSStateParseILock ilock;
ilock.LoadExcel((pathIlock+_T("\\01唯亭站.xlsx")).c_str(),1);

//ilock.LoadExcel((pathIlock+_T("唯亭站贯通后.xlsx")).c_str(),1);
//ilock.LoadExcel((pathIlock+_T("正仪站.xlsx")).c_str(),4);
//ilock.LoadExcel((pathIlock+_T("祖冲之公园站.xlsx")).c_str(),6);
//ilock.LoadExcel((pathIlock+_T("共青站.xlsx")).c_str(),8);
//ilock.LoadExcel((pathIlock+_T("玉山广场站.xlsx")).c_str(),11);
//ilock.LoadExcel((pathIlock+_T("顺帆北路站.xlsx")).c_str(),15);
//ilock.LoadExcel((pathIlock+_T("兵希站.xlsx")).c_str(),18);
//ilock.LoadExcel((pathIlock+_T("夏驾河公园站.xlsx")).c_str(),19);
//ilock.LoadExcel((pathIlock+_T("章基路南站.xlsx")).c_str(),21);
//ilock.LoadExcel((pathIlock+_T("菉葭站.xlsx")).c_str(),24);
//ilock.LoadExcel((pathIlock+_T("集善站.xlsx")).c_str(),26);
//ilock.LoadExcel((pathIlock+_T("花桥站.xlsx")).c_str(),28);
//ilock.LoadExcel((pathIlock+_T("朝阳路车辆段.xlsx")).c_str(),80);
//ilock.LoadExcel((pathIlock+_T("花桥停车场.xlsx")).c_str(),90);
//ilock.LoadExcel((pathIlock+_T("朝阳路试车线.xlsx")).c_str(),81);
int c = 0;

ilock.Output([&](void*data,int size)
{
    CATSFile::AddDb(db.c_str(),data,size,"interlock3","excel","base",true);
});

CATSFile::Trace(db);
int a = 0;
}


//
class TestExcelInfo : public IATSExcel
{
public:
    TestExcelInfo()
    {
        Register(new tagSheetData<DB_EXCEL_YDQ>());
    }
};

void CATSConfiguration::CreateAtsOther(LPCTSTR file)
{

    auto dst = WPath(out.c_str());

    CATSFile::Trace(dst.c_str());
    WStr fileBase=file;
    CATSStateParseOther other;
    other.LoadExcel(fileBase.c_str());
    other.Output([&](void*data,int size)
    {
        CATSFile::AddDb(dst.c_str(),data,size,"other3","excel","base",true);
    });
}

void CATSConfiguration::CreateAtsMap()
{
    CreateAtsILock(_T(""));

    WStr db = ATSCfgSrv->GetValue("atsdb");

    WStr station;

    WStr pathMapCC = WPath(_T("..\\doc\\CC\\"));
    WStr pathMapLC = WPath(_T("..\\doc\\LATS\\"));
    WStr pathMapCI = WPath(_T("..\\doc\\ILOCK\\"));

    CATSFile::Trace(db.c_str());

    //WStr dst = ATSJson->GetAtsMapFile();
    //CATSFile::Trace(dst.c_str());
}

void CATSConfiguration::Parse()
{

}

void CATSConfiguration::CreateAtsPlan(LPCTSTR name,LPCTSTR file)
{
    //
    //CATSFile::Trace(out.c_str());
    //WStr filePlan=_T("F:\\doc\\Z03024时刻表.xlsx");//WPath(_T("F:\\doc\\Z03022时刻表.xlsx"));
    //WStr filePlan=_T("D:\\doc\\Z03022时刻表.xlsx");//WPath(_T("F:\\doc\\Z03022时刻表.xlsx"));

    auto dst = WPathFmt(atsdb);

    CATSStateParsePlan plan;
    plan.LoadExcel(file);
    plan.SortNo();
    //plan.SaveTable(_T("z03024"));
    plan.Output([&](void*data,int size)
    {
        CATSFile::AddDb(dst.c_str(),data,size,name,"excel","plan",true);
    });
    CATSFile::Trace(atsdb);
    int a = 0;
}

void CATSConfiguration::SavePlan(LPCTSTR table)
{

    CATSFile::Trace(atsdb);
    int a = 0;
    CATSFile::Parse(atsdb,CATSFile::from_file,[&](cstr &name,cstr &format,cstr &userdata,cstr &data)->bool
    {
        if ( name==table )
        {
            CATSPlanWR wr;
            wr.Input((void*)data.c_str(),data.size());
            wr.SaveTable(WFmt(_T("plan_%s"),table).c_str() );
        }
        return true;
    });
    CATSFile::Trace(atsdb);
    int b = 0;
}

void CATSConfiguration::CreateScene(LPCTSTR filepath,std::function<void(const Json::Value &js)> f)
{
    //WStr filePlan = _T("D:\\Scene.xlsx");
    //WStr filePlan=_T("F:\\doc\\Scene.xlsx");//WPath(_T("F:\\doc\\Z03022时刻表.xlsx"));
    auto h = WXnlt_Open(STRINGtoUTF8(filepath).c_str());
    if ( h )
    {
        auto sheet_index = WXnlt_GetSheetIndex(h, STRINGtoUTF8(_T("场景")).c_str());
        if (-1 != sheet_index )
        {
            auto sheet = sheet_index;
            int row_count = WXnlt_GetSheetRowCount(h,sheet);
            int col_count = WXnlt_GetSheetColCount(h,sheet);
            Json::Value js;

            for (auto i = 2; i <= row_count; i++ )
            {
                auto k = Json::UInt(i-2);

                int col = 1;

                WStr str;

                str = GetCellString(h,sheet,i,col++);
                js["step"][k]["id"] = _ttoi(str.c_str());

                str = GetCellString(h,sheet,i,col++);
                js["step"][k]["Name"] = str;

                str = GetCellString(h,sheet,i,col++);
                js["step"][k]["MainIndex"] = _ttoi(str.c_str());

                str = GetCellString(h,sheet,i,col++);
                js["step"][k]["SubIndex"] = _ttoi(str.c_str());

                str = GetCellString(h,sheet,i,col++);
                js["step"][k]["SysType"] = str;

                str = GetCellString(h,sheet,i,col++);
                js["step"][k]["PostType"] = str;

                str = GetCellString(h,sheet,i,col++);
                js["step"][k]["Type"]    = str;

                str = GetCellString(h,sheet,i,col++);
                js["step"][k]["objType"] = str;

                str = GetCellString(h,sheet,i,col++);
                js["step"][k]["cmdType"] = str;

                str = GetCellString(h,sheet,i,col++);
                js["step"][k]["objName"] = str;

                str = GetCellString(h,sheet,i,col++);
                js["step"][k]["content1"] = str;

                str = GetCellString(h,sheet,i,col++);
                js["step"][k]["content2"] = str;

                str = GetCellString(h,sheet,i,col++);
                js["step"][k]["DelayTime"] = _ttoi(str.c_str());

            auto d = js.toStyledString();
            int aaa = 0;
        }

        f(js);
        }
        WXnlt_Delete(h);
    }
}

struct DB_EXCEL_SMBC
{
    DBVALUE    station;
    DBVALUE    dst_station1;
    DBVALUE    dst_ttl1;
    DBVALUE    dst_station2;
    DBVALUE    dst_ttl3;
};

SET_EXCEL_SHEET_INFO(DB_EXCEL_SMBC,2,3,_T("常规首班车"));

class SMBExcel
{
public:
    SMBExcel()
    {
        ATSCfgSrv->GetDBCon(_T("ats"),&aide);

        aide.Encode("utf8");
    }

    void Load(LPCTSTR plan,LPCTSTR file)
    {
        m_plan = plan;
        auto h = WXnlt_Open(STRINGtoUTF8(file).c_str());
        if ( h )
        {
            int sheet = 1;
            int row_count = WXnlt_GetSheetRowCount(h,sheet);
            int col_count = WXnlt_GetSheetColCount(h,sheet);
            for (auto i = 3; i <= row_count; i++)
            {
                ReadSBC(h,sheet,i);
                ReadMBC(h,sheet,i);
            }
            WXnlt_Delete(h);
        }
    }

    void ReadSBC(WXLNT_HANDLE h,int sheet,int row)
{
WStr kun;
WStr hua = DoubleStrTime2Int(GetCellString(h,sheet,row,1));
WStr sta = GetCellString(h,sheet,row,2);
WStr huo = DoubleStrTime2Int(GetCellString(h,sheet,row,3));
WStr fen;
auto sql = WFmtA("INSERT INTO smbc(plan,sbc,mbc,kun,hua,sta,huo,fen)");

aide.Insert(sql.c_str());
}

void ReadMBC(WXLNT_HANDLE h,int sheet,int row)
{
    WStr kun = DoubleStrTime2Int(GetCellString(h,sheet,row,5));
    WStr hua = DoubleStrTime2Int(GetCellString(h,sheet,row,6));
    WStr sta = GetCellString(h,sheet,row,7);
    WStr huo = DoubleStrTime2Int(GetCellString(h,sheet,row,8));
    WStr fen = DoubleStrTime2Int(GetCellString(h,sheet,row,9));

    auto sql = WFmtA("INSERT INTO smbc(plan,sbc,mbc,kun,hua,sta,huo,fen)");

    aide.Insert(sql.c_str());
}

WStr DoubleStrTime2Int(const WStr & str)
{
    if (str.empty() || str=="-")
    {
        return _T("");
    }

    auto time = atof(str.c_str());
    auto val = time * 24 * 3600;
    int sec = (val+0.5)*10/10;
    auto h = sec/3600;
    auto m = sec/60%60;
    auto s = sec%60;
    return WFmt(_T("%02d:%02d:%02d"),h,m,s);
}
CWDBAide aide;

WStr m_plan;
};

void CATSConfiguration::CreateAtsPlanSMBC()
{
    return;

    WStr file=_T("E:\\0923\\S11\\苏州S11现场工程1022\\doc\\Z03022S.xlsx");
    SMBExcel info;
    info.Load("z03022",file.c_str());
}

void Trace(DB_TTL*);
void CATSConfiguration::Trace()
{
    auto table = _T("Z03037");
    CATSFile::Trace(atsdb);
    CATSFile::Parse(atsdb,CATSFile::from_file,[&](cstr &name,cstr &format,cstr &userdata,cstr &data)->bool
    {
        if ( name==table )
        {
            CATSPlanWR wr;
            wr.Input((void*)data.c_str(),data.size());
            wr.Query([&](DB_TTL*ptr)
            {
                if (ptr->ID==43)
                {
                    ::Trace(ptr);
                }
            });

            //wr.SaveTable(WFmt(_T("plan_%s"),table).c_str() );
        }
        return true;
    });
}
