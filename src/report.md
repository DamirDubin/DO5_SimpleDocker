# Отчёт по Simple Docker

## Part 1. Готовый докер

- Выполнен `docker pull nginx`. Образ скачан (latest, ID ec4ed8b5299e).
- Проверка образов: `docker images` – присутствует `nginx:latest`.
- Создан и запущен контейнер: `docker run -d nginx`, ID контейнера: `4ca55600a88c`.
- Проверка `docker ps` – контейнер работает, имя `laughing_galois`.
- Выполнен `docker inspect 4ca55600a88c` (и `docker inspect -s 4ca55600a88c` для размера).
  - **Размер контейнера**: виртуальный размер 175 МБ (из `docker ps -s`, `SizeRootFs` = 174682112 байт).
  - **Список замапленных портов**: порты не опубликованы (`80/tcp: null`).
  - **IP контейнера**: `172.17.0.2`.
- Остановлен контейнер: `docker stop 4ca55600a88c`.
- Проверка остановки: `docker ps` – контейнер отсутствует.
- Запущен новый контейнер с пробросом портов: `docker run -d -p 80:80 -p 443:443 nginx`.
- Стартовая страница nginx доступна по адресу `http://localhost:80`.
- Перезапущен контейнер: `docker restart 1c27ac410cf5`.
- Проверка, что контейнер запущен: `docker ps`.

**Скриншоты:**
- ![Выполнение docker pull, images, ps](images/part1_docker_pull_images_ps.png)
- ![Выполнение docker run, ps, inspect](images/part1_docker_run_ps_inspect.png)
- ![Выполнение docker ps -s](images/part1_docker_ps_s.png)
- ![Выполнение docker stop, повторный run с портами, restart](images/part1_stop_run_restart.png)
- ![Стартовая страница nginx в браузере, адрес localhost:80](images/part1_nginx_browser.png)
---

## Part 2. Операции с контейнером

- Выполнена команда `docker exec 1c27ac410cf5 cat /etc/nginx/nginx.conf` для чтения конфигурации nginx внутри контейнера.
- Создан локальный файл `nginx.conf`, в котором добавлен блок `location /status { stub_status; }`.
- С помощью `docker cp nginx.conf 1c27ac410cf5:/etc/nginx/nginx.conf` файл скопирован в контейнер.
- Перезапущен nginx внутри контейнера: `docker exec 1c27ac410cf5 nginx -s reload`.
- Страница статуса доступна по адресу `http://localhost:80/status`.
- Контейнер экспортирован в файл `container.tar` командой `docker export 1c27ac410cf5 -o container.tar`.
- Контейнер остановлен: `docker stop 1c27ac410cf5`.
- Попытка удалить образ nginx без удаления контейнера: `docker rmi nginx` – ошибка (образ используется контейнером).
- Остановленный контейнер удалён: `docker rm 1c27ac410cf5`.
- Из файла `container.tar` создан образ `my-nginx` через `docker import container.tar my-nginx`.
- На основе образа `my-nginx` запущен контейнер с пробросом портов: `docker run -d -p 80:80 -p 443:443 my-nginx nginx -g "daemon off;"`.
- Проверена доступность страницы статуса по адресу `http://localhost:80/status` – работает.

**Скриншоты:**
- ![Чтение оригинального nginx.conf и создание локального файла с location /status](images/part2_cat_and_create_conf.png)
- ![Копирование файла в контейнер и перезапуск nginx](images/part2_cp_and_reload.png)
- ![Экспорт контейнера, остановка, неудачная попытка rmi, удаление контейнера](images/part2_export_stop_rmi.png)
- ![Импорт образа и запуск нового контейнера](images/part2_import_run.png)
- ![Содержимое созданного файла nginx.conf](images/part2_nginx_conf_content.png)
- ![Страница статуса nginx по адресу localhost:80/status](images/part2_status_page.png)

## Part 3. Мини веб-сервер

- Написан мини-сервер на C с использованием библиотеки FastCGI (`server.c`), возвращающий страницу с текстом "Hello, World!".
- Скомпилирован исполняемый файл `server`: `gcc -o server server.c -lfcgi`.
- Мини-сервер запущен через `spawn-fcgi` на порту 8080: `spawn-fcgi -p 8080 -n ./server`.
- Написан конфигурационный файл `nginx.conf` (расположен в `./nginx/nginx.conf`) с проксированием запросов с порта 81 на `127.0.0.1:8080`.
- Nginx запущен локально с этим конфигурационным файлом: `sudo nginx -c $(pwd)/nginx.conf`.
- Проверено: в браузере по адресу `http://localhost:81` отображается страница с надписью "Hello, World!".

**Скриншоты:**
- ![Исходный код server.c](images/part3_server_c.png)
- ![Компиляция мини-сервера и его запуск через spawn-fcgi](images/part3_compile_and_spawn.png)
- ![Содержимое файла nginx.conf для проксирования](images/part3_nginx_conf.png)
- ![Страница Hello, World! в браузере по адресу localhost:81](images/part3_hello_world.png)

