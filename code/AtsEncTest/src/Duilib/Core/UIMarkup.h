#ifndef __UIMARKUP_H__
#define __UIMARKUP_H__

#pragma once

namespace UiLib {

enum
{
	XMLFILE_ENCODING_UTF8 = 0,
	XMLFILE_ENCODING_UNICODE = 1,
	XMLFILE_ENCODING_ASNI = 2,
};

class CMarkup;
class CMarkupNode;


class UILIB_API CMarkup
{
	friend class CMarkupNode;
public:
	CMarkup(LPCTSTR pstrXML = NULL);
	~CMarkup();

	bool Load(LPCTSTR pstrXML);
	bool LoadFromMem(BYTE* pByte, DWORD dwSize, int encoding = XMLFILE_ENCODING_UTF8);
	bool LoadFromFile(LPCTSTR pstrFilename, int encoding = XMLFILE_ENCODING_UTF8);
	void Release();
	bool IsValid() const;
	void SetPreserveWhitespace(bool bPreserve = true);
	void GetLastErrorMessage(LPCTSTR pstrMessage, SIZE_T cchMax) const;
	void GetLastErrorLocation(LPCTSTR pstrSource, SIZE_T cchMax) const;

	CMarkupNode GetRoot();
	void Trace();

private:
	typedef struct tagXMLELEMENT
	{
		ULONG iStart;
		ULONG iChild;
		ULONG iNext;
		ULONG iParent;
		ULONG iData;
	} XMLELEMENT;

	LPCTSTR m_pstrXML;
	XMLELEMENT* m_pElements;
	ULONG m_nElements;
	ULONG m_nReservedElements;
	TCHAR m_szErrorMsg[100];
	TCHAR m_szErrorXML[50];
	bool m_bPreserveWhitespace;

private:
	bool _Parse();
	bool _Parse(LPCTSTR& pstrText, ULONG iParent);
	XMLELEMENT* _ReserveElement();
	inline void _SkipWhitespace(LPCTSTR& pstr) const;
	inline void _SkipWhitespace(LPCTSTR*& pstr) const;
	inline void _SkipIdentifier(LPCTSTR& pstr) const;
	inline void _SkipIdentifier(LPCTSTR*& pstr) const;
	bool _ParseData(LPCTSTR& pstrText, LPCTSTR& pstrData, char cEnd);
	void _ParseMetaChar(LPCTSTR& pstrText, LPCTSTR& pstrDest);
	bool _ParseAttributes(LPCTSTR& pstrText);
	bool _Failed(LPCTSTR pstrError, LPCTSTR pstrLocation = NULL);
};

inline void gSkiptable(LPTSTR& pstr)
{
	LPTSTR pt = pstr;
	while ( *pt != _T('\0'))
	{
		if ( *pt == _T('\t'))
		{
			*pt = _T(' ');
		}
		pt++;
		pstr = ::CharNext(pstr);

	}
}

inline void gSkiptable(LPCTSTR*& pstr)
{
	LPTSTR pt = (LPTSTR)pstr;
	while (*pt != _T('\0'))
	{
		if (*pt == _T('\t'))
		{
			*pt = _T(' ');
		}
		pt++;
	}
}

class UILIB_API CMarkupNode
{
	friend class CMarkup;
private:
	CMarkupNode();
	CMarkupNode(CMarkup* pOwner, int iPos);

public:
	bool IsValid() const;

	CMarkupNode GetParent();
	CMarkupNode GetSibling();
	CMarkupNode GetChild();
	CMarkupNode GetChild(LPCTSTR pstrName);

	bool HasSiblings() const;
	bool HasChildren() const;
	LPCTSTR GetName() const;
	LPCTSTR GetValue() const;

	bool HasAttributes();
	bool HasAttribute(LPCTSTR pstrName);
	int GetAttributeCount();
	LPCTSTR GetAttributeName(int iIndex);
	LPCTSTR GetAttributeValue(int iIndex);
	LPCTSTR GetAttributeValue(LPCTSTR pstrName);
	bool GetAttributeValue(int iIndex, LPCTSTR pstrValue, SIZE_T cchMax);
	bool GetAttributeValue(LPCTSTR pstrName, LPCTSTR pstrValue, SIZE_T cchMax);

private:
	void _MapAttributes();

	enum { MAX_XML_ATTRIBUTES = 64 };

	typedef struct
	{
		ULONG iName;
		ULONG iValue;
	} XMLATTRIBUTE;

	int m_iPos;
	int m_nAttributes;
	XMLATTRIBUTE m_aAttributes[MAX_XML_ATTRIBUTES];
	CMarkup* m_pOwner;
};

} // namespace Uilib

#endif // __UIMARKUP_H__
