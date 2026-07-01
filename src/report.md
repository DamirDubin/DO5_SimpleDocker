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

## Part 4. Докерфайл для образа (назначение)

- (описание создания Dockerfile)
- Итоговый Dockerfile загружен в `src/`

**Скриншоты:**
- (скриншот 5) ...

---

## Part 5. Докерфайл для образа (назначение)

- (описание создания Dockerfile)
- Итоговый Dockerfile загружен в `src/`

**Скриншоты:**
- (скриншот 6) ...

---

## Part 6. Docker Compose

- (описание создания docker-compose.yml)
- Файл `docker-compose.yml` и необходимые Dockerfile загружены в `src/`

**Скриншоты:**
- (скриншот 7) ...