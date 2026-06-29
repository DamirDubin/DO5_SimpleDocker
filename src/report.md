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

## Part 2. (название второй части)

- (описание выполненного шага)
- ...

**Скриншоты:**
- (скриншот 3) ...

---

## Part 3. Собственный веб-сервер

- (описание шагов по созданию веб-сервера)
- Исходные файлы размещены в `src/server`

**Скриншоты:**
- (скриншот 4) ...

---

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