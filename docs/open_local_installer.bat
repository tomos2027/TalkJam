@echo off
setlocal
cd /d "%~dp0"
set PORT=8765

echo Starting IJM5Stack Web Installer on http://localhost:%PORT%/ ...

where python >nul 2>&1
if %errorlevel%==0 (
  start "IJ_WebServer" /MIN cmd /c "python -m http.server %PORT%"
) else (
  where py >nul 2>&1
  if %errorlevel%==0 (
    start "IJ_WebServer" /MIN cmd /c "py -3 -m http.server %PORT%"
  ) else (
    start "IJ_WebServer" /MIN powershell -NoProfile -ExecutionPolicy Bypass -Command "$listener = New-Object System.Net.HttpListener; $listener.Prefixes.Add(\"http://localhost:%PORT%/\"); $listener.Start(); $root = (Get-Location).Path; while ($listener.IsListening) { $ctx = $listener.GetContext(); $rel = $ctx.Request.Url.AbsolutePath.TrimStart(\"/\"); if ([string]::IsNullOrEmpty($rel)) { $rel = \"index.html\" }; $file = Join-Path $root ($rel -replace \"/\",\"\\\"); if (Test-Path $file -PathType Leaf) { $bytes = [System.IO.File]::ReadAllBytes($file); $ext = [System.IO.Path]::GetExtension($file).ToLower(); $ct = switch ($ext) { \".html\" {\"text/html; charset=utf-8\"} \".json\" {\"application/json; charset=utf-8\"} \".bin\" {\"application/octet-stream\"} \".js\" {\"application/javascript\"} \".css\" {\"text/css\"} default {\"application/octet-stream\"} }; $ctx.Response.ContentType = $ct; $ctx.Response.ContentLength64 = $bytes.Length; $ctx.Response.OutputStream.Write($bytes, 0, $bytes.Length); } else { $ctx.Response.StatusCode = 404; }; $ctx.Response.Close(); }"
  )
)

rem Poll until port %PORT% is listening, then wait 1s safety margin
powershell -NoProfile -Command "for($i=0; $i -lt 50; $i++){ try { $c = New-Object Net.Sockets.TcpClient(\"127.0.0.1\", %PORT%); $c.Close(); exit 0 } catch { Start-Sleep -Milliseconds 200 } } exit 1"
timeout /t 1 /nobreak >nul

rem Open Chrome if installed, otherwise Edge, otherwise default browser
if exist "%ProgramFiles%\Google\Chrome\Application\chrome.exe" (
  start "" chrome "http://localhost:%PORT%/"
) else if exist "%ProgramFiles(x86)%\Google\Chrome\Application\chrome.exe" (
  start "" chrome "http://localhost:%PORT%/"
) else if exist "%LocalAppData%\Google\Chrome\Application\chrome.exe" (
  start "" "%LocalAppData%\Google\Chrome\Application\chrome.exe" "http://localhost:%PORT%/"
) else (
  start "" msedge "http://localhost:%PORT%/"
)

echo.
echo Web Installer opened in browser: http://localhost:%PORT%/
echo Close the minimized IJ_WebServer window when you finish.
pause
