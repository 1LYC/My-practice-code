#pragma once

/*
  列车信息分支：位置信息
*/
class ATSSTATE_CLASS IATSStateTrainPos : public IATSStateObj
{
public:
	IATSStateTrainPos(LPCTSTR name,int id,int sid,int lid);
	virtual int				GetType();
	virtual void			SetNetMsg(MsgHead*);
	virtual void			Update(int code=0,int data=0);
	virtual void			InitState();
public:
	void					SetHead(LPCTSTR route,float route_pos,LPCTSTR track,float track_pos,int pre_state,int cur_state);
	void					SetTail(LPCTSTR route,float route_pos,LPCTSTR track,float track_pos,int pre_state,int cur_state);
	LPCTSTR					GetHeadRoute();
	float					GetHeadRoutePos();
	LPCTSTR					GetHeadTrack();
	float					GetHeadTrackPos();
	LPCTSTR					GetTailRoute();
	float					GetTailRoutePos();
	LPCTSTR					GetTailTrack();
	float					GetTailTrackPos();
private:
	struct INFO;
	INFO *					m_pInfo;
public:
};
