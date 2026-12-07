@echo off
setlocal enabledelayedexpansion
::============================================
::目录


SET EXE=duires
SET DIR=%CD%
SET ZIP_FILE=%CD%\..\duires.zip


SET "pattern=.svn"
for /f "delims=" %%i in ('DIR /b /s /d /ah "%dir%"') do (
	set /a total+=1
  	::echo %%~fi
	set "ar[!total!]=%%~fi"
	set "b=%%~ai"
	echo !b!
	if "!b:~0,1!"=="d"   (
		echo %%~fi | find "%pattern%" >nul 2>&1
		if !errorlevel! equ 0 (   	
			 rd /s /q  %%i
		) 
	) 
)



:: /s 表示子目录
for /f "delims=" %%i in ('DIR /b  /d "%dir%"') do (
::for /f "delims=" %%i in ('DIR /b /s /d /ah "%dir%"') do (	
  	::echo %%~fi	
	set "filename=%%~nxi"
	::echo !filename!	
	set "b=%%~ai"
	::echo !b!	
	if "!b:~0,1!"=="d"   (
		"C:\Program Files\WinRAR\WinRAR.exe" a -afzip "%ZIP_FILE%" "!filename!"	
	) 
)





