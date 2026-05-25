if exist build rmdir /s /q build

mkdir build

cd build

cmake -DPLATFORM=rtos .. -GNinja

ninja

if %ERRORLEVEL% neq 0 (

echo Build failed with error %ERRORLEVEL%

pause

exit /b %ERRORLEVEL%

)