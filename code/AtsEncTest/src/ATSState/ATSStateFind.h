#pragma once


// 根据设备类型->遍历设备->执行回调->return false退出
#define ForEachStateObj(class_name,ptr,xps) \
	StateMgr->ForEach([&](IATSStateObj*_ptr)->bool \
	{\
		class_name * ptr = (class_name*)_ptr;\
		xps;\
		return true;\
	},CLASS_KEY<class_name>::KEY);

// 根据设备类型->遍历设备->执行回调->return true退出
#define FindIfStateObj(class_name,ptr,xps) \
	(class_name*)StateMgr->FindIf([&](IATSStateObj*_ptr)->bool \
	{\
		class_name * ptr = (class_name*)_ptr;\
		xps;\
		return false;\
	},CLASS_KEY<class_name>::KEY)

// 根据设备类型+设备名字->遍历设备名字->找了符合设备名的设备->退出
#define FindStateObj(class_name,name) \
	(class_name*)StateMgr->Find(name,CLASS_KEY<class_name>::KEY)

// 根据设备类型+设备名字->从设备名字数组中下标是index的数据->返回退出
#define GetStateObjAt(class_name,index) \
	(class_name*)StateMgr->GetAt(index,CLASS_KEY<class_name>::KEY)

// 根据车站id->返回车站对象
#define FindStateStationObj(nStationId) \
	(IATSStateStation*)StateMgr->FindIf([&](IATSStateObj*_ptr)->bool \
	{\
		return _ptr->GetStationId() == nStationId;\
	},CLASS_KEY<IATSStateStation>::KEY)

// 根据车站label->返回车站对象
#define FindStateStationObjByLabel(labelStr) \
	(IATSStateStation*)StateMgr->FindIf([&](IATSStateObj*_ptr)->bool \
	{\
	return !_tcsicmp(((IATSStateStation*)_ptr)->GetLabel(),labelStr);\
	},CLASS_KEY<IATSStateStation>::KEY)

// 根据列车车组号->返回列车对象
#define FindTrainByPvid(pvid) \
	(IATSStateTrain*)StateMgr->FindIf([&](IATSStateObj*_ptr)->bool \
	{\
		return !_tcsicmp(((IATSStateTrain*)_ptr)->GetPvid(),pvid);\
	},CLASS_KEY<IATSStateTrain>::KEY)

// 根据列车车次号(服务号)->返回列车对象
#define FindTrainByTid(tid) \
	(IATSStateTrain*)StateMgr->FindIf([&](IATSStateObj*_ptr)->bool \
	{\
		return _ttoi(tid) == _ttoi(((IATSStateTrain*)_ptr)->GetTid()); \
	},CLASS_KEY<IATSStateTrain>::KEY)

// 根据列车唯一识别号->返回列车对象
#define FindTrainByGuid(guid) \
	(IATSStateTrain*)StateMgr->FindIf([&](IATSStateObj*_ptr)->bool \
	{\
		return !_tcsicmp(((IATSStateTrain*)_ptr)->GetGuid(),guid);\
	},CLASS_KEY<IATSStateTrain>::KEY)

// 根据列车对象id也据说IATSStateObj的m_id->返回列车对象
#define FindTrainByID(id) \
	(IATSStateTrain*)StateMgr->FindIf([&](IATSStateObj*_ptr)->bool \
	{\
		return ((IATSStateTrain*)_ptr)->GetID()==id ;\
	},CLASS_KEY<IATSStateTrain>::KEY)

// 返回一个不活跃的列车对象
#define FindUnActiveTrain() \
	(IATSStateTrain*)StateMgr->FindIf([&](IATSStateObj*_ptr)->bool \
	{\
		return !((IATSStateTrain*)_ptr)->IsActive();\
	},CLASS_KEY<IATSStateTrain>::KEY)

// error-重复了
#define FindStateStationObj(nStationId) \
	(IATSStateStation*)StateMgr->FindIf([&](IATSStateObj*_ptr)->bool \
	{\
		return _ptr->GetStationId() == nStationId;\
	},CLASS_KEY<IATSStateStation>::KEY)

