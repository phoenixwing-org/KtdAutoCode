@ echo off
setlocal enabledelayedexpansion
echo == Begin ==
set prifix=   
@rem ================================================
echo !prifix!...................................................
echo !prifix!@ Kt C++ Export Headers
echo !prifix!@ Kevin, 2024, License: MIT
echo !prifix!...................................................
echo !prifix!--Target Folder is base on environment:
echo !prifix!KT_ROOT     = %KT_ROOT%
echo !prifix!................................................... 
@rem ================================================

rem set target folder
set rootDir=%KT_ROOT%/kt/viewer
set includeDir=!rootDir!/include
:: ================================================
rem check whether is folder exist
if not exist "!includeDir!" (
	md !includeDir!
	echo !prifix!Auto create folder, then
)
echo ====Export headers to [!includeDir!]====

:: copy files
echo ====export KtdAutoCodeItf\public\*.h
copy "KtdAutoCodeItf\public\*.h" "!includeDir!" /y

echo ====export config\*.json to [!rootDir!/config]====
copy "config\*.json" "!rootDir!/config" /y

echo ====export image\*.svg to [!rootDir!/image]====
copy "image\*.*" "!rootDir!/image" /y 

echo ==== Done ====
echo.