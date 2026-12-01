#ifndef UIDxAnimation_h_
#define UIDxAnimation_h_

#pragma once

namespace UiLib
{
	typedef enum
	{
		UIANITYPE_FLAT,
		UIANITYPE_SWIPE,
	} UIYTYPE_ANIM;

	class UILIB_API CDxAnimationUI
	{
	public:
		CDxAnimationUI(const CDxAnimationUI& src);
		CDxAnimationUI(UIYTYPE_ANIM Animtype, DWORD dwStartTick, DWORD dwDuration, COLORREF clrBack, COLORREF clrKey, RECT rcFrom, int xtrans, int ytrans, int ztrans, int alpha, float zrot);
		~CDxAnimationUI(void);

		typedef enum
		{
			INTERPOLATE_LINEAR,
			INTERPOLATE_COS,
		} INTERPOLATETYPE;

		typedef struct PLOTMATRIX
		{
			int xtrans;
			int ytrans;
			int ztrans;
			int alpha;
			float zrot;
		} PLOTMATRIX;

		UIYTYPE_ANIM AnimType;
		DWORD dwStartTick;
		DWORD dwDuration;
		int iBufferStart;
		int iBufferEnd;
		union
		{
			struct
			{
				COLORREF clrBack;
				COLORREF clrKey;
				RECT rcFrom;
				PLOTMATRIX mFrom;
				INTERPOLATETYPE iInterpolate;
			} plot;
		} data;
	};

}

#endif // UIDxAnimation_h_
