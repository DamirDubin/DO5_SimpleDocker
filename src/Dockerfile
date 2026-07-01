FROM nginx:latest

# Установка необходимых пакетов и сборка мини-сервера за один RUN
RUN apt-get update && \
    apt-get install -y gcc spawn-fcgi libfcgi-dev && \
    rm -rf /var/lib/apt/lists/* && \
    mkdir -p /app

# Копируем исходник сервера и собираем его
COPY server/server.c /app/
RUN gcc -o /app/server /app/server.c -lfcgi && \
    rm /app/server.c

# Копируем конфиг nginx
COPY server/nginx/nginx.conf /etc/nginx/nginx.conf

# Запускаем spawn-fcgi и nginx
COPY entrypoint.sh /entrypoint.sh
RUN chmod +x /entrypoint.sh

ENTRYPOINT ["/entrypoint.sh"]