// 根据车站id拿取车站对象的名字
template<class T>
LPCTSTR GetStationName(int nStationId)
{
	auto pObj = FindStateStationObj(nStationId);
	if (pObj)
	{
		return pObj->GetName();
	}
	return _T("");
}

// 根据联锁id找列车对象，且联锁要是OK的
template<class T>
IATSStateStation * GetInterlockObj(int sid)
{
	int lid = 0;
	auto sta = FindStateStationObj(sid);
	if (sta)
	{
		lid = sta->GetInterlockId();
	}

	if (0 == lid)
	{
		return 0;
	}

	auto p = FindIfStateObj(IATSStateStation,ptr,
	{
		return lid == ptr->GetInterlockId() && ptr->IsInterlock();
	});
	return p;
}

#define FindStateInterlockObj(nStationId) GetInterlockObj<IATSStateStation>(nStationId);

// 根据【始端信号机名称】，查找进路（Route），把符合条件的进路指针放到容器 vct 里，最后返回找到的总条数。
template<class T>
int FindRouteByStart(LPCTSTR signal,ARRAY_ROUTE&vct,int aspect = ASPECT_BOTH)
{
	int n = 0;
	ForEachStateObj(IATSStateRoute,ptr,
	{
		if ( !_tcsicmp(signal,ptr->GetStart()->GetName()))
		{
			if ( ptr->IsLightAspect(aspect))
			{// 绿黄灯都亮起时
				n++;
				vct.push_back(ptr);
			}
		}
		return true;
	});
	return n;
}

// 根据【终点信号机匹配】，查找进路（Route），把符合条件的进路指针放到容器 vct 里，最后返回找到的总条数。
template<class T>
int FindRouteByDesition(LPCTSTR signal,ARRAY_ROUTE&vct,int aspect = ASPECT_BOTH)
{
	int n = 0;
	ForEachStateObj(IATSStateRoute,ptr,
	{
		if ( !_tcsicmp(signal,ptr->GetDestination()->GetName()))
		{
			if ( ptr->IsLightAspect(aspect))
			{
				n++;
				vct.push_back(ptr);
			}
		}
		return true;
	});
	return n;
}


// 根据轨道名称 + 运行方向，查找一条可以办理进路（SetupRoute，排列进路）的进路对象
template<class T>
IATSStateRoute * FindSetupRouteByTrack(LPCTSTR track,int way)
{
	//将联锁区范围缩短到相邻的联锁区，提高查找效率(时间复杂度还是O(N),只是判断提前了)
	auto pTrack = FindStateObj(IATSStateLogicTrack,track);
	if (pTrack)
	{
		int lid = pTrack->GetInterlockId();
		int m = lid-1;
		int n = lid+1;
		auto pObj = FindIfStateObj(IATSStateRoute,ptr,
		{
			if (ptr->GetWay()==way && ptr->HasArrange())
			{	// 这条进路的始端信号机所在联锁区，必须在 `lid-1 ~ lid+1` 范围内
				auto sig_lid = ptr->GetStart()->GetInterlockId();
				if ( sig_lid >=m && sig_lid <= n)
				{
					if ( ptr->GetRouteTrack(track))
					{
						return true;
					}
				}
			}
			return false;
		});

		return pObj;
	}

	return nullptr;
}

// 根据始端信号机名称，查找【第一条可以办理排列进路】的进路，找到立刻返回；找不到返回 nullptr。
template<class T>
IATSStateRoute * FindSetupRouteByStart(LPCTSTR signal)
{
	auto pObj = FindIfStateObj(IATSStateRoute,ptr,
	{
		if ( !_tcsicmp(ptr->GetStart()->GetName(),signal)  && ptr->HasArrange())
		{
			return true;
		}
		return false;
	});

	return pObj;
}

