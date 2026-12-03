@echo off
setlocal
title Servidor Node-RED - Brazo robot
rem ============================================================
rem  Inicia el Node-RED del brazo robot.
rem  Todo es RELATIVO a la carpeta donde esta este .bat:
rem  podes copiar/mover toda la carpeta a otra PC o ruta.
rem ============================================================
set "BASE=%~dp0"
set "DATA=%BASE%nodered_data"
set "PUERTO=1880"
set "PAGINA=http://localhost:%PUERTO%/robot/brazo"
cd /d "%BASE%"

echo.
echo  === Brazo robot - servidor Node-RED ===
echo  Carpeta: %BASE%
echo.

rem --- 1. Node.js instalado? ---
where node >nul 2>nul
if errorlevel 1 (
  echo [ERROR] No se encontro Node.js. Instalalo desde https://nodejs.org y volve a abrir este archivo.
  pause
  exit /b 1
)

rem --- 2. Node-RED instalado? ---
where node-red >nul 2>nul
if errorlevel 1 (
  echo [ERROR] No se encontro Node-RED. Abri una consola como administrador y ejecuta:
  echo         npm install -g --unsafe-perm node-red
  pause
  exit /b 1
)

rem --- 3. Faltan los nodos? Se instalan solos la primera vez (necesita internet) ---
if not exist "%DATA%\node_modules\node-red-contrib-s7comm" (
  echo Primera ejecucion: instalando nodos s7comm, dashboard y serial...
  pushd "%DATA%"
  call npm install --no-audit --no-fund
  if errorlevel 1 (
    popd
    echo [ERROR] Fallo la instalacion de los nodos. Revisa la conexion a internet.
    pause
    exit /b 1
  )
  popd
)

rem --- 4. Ya hay un Node-RED corriendo? (tambien ocuparia el COM9) ---
netstat -ano | findstr /R /C:":%PUERTO% .*LISTENING" >nul
if not errorlevel 1 (
  echo [AVISO] Ya hay algo escuchando en el puerto %PUERTO%.
  echo         Cerra el otro Node-RED antes de iniciar este ^(si no, el COM9 queda ocupado^).
  pause
  exit /b 1
)

rem --- 5. Abrir el dashboard en el navegador a los 10 segundos ---
start "" /min cmd /c "timeout /t 10 /nobreak >nul & start %PAGINA%"

rem --- 6. Iniciar Node-RED con carpeta de datos y settings propios ---
echo Iniciando Node-RED...  ^(para detenerlo: Ctrl+C o cerrar esta ventana^)
echo Dashboard:  %PAGINA%
echo Historicos: http://localhost:%PUERTO%/robot/historicos
echo Editor:     http://localhost:%PUERTO%/
echo.
call node-red --userDir "%DATA%" --settings "%DATA%\settings.js"

echo.
echo El servidor se detuvo.
pause
endlocal
