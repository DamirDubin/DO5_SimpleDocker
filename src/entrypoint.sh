#!/bin/bash

# Запускаем мини-сервер через spawn-fcgi на порту 8080
spawn-fcgi -p 8080 /app/server

# Запускаем nginx в foreground
nginx -g "daemon off;"