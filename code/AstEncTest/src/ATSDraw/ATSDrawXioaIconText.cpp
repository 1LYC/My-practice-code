#include "stdafx.h"
#include "ATSDrawXioa.h"


enum Lamp_Wrap
{
	LAMP_NAME,
	LAMP_ICON,
};

CATSDrawXioaIconText::CATSDrawXioaIconText()
{
	m_nType = ATSDRAW_OBJ_XIOA_ICON_TEXT;
	OnCreateWrap();
}

CATSDrawXioaIconText::CATSDrawXioaIconText(const CATSDrawXioaIconText& src)
	:CATSDrawXioaObj(src)
{
	m_pic_name = src.m_pic_name;
	OnInitMember();
	OnCreateWrap();
}

void CATSDrawXioaIconText::SetAttribute(LPCTSTR pstrName,COleVariant varValue)
{
	if(_tcscmp(pstrName, _T("图片名")) == 0 )
	{
		SetPicName(CString(varValue.bstrVal));
	}
	else
		__super::SetAttribute(pstrName,varValue);
}

int CATSDrawXioaIconText::GetAttributeList(std::vector<ShapeAttribute>&vList)
{
	__super::GetAttributeList(vList);

	//vList.push_back(GetAttribute(_T("图片名")));
	return vList.size();
}

ShapeAttribute CATSDrawXioaIconText::GetAttribute(LPCTSTR pstrName)
{
	if(_tcscmp(pstrName, _T("图片名")) == 0 )
	{
		return ShapeAttribute(ShapeAttribute::SA_Text,pstrName,m_pic_name.c_str(),pstrName);
	}
	return __super::GetAttribute(pstrName);
}

void CATSDrawXioaIconText::Serialize(CArchive& ar)
{
	__super::Serialize(ar);

}

IATSDrawObj * CATSDrawXioaIconText::Clone()
{
	return new CATSDrawXioaIconText(*this);
}

IATSDrawObj* CATSDrawXioaIconText::IsPtInObj(const CPoint &pt)
{
	auto obj = __super::IsPtInObj(pt);
	return obj;
}

IATSDrawObj* CATSDrawXioaIconText::IsPtInRegon(const CPoint &pt)
{
	if ( IsModeDraw())
	{
		return __super::IsPtInRegon(pt);
	}else
	{
		return m_pIcon->GetRect().Contains(P2PF(pt))?this:0;
	}
	return 0;
}

void CATSDrawXioaIconText::CreateObj()
{
	m_pic_name = _T("red_lamp");

	m_pName = new CATSDrawBaseText;
	m_pName->CreateObj();
	OnAddObj(m_pName);

	m_pIcon= new CATSDrawBasePicture(PIC_FILE_PATH(m_pic_name.c_str()),16,16);
	m_pIcon->CreateObj();
	m_pIcon->SetVisible(FALSE);
	m_pIcon->SetTransparent(TRUE);
	OnAddObj(m_pIcon);

	m_pArrow = new CATSDrawBaseLine();
	m_pArrow->CreateObj();
	OnAddObj(m_pArrow);

	m_pCircle = new CATSDrawBaseCircle(7);
	m_pCircle->CreateObj();
	OnAddObj(m_pCircle);

	//m_pWrap->InitShow(LAMP_ICON,std::bind(&CATSDrawBasePicture::SetVisible,m_pIcon,WTR1),true);
	m_pWrap->InitShow(LAMP_ICON,std::bind(&CATSDrawBaseCircle::SetVisible,m_pCircle,WTR1),true);
}

void CATSDrawXioaIconText::AdjustObj()
{
	VCT_POINTF vct;
	vct.resize(12);

	m_pic_name = _T("red_lamp");

	m_pName = (CATSDrawBaseText*)GetObj(0);
	m_pName->SetTextColor(Color::White);
	m_pName->AdjustObj();

	m_pIcon->AdjustObj();

	auto rd = m_pIcon->GetRect();
	auto rf = m_pName->GetRect();
	m_pName->Offset(0,RectHeight(rd)/2+RectHeight(rf));

	CString str;
	str.Format(_T("指示灯%d"),m_pName->GetId());
	SetName(str);

	vct[0] = m_point;

	vct[1] = m_point;
	vct[1].X -= 16;

	// lyc:新增
	m_pArrow->SetLinePoint(&vct[0],2);
	auto color = (UINT)COLOR_GD_GRAY;
	m_pArrow->SetLineInfo(color,0,3);
	m_pArrow->SetEndCap(LineCapArrowAnchor);
	m_pArrow->Offset(-10,0);
	m_pArrow->AdjustObj();

	m_pCircle->SetFillColor(R_G_B_255(13,254,13));
	m_pCircle->SetLineColor(Color::White);
	m_pCircle->SetLineShow(false);
	m_pCircle->AdjustObj();

	UpdateData();
}

