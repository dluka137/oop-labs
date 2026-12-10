@echo off
chcp 65001 >nul
cd /d "%~dp0"

where git >nul 2>nul
if errorlevel 1 (
  echo Git не найден. Установите его с https://git-scm.com/downloads/win
  pause
  exit /b 1
)

for /f "delims=" %%i in ('git config --global user.name') do set GITNAME=%%i
if "%GITNAME%"=="" (
  set /p GITNAME=Введите имя для коммитов, например Lukashov Dmitry: 
  set /p GITMAIL=Введите почту от аккаунта GitHub: 
)
if not "%GITMAIL%"=="" (
  git config --global user.name "%GITNAME%"
  git config --global user.email "%GITMAIL%"
)

set /p REPO=Вставьте ссылку на пустой репозиторий GitHub (https://github.com/.../oop-labs.git): 

echo.
echo === 1. Инициализация репозитория
git init
git branch -M main
git add .gitignore README.md setup.bat
git commit -m "Начальный коммит: .gitignore и README"
git remote add origin %REPO%
git push -u origin main
if errorlevel 1 (
  echo Не удалось отправить в GitHub. Проверьте ссылку и вход в аккаунт.
  pause
  exit /b 1
)

echo.
echo === 2. Отдельная ветка для каждой лабораторной
for %%N in (1 2 3 4) do (
  git checkout main
  git checkout -b lab%%N
  git add lab%%N
  git commit -m "Добавлена лабораторная работа №%%N"
  git push -u origin lab%%N
)

echo.
echo === 3. Слияние веток в main
git checkout main
for %%N in (1 2 3 4) do (
  git merge --no-ff lab%%N -m "Слияние ветки lab%%N в main"
)
git push origin main

echo.
echo === 4. Итог
git branch -a
git log --oneline --graph --all
echo.
echo Готово! Сделайте скриншот этого окна для отчёта.
pause
