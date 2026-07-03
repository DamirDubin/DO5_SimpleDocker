FROM nginx:1.27

# Установка необходимых пакетов и сборка мини-сервера за один RUN
RUN apt-get update && \
    apt-get install -y --no-install-recommends \
        gcc \
        libc6-dev \
        spawn-fcgi \
        libfcgi-dev \
        curl && \
    rm -rf /var/lib/apt/lists/* && \
    mkdir -p /app && \
    useradd -m -s /bin/bash nginx-user && \
    find / -perm /6000 -type f -exec chmod a-s {} \; 2>/dev/null || true

# Копируем исходник сервера и собираем его
COPY server/server.c /app/
RUN gcc -o /app/server /app/server.c -lfcgi && \
    rm /app/server.c && \
    chown -R nginx-user:nginx-user /app

    
# Даём права на служебные папки nginx
RUN chown -R nginx-user:nginx-user /var/cache/nginx /var/log/nginx /run

# Копируем конфиг nginx
COPY server/nginx/nginx.conf /etc/nginx/nginx.conf
COPY server/nginx/fastcgi_params /etc/nginx/fastcgi_params

# Запускаем spawn-fcgi и nginx
COPY entrypoint.sh /entrypoint.sh
RUN chmod +x /entrypoint.sh

USER nginx-user

HEALTHCHECK --interval=30s --timeout=3s --start-period=5s --retries=3 \
    CMD curl -f http://127.0.0.1:80/ || exit 1

ENTRYPOINT ["/entrypoint.sh"]