void CATSDrawXioaIconText::OnDrawStyle(CDC *pDC,const CRect& rc)
{
	if (!IsModeDraw())
	{
		if ( IsSelected())
		{
			Graphics g(pDC->GetSafeHdc());
			g.SetSmoothingMode(SmoothingModeHighQuality);
			g.DrawRectangle(&Pen(Color::White,2),m_pIcon->GetRect());
		}
	}else
	{
		__super::OnDrawStyle(pDC,rc);
	}
}

void CATSDrawXioaIconText::SetPicName(LPCTSTR pic)
{
	m_pic_name = pic;
	m_pIcon->SetPicPath(PIC_FILE_PATH(pic));
}

LPCTSTR CATSDrawXioaIconText::GetPicName()
{
	return m_pic_name.c_str();
}

void CATSDrawXioaIconText::OnInitMember()
{
	int index = 0;
	OnSetMember(m_pName    ,this,index++);
	OnSetMember(m_pIcon  ,  this,index++);
}

void CATSDrawXioaIconText::SetRoundRed()
{
	m_pCircle->SetFillColor(R_G_B_255(255,0,0));
	m_pCircle->SetLineColor(R_G_B_255(255,0,0));
	m_pCircle->SetLineShow(true);

	auto color = (UINT)COLOR_GD_GRAY;
	m_pArrow->SetLineInfo(color,0,3);
}

void CATSDrawXioaIconText::SetRoundGray()
{
	auto color = (UINT)COLOR_GD_GRAY;
	m_pCircle->SetFillColor(color);
	m_pCircle->SetLineColor(color);
	m_pCircle->SetLineShow(true);
	m_pArrow->SetLineInfo(color,0,3);
}

void CATSDrawXioaIconText::SetRoundYellow()
{
	m_pCircle->SetFillColor(R_G_B_255(255,255,0));
	m_pCircle->SetLineColor(R_G_B_255(255,255,0));
	m_pCircle->SetLineShow(true);

	auto color = (UINT)COLOR_GD_GRAY;
	m_pArrow->SetLineInfo(color,0,3);
}

void CATSDrawXioaIconText::SetRoundGreen()
{
	m_pCircle->SetFillColor(R_G_B_255(0,255,0));
	m_pCircle->SetLineColor(R_G_B_255(0,255,0));
	m_pCircle->SetLineShow(true);

	auto color = (UINT)COLOR_GD_GRAY;
	m_pArrow->SetLineInfo(color,0,3);
}

void CATSDrawXioaIconText::SetSquareRed()
{
	SetPicName(_T("square_red_lamp"));

}

void CATSDrawXioaIconText::SetSquareGray()
{
	SetPicName(_T("square_gray_lamp"));
}

void CATSDrawXioaIconText::SetSquareGreen()
{
	SetPicName(_T("square_green_lamp"));

}

struct stLamp2
{
	WStr str;
};
stLamp2 g_fm[]=
{
	{_T("站中控按钮")},
	{_T("全站点灯")},
	{_T("计轴复位")},
	{_T("全站信号封锁")},
	{_T("全站限速")},
};


void CATSDrawXioaIconText::SetActive(bool bActive)
{
	if ( !_tcscicmp(GetName(),_T("站中控按钮")) ||
		!_tcscicmp(GetName(),_T("全站点灯")) || !_tcscicmp(GetName(),_T("全站信号封锁"))) ||
		!_tcscicmp(GetName(),_T("同步检查"))) || !_tcscicmp(GetName(),_T("全线临时限速"))) ||
		_tcsstr(GetName(),_T("全局GAMA")) || _tcsstr(GetName(),_T("疏散")) || _tcsstr(GetName(),_T("计轴有效"))))
	{
		SetSquareGray();
	}else if ( _tcsstr(GetProp(),_T("ATC")) ||
		_tcsstr(GetName(),_T("清客确认")) || _tcsstr(GetName(),_T("计轴切除")) ||
		_tcsstr(GetName(),_T("灯丝报警")) ||
		_tcsstr(GetName(),_T("电铃")) || _tcsstr(GetName(),_T("全站限速")) || _tcsstr(GetName(),_T("挤岔")) )
	{
		SetVisible(FALSE);
	}else
	{
		SetRoundGray();
	}
}

