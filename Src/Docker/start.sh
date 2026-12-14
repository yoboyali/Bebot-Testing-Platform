#!/bin/sh

ollama serve &

for i in $(seq 1 30); do
    if ollama list >/dev/null 2>&1; then
        exec ./build/Bebot_Companion_robot
    fi
    sleep 1
done

echo "Ollama did not start within 30 seconds" >&2
exit 1
