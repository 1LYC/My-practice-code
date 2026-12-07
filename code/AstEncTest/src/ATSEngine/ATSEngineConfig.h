#pragma once


class IATSEngineConfig
{
public:
	virtual void	SetDrawFile(LPCTSTR file) = 0;
	virtual void	SetDrawBuffer(void*,int) = 0;
	virtual void	SetStateFile(LPCTSTR file) = 0;
	virtual void	SetStateBuffer(void*,int) = 0;
protected:
	virtual ~IATSEngineConfig(){}
};
