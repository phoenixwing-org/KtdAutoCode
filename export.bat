@ echo off
setlocal enabledelayedexpansion
echo == Begin ==

rem set target folder
set rootDir=%ROOT_DIR%/kt/viewer
set includeDir=!rootDir!/include
:: ================================================
rem check whether is folder exist
if not exist "!includeDir!" (
	md !includeDir!
	echo Auto create folder, then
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