#pragma once
#include <vector>
#include <GdiPlus.h>
#pragma comment(lib,"GdiPlus.lib")
using namespace Gdiplus;


typedef std::vector<PointF> VecPointF;

static Point P2P(const CPoint &pt)
{
    return Point(pt.x,pt.y);
}

static PointF P2PF(const CPoint &pt)
{
    return PointF(pt.x,pt.y);
}

static CPoint P2P(const PointF &pt)
{
    return CPoint(pt.X,pt.Y);
}

static CPoint P2P(const Point &pt)
{
    return CPoint(pt.X,pt.Y);
}

static Rect R2R(const RECT &rc)
{
    return Rect(rc.left,rc.top,rc.right-rc.left,rc.bottom-rc.top);
}

static CRect R2R(const Rect &rc)
{
    return CRect(rc.X,rc.Y,rc.Width+rc.X,rc.Height+rc.Y);
};

static CRect R2R(const RectF &rc)
{
    return CRect(rc.X,rc.Y,rc.Width+rc.X,rc.Height+rc.Y);
}

static RectF R2RF(const RECT &rc)
{
    return RectF(rc.left,rc.top,rc.right-rc.left,rc.bottom-rc.top);
}

static RectF P2RF(const PointF &pt1,const PointF &pt2)
{
    return RectF(min(pt1.X,pt2.X),min(pt1.Y,pt2.Y),fabs(pt1.X-pt2.X),fabs(pt1.Y-pt2.Y));
}

static RectF P2RF(PointF *pts,int count)
{
    float left(pts[0].X),top(pts[0].Y),right(pts[0].X),bottom(pts[0].Y);
    for (auto i = 1 ; i < count;i++)
    {
        left = min(pts[i].X,left);
        right = max(pts[i].X,right);
        top = min(pts[i].Y,top);
        bottom = max(pts[i].Y,bottom);
    }
    return RectF(left,top,right-left,bottom-top);
}


static COLORREF C2C(const Color &color,BYTE alpha=255)
{
    return color.ToCOLORREF();
}

static Color C2C(COLORREF rgb,BYTE alpha=255)
{
    return (Color::MakeARGB(alpha, GetRValue(rgb), GetGValue(rgb), GetBValue(rgb)));
}

static DWORD R2W(COLORREF rgb,BYTE alpha=255)
{
    return C2C(rgb,alpha).GetValue();
}

static DWORD RGB_TO_ARGB(DWORD rgb,BYTE alpha=255)
{
    return Color::MakeARGB(alpha,rgb&0xff,(rgb>>8)&0xff,(rgb>>16)&0xff);
}


static DWORD ARGB_TO_RGB(DWORD argb)
{
    return Color(argb).ToCOLORREF();
}

#define RGB2ARGB RGB_TO_ARGB
#define ARGB2RGB ARGB_TO_RGB
#define RGB_A(rgb,a)  RGB2ARGB(rgb,a)
#define RGB_255(rgb)  RGB2ARGB(rgb,255)
#define R_G_B_A(r,g,b,a)  RGB2ARGB(RGB(r,g,b),a)
#define R_G_B_255(r,g,b)  R_G_B_A(r,g,b,255)


//基本颜色定义
#define     clr_red         RGB(255,0,0)
#define     clr_red_200     RGB(200,0,0)
#define     clr_red_150     RGB(150,0,0)
#define     clr_yellow      RGB(255,255,0)
#define     clr_yellow_150  RGB(150,150,0)
#define     clr_blue        RGB(0,0,255)
#define     clr_select      RGB(0,255,255)
#define     clr_green       RGB(0,255,0)
#define     clr_green_155   RGB(0,155,0)
#define     clr_black       RGB(0,0,0)
#define     clr_white       RGB(255,255,255)
#define     clr_white_240   RGB(240,240,240)
#define     clr_default     RGB(191,191,191)   //默认色
#define     clr_gray        RGB(190,190,190)   //灰色
#define     clr_face        RGB(236,233,216)
#define     clr_purple      RGB(255,0,255)     //紫色
#define     clr_pink        RGB(255,204,204)   //粉色
#define     clr_blue_150    RGB(0,150,255)     //天蓝
#define     clr_blue_200    RGB(200,200,255)   //天蓝
#define     clr_gray_128    RGB(128,128,128)
#define     clr_gray_155    RGB(155,155,155)   //天蓝
#define     clr_gray_200    RGB(200,200,200)   //天蓝
#define     clr_gray_95     RGB(95,95,95)      //天蓝
#define     clr_nodefine    RGB(173,104,0)     //未定义
#define     clr_btn_safe    RGB(125,229,237)   //按钮颜色
#define     clr_soil_151    RGB(151,71,6)      //未定义
#define     clr_gray_226    RGB(226,226,226)
#define     FACE_COLOR      RGB(95,158,160)

#define     clr_orange      RGB(255,192,0)     // 橙色lyc
#define     clr_brown       RGB(116,30,21)     // 棕色lyc
#define     clr_purple      RGB(94,40,134)     // 紫色lyc

