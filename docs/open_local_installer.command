#!/bin/bash
cd "$(dirname "$0")"
PORT=8765

# Kill existing server on the same port if any
lsof -ti tcp:$PORT | xargs kill 2>/dev/null || true

python3 -m http.server $PORT &
SERVER_PID=$!

# Poll until port is listening, then wait 1s safety margin before opening browser
for i in $(seq 1 30); do
  if lsof -i tcp:$PORT -sTCP:LISTEN >/dev/null 2>&1; then
    break
  fi
  sleep 0.2
done
sleep 1

if [ -d "/Applications/Google Chrome.app" ]; then
  open -a "Google Chrome" "http://localhost:$PORT/"
elif [ -d "/Applications/Microsoft Edge.app" ]; then
  open -a "Microsoft Edge" "http://localhost:$PORT/"
else
  open "http://localhost:$PORT/"
fi

echo "Web Installer server running at http://localhost:$PORT/ (Ctrl+C to stop)"
wait $SERVER_PID