// 情况1-根据信号机名字->拿到信号机前面的所有进路->返回进路最后一个轨道上的站台，会延伸(递归)
template<class T>
IATSStateDock * FindFrontDockBySignal(LPCTSTR name)
{
	auto pSignal = FindStateObj(IATSStateSignal,name);
	if ( pSignal )
	{
		WForStl(pSignal->m_aRoute)
		{
			return FindFrontDockByRoute<T>(*it);
		}
	}
	return nullptr;
}


// 返回一条进路中最后一个轨道上的站台，会延伸(递归)
template<class T>
IATSStateDock * FindBackDockByRoute(IATSStateRoute*pRoute)
{
	if (!pRoute)
	{
		return nullptr;
	}
	auto aspect = ASPECT_GREEN;
	if ( !pRoute->IsLightAspect(aspect))
	{
		return nullptr;
	}

	auto pTrack = pRoute->GetLastTrack();
	while(pTrack)
	{
		auto dock = pTrack->GetDock();
		if (dock && !dock->IsVirtualDock())
		{
			return dock;
		}
		pTrack = pRoute->GetPrevTrack(pTrack);
	}

	// 向后遍历进路
	pRoute = pRoute->GetStart()->GetBackRouteIf([&](IATSStateRoute*ptr2)->bool
	{
		return ptr2->IsLightAspect(ASPECT_GREEN);
	});

	if (pRoute)
	{
		return FindBackDockByRoute<T>(pRoute);
	}
	return nullptr;
}

// 情况2-根据信号机名字->拿到信号机后面的所有进路->返回进路最后一个轨道上的站台，会延伸(递归)
template<class T>
IATSStateDock * FindBackDockBySignal(LPCTSTR name)
{
	auto pSignal = FindStateObj(IATSStateSignal,name);
	if ( pSignal )
	{
		auto pRoute = pSignal->GetBackRouteIf([&](IATSStateRoute*ptr)->bool
		{
			return ptr->IsLightAspect(ASPECT_GREEN);
		});

		return FindBackDockByRoute<T>(pRoute);
	}
	return nullptr;
}

// 根据区段名称、运行方向，查找所有包含这个轨道区段、并且满足信号显示条件的进路，放到数组里返回匹配数量
template<class T>
int FindRouteByTrack(LPCTSTR track,int way,ARRAY_ROUTE&vct,int aspect = ASPECT_BOTH)
{
	int n = 0;
	ForEachStateObj(IATSStateRoute,ptr,
	{
		if (ptr->GetWay()==way && ptr->IsLightAspect(aspect) && ptr->GetRouteTrack(track))
		{
			n++;
			vct.push_back(ptr);
		}
		return true;
	});
	return n;
}

// 返回一条进路中最后一个轨道上的站台，会延伸(递归)
template<class T>
IATSStateDock * FindFrontDockByRoute(IATSStateRoute*pRoute)
{
	if (!pRoute)
	{
		return nullptr;
	}

	// 判断这个进路是否满足方向标识
	auto aspect = ASPECT_GREEN;
	if ( !pRoute->IsLightAspect(aspect))
	{
		return nullptr;
	}

	// 返回进路最后一个轨道对应的站台
	auto dock = pRoute->GetLastTrack()->GetDock();
	if ( dock )
	{
		return dock;
	}

	// 递归-向后查找
	WForStl(pRoute->m_pDestinationSignal->m_aRoute)
	{
		return FindFrontDockByRoute<T>(*it);
	}

	return nullptr;
}

// 根据设备名字->找设备状态的联锁id->遍历所有开放的进路->判断是否满足进路建立条件->不满足关闭
template<class T>
void TryClearSignal(LPCTSTR name)
{
	auto pObj = FindStateObj(IATSStateObj,name);
	int lid = pObj->GetInterlockId();
	int m = lid-1;
	int n = lid+1;
	ForEachStateObj(IATSStateRoute,ptr,
	{
		if (ptr->IsOpen())
		{
			auto sig_lid = ptr->GetStart()->GetInterlockId();
			// 将联锁区范围缩短到相邻的联锁区
			if ( sig_lid >=m && sig_lid <= n)
			{
				ptr->TryClearSignal();
			}
		}
		return true;
	});
}
