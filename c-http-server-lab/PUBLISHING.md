# Publish this project to GitHub / GitHub'ga joylash / Публикация на GitHub

This folder is ready to become a GitHub repository. The remote repository is not created automatically by this ZIP archive; follow the steps below once while signed in to GitHub.

## English

### Recommended repository settings

- **Repository name:** `c-http-server-lab`
- **Description:** `A beginner-friendly Linux/C11 lab that builds a tiny HTTP server with POSIX sockets. Includes English, Uzbek, and Russian guides, tests, and GitHub Pages documentation.`
- **Visibility:** Public (recommended for an educational portfolio; choose Private if you prefer).
- **License:** MIT (already included in this project).
- **Topics:** `c`, `c11`, `http`, `tcp`, `sockets`, `linux`, `networking`, `http-server`, `beginner-friendly`, `education`

When creating the repository on GitHub, do **not** initialize it with an additional README, `.gitignore`, or license. This project already contains those files.

### Push the project

Extract the ZIP, open a terminal in the `c-http-server-lab` folder, then run:

```bash
git init -b main
git add .
git commit -m "Initial release: C HTTP server learning lab"
git remote add origin https://github.com/YOUR-USERNAME/c-http-server-lab.git
git push -u origin main
```

Replace `YOUR-USERNAME` with your GitHub username. The first push starts the build-and-test workflow in **Actions**.

### Publish the documentation site

1. Open the repository's **Settings → Pages**.
2. Set **Source** to **GitHub Actions**.
3. Open **Actions** and run **Deploy documentation site to GitHub Pages**, or push a later change under `site/`.
4. When the workflow succeeds, open the published Pages URL shown in the workflow run or Pages settings.

GitHub Pages hosts the static documentation landing page. It does not run the C server process. The C program is compiled and run separately on Linux/WSL.

## O‘zbekcha

### GitHub repository sozlamalari

- **Repository nomi:** `c-http-server-lab`
- **Tavsif:** `POSIX socketlar yordamida kichik HTTP server yaratishni o‘rgatuvchi Linux/C11 loyihasi. Ingliz, o‘zbek va rus tillaridagi qo‘llanmalar, testlar va GitHub Pages hujjat sahifasi mavjud.`
- **Ko‘rinish:** Public — portfolio va ochiq ta’limiy loyiha uchun tavsiya qilinadi. Xohlasangiz Private tanlashingiz mumkin.
- **Litsenziya:** MIT — loyiha ichida tayyor.
- **Topics:** `c`, `c11`, `http`, `tcp`, `sockets`, `linux`, `networking`, `http-server`, `beginner-friendly`, `education`

GitHub’da yangi repository ochayotganda qo‘shimcha README, `.gitignore` yoki License yaratish belgilarini tanlamang. Ular ZIP ichida allaqachon mavjud.

### Kodni GitHub’ga yuborish

ZIP arxivni oching, `c-http-server-lab` papkasida terminal oching va quyidagi buyruqlarni bajaring:

```bash
git init -b main
git add .
git commit -m "Initial release: C HTTP server learning lab"
git remote add origin https://github.com/GITHUB_USERNAME/c-http-server-lab.git
git push -u origin main
```

`GITHUB_USERNAME` o‘rniga GitHub username’ingizni yozing. Birinchi `push` dan keyin **Actions** bo‘limida kompilyatsiya va test workflow’i ishga tushadi.

### Hujjat saytini deploy qilish

1. Repository ichida **Settings → Pages** bo‘limiga kiring.
2. **Source** sifatida **GitHub Actions** ni tanlang.
3. **Actions** bo‘limida **Deploy documentation site to GitHub Pages** workflow’ini ishga tushiring yoki `site/` ichidagi faylni o‘zgartirib push qiling.
4. Workflow muvaffaqiyatli tugagach, Pages manzili Actions natijasida yoki Pages sozlamalarida ko‘rinadi.

GitHub Pages statik hujjat sahifasini joylashtiradi. U C server dasturini ishga tushirmaydi. C dasturi Linux/WSL muhitida alohida kompilyatsiya qilinadi va ishga tushiriladi.

## Русский

### Рекомендуемые настройки репозитория

- **Имя репозитория:** `c-http-server-lab`
- **Описание:** `Учебный проект на Linux/C11: создание небольшого HTTP-сервера с помощью POSIX-сокетов. Включает руководства на английском, узбекском и русском языках, тесты и документацию для GitHub Pages.`
- **Видимость:** Public — рекомендуется для открытого учебного портфолио; при желании можно выбрать Private.
- **Лицензия:** MIT — файл уже включён.
- **Topics:** `c`, `c11`, `http`, `tcp`, `sockets`, `linux`, `networking`, `http-server`, `beginner-friendly`, `education`

При создании репозитория не добавляйте второй README, `.gitignore` или лицензию: они уже находятся в архиве.

### Отправка проекта на GitHub

Распакуйте ZIP, откройте терминал в каталоге `c-http-server-lab` и выполните:

```bash
git init -b main
git add .
git commit -m "Initial release: C HTTP server learning lab"
git remote add origin https://github.com/YOUR-USERNAME/c-http-server-lab.git
git push -u origin main
```

Замените `YOUR-USERNAME` на имя вашего аккаунта GitHub. После первой отправки в разделе **Actions** запустится workflow сборки и тестирования.

### Публикация документации

1. Откройте **Settings → Pages** в репозитории.
2. Выберите **GitHub Actions** в поле **Source**.
3. В разделе **Actions** запустите **Deploy documentation site to GitHub Pages** или отправьте изменение в каталоге `site/`.
4. После успешного завершения URL сайта появится в результате workflow или в настройках Pages.

GitHub Pages размещает статическую страницу документации, но не запускает процесс C-сервера. Саму программу нужно отдельно собрать и запустить в Linux/WSL.
