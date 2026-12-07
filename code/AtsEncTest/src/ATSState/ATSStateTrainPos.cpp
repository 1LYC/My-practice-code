#include "stdafx.h"
#include "ATSStateTrainPos.h"


struct IATSStateTrainPos::INFO : public stAtsMsg
{
	ZERO_STRUCT(INFO);
	FUNC_RESET(INFO);
	tagTrainPos head; //车头位置
	tagTrainPos tail; //车尾位置
};

IATSStateTrainPos::IATSStateTrainPos(LPCTSTR name,int id,int sid,int lid)
	: IATSStateObj(name,id,sid,lid)
{
	m_pInfo = Create_MSG_DATA<MSG_ATS_Update_State,INFO>(m_spMsg,name,id,GetType());
}

int IATSStateTrainPos::GetType()
{
	return ATSSTATE_OBJ_TRAINPOS;
}

void IATSStateTrainPos::SetNetMsg(MsgHead*msg)
{
	__super::SetNetMsg(msg);
}

void IATSStateTrainPos::Update(int code,int data)
{
	__super::Update(code,data);
}

void IATSStateTrainPos::InitState()
{
	__super::InitState();
	m_pInfo->Reset();
}

void IATSStateTrainPos::SetHead(LPCTSTR route,float route_pos,LPCTSTR track,float track_pos,int pre_ent_state,int cur_ent_state)
{
	_tcscpy(m_pInfo->head.track,track);
	_tcscpy(m_pInfo->head.route,route);
	m_pInfo->head.track_pos = track_pos;
	m_pInfo->head.route_pos = route_pos;
	m_pInfo->head.pre_ent_state = pre_ent_state;
	m_pInfo->head.cur_ent_state = cur_ent_state;
}

void IATSStateTrainPos::SetTail(LPCTSTR route,float route_pos,LPCTSTR track,float track_pos,int pre_ent_state,int cur_ent_state)
{
	_tcscpy(m_pInfo->tail.track,track);
	_tcscpy(m_pInfo->tail.route,route);
	m_pInfo->tail.track_pos = track_pos;
	m_pInfo->tail.route_pos = route_pos;
	m_pInfo->tail.pre_ent_state = pre_ent_state;
	m_pInfo->tail.cur_ent_state = cur_ent_state;
}

LPCTSTR IATSStateTrainPos::GetHeadRoute()
{
	return m_pInfo->head.route;
}

float IATSStateTrainPos::GetHeadRoutePos()
{
	return m_pInfo->head.route_pos;
}

LPCTSTR IATSStateTrainPos::GetHeadTrack()
{
	return m_pInfo->head.track;
}

float IATSStateTrainPos::GetHeadTrackPos()
{
	return m_pInfo->head.track_pos;
}

LPCTSTR IATSStateTrainPos::GetTailRoute()
{
	return m_pInfo->tail.route;
}

float IATSStateTrainPos::GetTailRoutePos()
{
	return m_pInfo->tail.route_pos;
}

LPCTSTR IATSStateTrainPos::GetTailTrack()
{
	return m_pInfo->tail.track;
}

float IATSStateTrainPos::GetTailTrackPos()
{
	return m_pInfo->tail.track_pos;
}