#define     PI        3.1415926535

static PointF Center(const  RectF &rc)
{
    return PointF(rc.X+rc.Width/2,rc.Y+rc.Height/2);
}
static float CenterX(const RectF &rc)
{
    return (rc.GetLeft()+rc.GetRight())/2;
}

static float CenterY(const RectF &rc)
{
    return (rc.GetTop()+rc.GetBottom())/2;
}

static float RectLeft(const RectF &rc)
{
    return rc.GetLeft();
}

static float RectTop(const RectF &rc)
{
    return rc.GetTop();
}

static float RectRight(const RectF &rc)
{
    return rc.GetRight();
}

static float RectBottom(const RectF &rc)
{
    return rc.GetBottom();
}

static float RectWidth(const RectF &rc)
{
    return rc.Width;
}

static float RectHeight(const RectF &rc)
{
    return rc.Height;
}

static PointF Center(const CRect &rc)
{
    return PointF(float(rc.left+rc.right)/2,float(rc.top+rc.bottom)/2);
}

static float CenterX(const CRect &rc)
{
    return (rc.left+rc.right)/2;
}

static float CenterY(const CRect &rc)
{
    return (rc.top+rc.bottom)/2;
}

static float RectLeft(const CRect &rc)
{
    return rc.left;
}

static float RectTop(const CRect &rc)
{
    return rc.top;
}

static float RectRight(const CRect &rc)
{
    return rc.right;
}

static float RectBottom(const CRect &rc)
{
    return rc.bottom;
}

static float RectWidth(const CRect &rc)
{
    return rc.Width();
}

static float RectHeight(const CRect &rc)
{
    return rc.Height();
}


static PointF TopLeft(const RectF &rc)
{
    return PointF(rc.GetLeft(),rc.GetTop());
}

static PointF BottomLeft(const RectF &rc)
{
    return PointF(rc.GetLeft(),rc.GetBottom());
}

static PointF BottomRight(const RectF &rc)
{
    return PointF(rc.GetRight(),rc.GetBottom());
}

static PointF TopRight(const RectF &rc)
{
    return PointF(rc.GetRight(),rc.GetTop());
}

static RectF Re2Re(const CRect &rc)
{
    return RectF(rc.left,rc.top,rc.right-rc.left,rc.bottom-rc.top);
}

static PointF Pt2Pt(const CPoint &pt)
{
    return PointF(pt.x,pt.y);
}

#define POS8(t,x,y) t,x,y

static void RectOffset(RectF &rect,int type,float x,float y,const PointF &dst )
{
    PointF src;
    switch(type)
    {
    case 0:
    {
        src.X = (rect.GetLeft()+rect.GetRight())/2+x;
        src.Y = (rect.GetTop()+rect.GetBottom())/2+y;
    }break;

    case 1:
    {
        src.X = rect.GetLeft()+x;
        src.Y = (rect.GetTop()+rect.GetBottom())/2+y;
    }break;

    case 2:
    {
        src.X = rect.GetLeft()+x;
        src.Y = rect.GetTop()+y;
    }break;
    case 3:
    {
        src.X = (rect.GetLeft()+rect.GetRight())/2+x;
        src.Y = rect.GetTop()-y;
    }break;
    case 4:
    {
        src.X = rect.GetRight()+x;
        src.Y = rect.GetTop()+y;
    }break;
case 5:
    {
        src.X = rect.GetRight()+x;
        src.Y = (rect.GetTop()+rect.GetBottom())/2+y;
    }break;
case 6:
    {
        src.X = rect.GetRight()+x;
        src.Y = rect.GetBottom()+y;
    }break;
case 7:
    {
        src.X = (rect.GetLeft()+rect.GetRight())/2+x;
        src.Y = rect.GetBottom()+y;
    }break;
case 8:
    {
        src.X = rect.GetLeft()+x;
        src.Y = rect.GetBottom()+y;
    }break;
}

rect.Offset(dst.X-src.X,dst.Y-src.Y);
}

static void RectInflate(RectF &rect,float left,float top,float right,float bottom )
{
    rect.X -= left;
    rect.Width += (left+right);
    rect.Y -= top;
    rect.Height += (top+bottom);
}

static VecPointF RectVertex(const RectF &rc,int pos8=0,bool clockwise=true)
{
    VecPointF vct;
    VecPointF v;
    v.resize(4);
    v[0] = PointF(rc.GetLeft(),rc.GetTop());
    v[1] = PointF(rc.GetRight(),rc.GetTop());
    v[2] = PointF(rc.GetRight(),rc.GetBottom());
    v[3] = PointF(rc.GetLeft(),rc.GetBottom());
    int val = abs(pos8)%4;
    vct.push_back(v[val%4]);
    for ( int i = 1 ; i < 4 ;i++)
    {
        if ( clockwise)
            vct.push_back(v[(i+val)%4]);
        else
            vct.push_back(v[(val-i+4)%4]);
    }
    return vct;
}