void CATSDrawXioaIconText::SetStateObj(IATSStateObj * ptr)
{
	if (ATSSTATE_OBJ_STATION  == ptr->GetType())
	{
		auto pStateObj = (IATSStateStation*)ptr;
		if ( !_tcscicmp(GetName(),_T("紧急站控")))
		{
			if ( pStateObj->IsEL())
				SetRoundRed();
			else
				SetRoundGray();

		}else if ( !_tcscicmp(GetName(),_T("站控")))
		{
			if (pStateObj->IsLCQQ())
			{
				SetRoundYellow();
			}else
			{
				if ( pStateObj->IsLC())
					SetRoundYellow();
				else
					SetRoundGray();
			}
			m_pWrap->SetFlick(LAMP_ICON,pStateObj->IsLCQQ(),true);
		}else if ( !_tcscicmp(GetName(),_T("中控")))
		{
			if (pStateObj->IsCCQQ())
			{
				SetRoundGreen();
			}else
			{
				if ( pStateObj->IsCC())
					SetRoundGreen();
				else
					SetRoundGray();
			}
			m_pWrap->SetFlick(LAMP_ICON,pStateObj->IsCCQQ(),true);
		}else if ( !_tcscicmp(GetName(),_T("全站点灯")))
		{
			if ( pStateObj->IsForceLight())
				SetSquareRed();
			else
				SetSquareGray();
		}else if ( !_tcscicmp(GetName(),_T("ZC")))
		{
			auto pZC = pStateObj->GetZC();
			if (pZC)
			{
				if (pZC->IsOK())
				{
					SetRoundGreen();
				}else
				{
					SetRoundGray();
				}
			}
		}else if ( !_tcscicmp(GetName(),_T("联锁A机")) )
		{
			if (pStateObj->IsCIA())
			{
				SetRoundGreen();
			}else
			{
				SetRoundRed();
			}
		}else if ( !_tcscicmp(GetName(),_T("联锁B机")) )
		{
			if (pStateObj->IsCIB())
			{
				SetRoundGreen();
			}else
			{
				SetRoundRed();
			}
		}else if ( !_tcscicmp(GetProp(),_T("车站通信"))) )
		{
			if (!_tcscicmp(GetName(),_T("朝阳路车辆段")))
			{
				SetRoundRed();
			}else
			{
				SetRoundGreen();
			}
		}else if ( !_tcscicmp(GetName(),_T("全站限速")) )
		{
			SetVisible(pStateObj->IsTSR());
			if (pStateObj->IsTSR())
			{
				SetSquareRed();
			}else
			{
				int a=0;
			}
		}
	}else if (ATSSTATE_OBJ_ZC  == ptr->GetType())
	{
		auto pStateObj = (IATSStateZC*)ptr;
		if ( _tcsstr(GetName(),_T("ZC")))
		{
			if (_tcsstr(GetName(),_T("全局GAMA")))
			{
				if ( _tcsstr(GetName(),pStateObj->GetName()))
				{
					if (pStateObj->IsOK())
					{
						if (pStateObj->IsActiveGAMA())
							SetSquareGreen();
						else
							SetSquareRed();
					}else
					{
						SetSquareGray();
					}
				}
			}
		}else if ( _tcsstr(GetName(),_T("疏散")))
		{
//		if ( _tcsstr(GetName(),pStateObj->GetName()))
//		{
//			if (pStateObj->IsActiveEva())
//				SetSquareGreen();
			else
				SetSquareGray();
		}
	}else
	{
		WStr name = GetName();
		WSpan(name,_T("_"));
		if ( name == pStateObj->GetName())
		{
			if (pStateObj->IsOK())
				SetRoundGreen();
			else
				SetRoundRed();
		}
	}
	}else if (ATSSTATE_OBJ_ZCEVA  == ptr->GetType())
	{
		auto pStateObj = (IATSStateZCEVA*)ptr;
		if (pStateObj->IsBypass())
		{
			SetSquareRed();
		}else if (pStateObj->IsActive())
		{
			SetSquareGray();
		}else
		{
			SetSquareGreen();
		}

	}else if (ATSSTATE_OBJ_SWITCH  == ptr->GetType())
	{
		auto pStateObj = (IATSStateSwitch*)ptr;
		if ( _tcsstr(GetName(),_T("挤岔")))
		{
			if (GetStationId() == pStateObj->GetInterlockId())
			{
				SetVisible(pStateObj->IsJC());
			}
		}
	}else if (ATSSTATE_OBJ_SPK  == ptr->GetType())
	{
		auto pStateObj = (IATSStateSPK*)ptr;
		if ( _tcsstr(GetName(),_T("旁路")))
		{
			SetVisible(pStateObj->IsBypass());
			SetRoundRed();
		}
	}else if (ATSSTATE_OBJ_REQ  == ptr->GetType())
	{
		auto pStateObj = (IATSStateReq*)ptr;
		if (pStateObj->IsBypass())
		{
			SetSquareRed();
		}else
		{
			if (pStateObj->IsActive())
			{
				SetSquareGray();
			}else
			{
				SetSquareGreen();
			}
		}
	}else if (ATSSTATE_OBJ_ISCS  == ptr->GetType())
	{
		auto pStateObj = (ISCSStateObj*)ptr;
		if (ISCSStateObj::风机 == pStateObj->GetIconType() )
		{
			auto bVis = !_tcsstr(pStateObj->GetValue(),_T("正常")) && 0 != _tcscicmp(pStateObj->GetValue(),_T(""));
			SetVisible(bVis);
			if (bVis)
			{
				m_pIcon->SetPicName(pStateObj->GetValue());
			}
		}else if (ISCSStateObj::火灾 == pStateObj->GetIconType())
		{
			auto bVis = !_tcsstr(pStateObj->GetValue(),_T("正常")) && 0 != _tcscicmp(pStateObj->GetValue(),_T(""));
			SetVisible(bVis);
			if (bVis)
			{
				m_pIcon->SetPicName(pStateObj->GetValue());
			}
		}
	}else if (ATSSTATE_OBJ_TURNBACK  == ptr->GetType())
	{
		auto pStateObj = (IATSStateTurnback*)ptr;
		if (!pStateObj->IsOpen())
		{
			m_pName->SetName(_T("变通关闭(默认)"));
			m_pIcon->SetPicName(_T("变通"));
		}else
		{
			if (0 == _tcscicmp(pStateObj->GetTurnbackTrack2(),_T("")))
			{
				m_pName->SetName(WFmt(_T("仅%"),pStateObj->GetTurnbackTrack1()).c_str());
			}else
			{
				m_pName->SetName(WFmt(_T("%s优先,%s次之"),pStateObj->GetTurnbackTrack1(),pStateObj->GetTurnbackTrack2()).c_str());
			}
			m_pIcon->SetPicName(_T("变通1"));
		}else if (ATSSTATE_OBJ_DOCK  == ptr->GetType())
		{
			auto pStateObj = (IATSStateDock*)ptr;
			if (pStateObj->IsQkqrClick() != IsVisible())
			{
				SetRoundRed();
				SetVisible(pStateObj->IsQkqrClick());
			}
		}else if (ATSSTATE_OBJ_LC  == ptr->GetType())
		{
			auto pStateObj = (IATSStateLC*)ptr;

			if ( !_tcscicmp(GetName(),_T("LC")))
			{
				if ( pStateObj->IsOK())
					SetRoundGreen();
				else
					SetRoundRed();
			}else if(!_tcscicmp(GetName(),_T("全线临时限速")))
			{
				if (pStateObj->IsOK() && pStateObj->GetLimit()>0)
					SetSquareRed();
				else
					SetSquareGray();
			}
		}
}
/*
class CID映射
{
public:
	struct ks
	{
		ks(int a,int b,int c): sid(a),......
		{
		}
		int sid;//车站 12
		int lid;//联锁 14
		int cid;//控区 3
	};
	std::vector<ks> m_ks;
	void init()
	{
		//读取配置
		m_ks.push_back(ks(12,14,3));
		......
	}
	int cid2sid(int cid );
	int sid2cid(int sid );
};*/