## Part 4. Свой докер

- Написан Dockerfile на основе `nginx:latest`, который:
  - Устанавливает gcc, spawn-fcgi, libfcgi-dev и собирает мини-сервер из `server.c`.
  - Копирует собранный сервер в `/app/server`.
  - Копирует `nginx.conf` в `/etc/nginx/nginx.conf`. 
  - Запускает spawn-fcgi и nginx через entrypoint.sh.
- Создан `entrypoint.sh` для одновременного запуска spawn-fcgi и nginx.
- Образ собран: `docker build -t my-nginx-server:latest .`
- Проверка `docker images` — образ `my-nginx-server:latest` присутствует.
- Контейнер запущен с маппингом порта 80 и папки `./nginx` в `/etc/nginx`: `docker run -d -p 81:80 -v ${PWD}/server/nginx:/etc/nginx my-nginx-server:latest`
- По адресу `http://localhost:81` отображается "Hello, World!".
- В `nginx.conf` добавлен `location /status { stub_status; }`.
- Образ пересобран, контейнер перезапущен — страница статуса доступна по `http://localhost:81/status`.

**Скриншоты:**
- ![Содержимое Dockerfile](images/part4_dockerfile.png)
- ![Содержимое entrypoint.sh](images/part4_entrypoint.png)
- ![Сборка образа docker build](images/part4_build.png)
- ![Запуск контейнера с маппингом портов и тома](images/part4_run.png)
- ![Страница Hello, World! на localhost:81](images/part4_hello_world.png)
- ![Страница статуса nginx на localhost:81/status](images/part4_status.png)

## Part 5. Dockle

- Установлен Dockle.
- Проведено сканирование исходного образа `my-nginx-server:latest`:
  - FATAL: CIS-DI-0010 (хранение ключей в ENV — особенность базового образа nginx).
  - WARN: CIS-DI-0001 (пользователь root).
  - WARN: DKL-DI-0006 (использован тег latest).
  - INFO: CIS-DI-0006 (отсутствует HEALTHCHECK).
  - INFO: CIS-DI-0008 (наличие setuid/setgid файлов).
- Исправлен Dockerfile:
  - Базовый образ: `nginx:1.27` вместо `latest`.
  - Создан непривилегированный пользователь `nginx-user`, добавлен `USER nginx-user`.
  - Добавлен `HEALTHCHECK` с проверкой через `curl`.
  - Удалены setuid/setgid биты: `find / -perm /6000 -type f -exec chmod a-s {} \;`.
  - Добавлен пакет `libc6-dev` для корректной компиляции.
- Образ пересобран с тегом `v1.0` (вместо `latest`): `docker build --no-cache -t my-nginx-server:v1.0 .`
- Проведено повторное сканирование с флагами `--accept-key NGINX_GPGKEYS --accept-key NGINX_GPGKEY_PATH`:
  - FATAL, WARN отсутствуют.
  - Осталось только INFO CIS-DI-0005 (Content trust) — настройка клиента Docker, не относится к образу.
- Контейнер запущен, страницы `http://localhost:81` и `http://localhost:81/status` работают.

**Скриншоты:**
- ![Результаты dockle до исправлений](images/part5_dockle_before.png)
- ![Исправленный Dockerfile](images/part5_dockerfile_fixed.png)
- ![Результаты dockle после исправлений](images/part5_dockle_after.png)

## Part 6. Базовый Docker Compose

- Написан файл `docker-compose.yml` с двумя сервисами:
  - `server` – образ `my-nginx-server:v1.0`, порты не публикуются, работает в сети compose, прослушивает порт 81 (изменён `nginx.conf`).
  - `proxy` – собирается из `./proxy`, на основе `nginx:latest`, проксирует запросы с порта 8080 на `server:81`.
- Порт 80 локальной машины замаплен на порт 8080 прокси-контейнера: `- "80:8080"`.
- Все предыдущие контейнеры остановлены.
- Проект собран и запущен: `docker compose build`, `docker compose up -d`.
- При первом запуске контейнер `server` падал с ошибкой `Permission denied` на `/var/cache/nginx/client_temp`.
  - Причина: отсутствие прав у пользователя `nginx-user` на служебные директории nginx.
  - Решение: в Dockerfile добавлены инструкции `RUN chown -R nginx-user:nginx-user /var/cache/nginx /var/log/nginx /run`, образ пересобран (тег `v1.0`) и успешно запущен.
- Проверена доступность:
  - `http://localhost:80` – отдаётся страница "Hello, World!".
  - `http://localhost:80/status` – отдаётся статус nginx.

**Скриншоты:**
- ![Содержимое docker-compose.yml](images/part6_compose.png)
- ![Содержимое proxy/Dockerfile и proxy/nginx.conf](images/part6_proxy_files.png)
- ![Сборка и запуск docker compose](images/part6_build_up.png)
- ![Страница Hello, World! на localhost:80](images/part6_hello.png)
- ![Страница статуса на localhost:80/status](images/part6_status.png)