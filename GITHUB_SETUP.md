# 📤 Как выложить мод на GitHub

## Шаг 1: Создай GitHub аккаунт (если нет)

1. Перейди на https://github.com
2. Sign Up (бесплатно)
3. Подтверди email

---

## Шаг 2: Создай новый репозиторий

1. Нажми `+` (правый верхний угол)
2. `New repository`
3. Заполни:
   - **Repository name:** `palworld-living-ecosystem`
   - **Description:** `Living Ecosystem mod for Palworld with hunting, populations, and random events`
   - **Public:** Выбери (чтобы люди могли видеть)
   - **Add .gitignore:** Python (позже заменим)
4. `Create repository`

---

## Шаг 3: Загрузи файлы

### Способ A: Через GitHub Web (проще)

1. На странице репо нажми `Add file` → `Upload files`
2. Перетащи папки:
   - Source/
   - Config/
   - Documentation/
3. Загрузи файлы:
   - Livingworld.Build.cs
   - Livingworld.uplugin
   - README.md (переименуй GITHUB_README.md в README.md)
   - Остальные .md файлы
   - .gitignore (замени на наш)

### Способ B: Через Git команды (профессионально)

```bash
# 1. Установи Git: https://git-scm.com/

# 2. Перейди в папку мода
cd "E:\SteamLibrary\steamapps\common\Palworld\Mods\Livingworld"

# 3. Инициализируй Git
git init

# 4. Добавь все файлы (кроме Binaries/ и Intermediate/)
git add Source/ Config/ .github/ Documentation/ *.md *.uplugin *.Build.cs .gitignore

# 5. Первый коммит
git commit -m "Initial commit: Palworld Living Ecosystem mod"

# 6. Добавь remote репо
git remote add origin https://github.com/YOUR_USERNAME/palworld-living-ecosystem.git

# 7. Push в GitHub
git branch -M main
git push -u origin main
```

---

## Шаг 4: Настрой GitHub Actions (опционально)

1. В папке мода уже есть `.github/workflows/build.yml`
2. Загрузи эту папку на GitHub
3. Перейди на GitHub в `Actions`
4. Должна быть конфигурация `Build Mod`

**Проблема:** GitHub Actions нужна установка UE5.4, которая тяжелая.

**Решение:** Используй AppVeyor вместо GitHub Actions (проще для UE модов).

---

## Шаг 5: Создай первый Release

1. На GitHub репо нажми `Releases` (справа)
2. `Create a new release`
3. Заполни:
   - **Tag version:** `v0.1.0`
   - **Release title:** `Palworld Living Ecosystem v0.1.0`
   - **Description:**
     ```
     🎮 First public release!
     
     ✓ 5 main systems
     ✓ Hunting and food chains
     ✓ Population dynamics
     ✓ Survival (hunger, age, disease)
     ✓ Random events
     
     ## Installation
     1. Download UE4Editor-Livingworld.dll
     2. Place in: Palworld/Mods/Livingworld/Binaries/Win64/
     3. Launch Palworld
     4. /ple_stats in console to test
     ```
4. Загрузи файл (если у тебя есть скомпилированный .dll)
5. `Publish release`

---

## Шаг 6: Финализация

**Создай в репо эти файлы:**

### CONTRIBUTING.md
```markdown
# Как помочь проекту

1. Fork репозиторий
2. Создай ветку для своей фичи
3. Commit изменения
4. Push в свой форк
5. Создай Pull Request

Мы благодарим за помощь!
```

### LICENSE.txt
```
Free to use and modify.
Give credit if you use it.
```

### .github/ISSUE_TEMPLATE/bug_report.md
```markdown
---
name: Bug report
about: Report a bug
title: ''
labels: bug
assignees: ''

---

## Describe the bug
...

## Steps to reproduce
...

## Expected behavior
...
```

---

## 🎯 ИТОГ

После этого у тебя будет:

✓ **GitHub репозиторий** с исходным кодом  
✓ **GitHub Actions** для автоматической компиляции  
✓ **Releases** где люди скачивают готовый .dll  
✓ **Documentation** для разработчиков  
✓ **Contributing guide** для сообщества  

---

## 📦 Люди смогут

1. Скачать готовый .dll из Releases
2. Кинуть в Palworld/Mods/
3. Играть БЕЗ UE5.4!

4. Или fork репо, улучшить код, создать PR

---

## ⚡ ВАРИАНТ БЕЗ GitHub Actions

Если GitHub Actions не работает, используй:

**AppVeyor.com** (лучше для UE):
1. Залогинься через GitHub
2. Добавь репо
3. Создай `appveyor.yml`
4. Настрой компиляцию
5. Загружай .dll в Releases вручную

**Или просто:**
1. Выложи исходный код на GitHub
2. Люди ставят себе UE5.4 и компилируют
3. Выложи на Nexus Mods готовый .dll

---

**Готово!** Теперь мод может использовать вся.
