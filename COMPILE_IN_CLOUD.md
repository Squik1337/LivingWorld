# ☁️ Компилировать мод в облаке (БЕЗ Unreal Engine!)

**ПРОБЛЕМА:** У тебя нет места для Unreal Engine  
**РЕШЕНИЕ:** Получаем скомпилированный .dll тремя способами

---

## 🚀 ТРИ СПОСОБА ПОЛУЧИТЬ СКОМПИЛИРОВАННЫЙ MOD

### ⚡ Способ 1: У тебя есть друг с UE5.4?
```
1. Пришли ему исходный код (GitHub ссылку)
2. Он клонирует репо
3. Он компилирует локально (его проблема, не твоя)
4. Он дает тебе файл: Binaries/Win64/UE4Editor-Livingworld.dll
5. Ты кидаешь .dll в свой Palworld/Mods/Livingworld/Binaries/Win64/
6. ИГРАЕШЬ!
```

### ☁️ Способ 2: Компилировать через Nerscylla Cloud
```
1. Перейди на https://github.com/Squik1337/LivingWorld/releases
2. Создай новый Issue на GitHub с меткой "compilation-request"
3. В описании напиши: "Пожалуйста, скомпилируй версию v0.1.0"
4. Сообщество может помочь (но медленно)
5. Или используй другой CI сервис (AppVeyor, Travis - у них есть UE поддержка)
```

### 🏗️ Способ 3: Локальная компиляция (если освободишь место)
```
1. Установи UE5.4 (требует 100+ GB)
2. Следуй инструкциям в HOW_TO_TEST.md
3. Получишь .dll за 30 минут компиляции
```

---

## 📋 ПОШАГОВО

### Шаг 1: Убедись что код на GitHub

Проверь:
```
https://github.com/Squik1337/LivingWorld
```

Должны быть все файлы (Source/, Config/ и т.д.) ✓

### Шаг 2: Создай Release на GitHub

1. Перейди на: https://github.com/Squik1337/LivingWorld
2. Справа нажми **Releases**
3. **Create a new release**
4. Заполни:
   ```
   Tag version: v0.1.0
   Release title: Palworld Living Ecosystem v0.1.0
   Description: (см. ниже)
   ```

5. В Description напиши:
   ```
   🌍 Palworld Living Ecosystem v0.1.0
   
   ✓ Hunting system with food chains
   ✓ Population dynamics
   ✓ Survival mechanics (hunger, age)
   ✓ Random events (migration, wars, epidemics)
   ✓ Optimized for performance
   
   ## Installation
   1. Download UE4Editor-Livingworld.dll
   2. Extract to: Palworld/Mods/Livingworld/Binaries/Win64/
   3. Launch Palworld
   4. Type /ple_stats in console to test
   ```

6. Нажми **Publish release**

### Шаг 3: GitHub Actions запустится автоматически!

После публикации Release:
- GitHub увидит тег `v0.1.0`
- Запустится workflow `build.yml`
- **В облаке начнет компилироваться код!**

---

## ⏳ ЖДЕМ КОМПИЛЯЦИЮ

1. Нажми на вкладку **Actions** в твоем репо
2. Должна быть строка "Build Mod Release"
3. Смотри статус:
   - 🟡 Yellow = компилируется
   - 🟢 Green = готово!
   - 🔴 Red = ошибка

**Это займет 5-30 минут** (зависит от нагрузки облака)

---

## ✅ КОГДА ГОТОВО

1. Возврата на **Releases**
2. Видишь новый Release `v0.1.0`
3. Загруженные файлы:
   - UE4Editor-Livingworld.dll ← **ВОТ ЭТО!**
   - Исходный код

**Скачиваешь .dll и готово!**

---

## 🎮 ТЕПЕРЬ ЛЮДИ СМОГУТ

1. Скачать .dll из GitHub Releases
2. Кинуть в `Palworld/Mods/Livingworld/Binaries/Win64/`
3. Запустить Palworld
4. **ИГРАТЬ!**

**БЕЗ Unreal Engine!** ✓

---

## 🔄 ОБНОВЛЕНИЕ МОДА

Если захочешь обновить мод:

1. Измени код в Source/
2. Коммит и push на GitHub
3. Создай новый Release (например v0.2.0)
4. GitHub Action автоматически скомпилирует
5. Люди скачивают новую версию!

---

## ⚠️ ВАЖНО

GitHub Actions **БЕСПЛАТНО** для публичных репо!

Лимиты:
- 2000 минут компиляции в месяц (бесплатно)
- Этого достаточно для 100+ релизов
- Если нужно больше - 10$ в месяц

---

## ✨ ИТОГ

**Вариант без Unreal Engine:**
- ✅ Код на GitHub
- ✅ GitHub Actions компилирует автоматически
- ✅ Люди скачивают готовый .dll
- ✅ Играют в мод!

**Ты ничего не компилируешь!** 🚀

---

## 🆘 ЕСЛИ ЧТО-ТО НЕ РАБОТАЕТ

### Проблема: Release создан но компиляция не запустилась

**Решение:**
1. Перейди на вкладку **Actions**
2. Нажми на "Build Mod Release"
3. Нажми **Re-run all jobs**

### Проблема: Компиляция упала (красный крестик)

**Решение:**
1. Нажми на красный крестик
2. Смотри логи ошибки
3. Поправь код
4. Push на GitHub
5. Создай новый Release

### Проблема: Файл .dll не загружен в Release

**Решение:**
1. GitHub Actions может компилировать дольше
2. Файл нужно загрузить вручную:
   - Если у друга есть UE5.4 - пусть скомпилирует
   - Скачай .dll у друга
   - Загрузи в Release вручную

---

## 🎯 ГЛАВНОЕ

**ТЫ НЕ КОМПИЛИРУЕШЬ!**  
**GITHUB КОМПИЛИРУЕТ!**

Просто:
1. Code on GitHub ✓ (уже есть)
2. Create Release v0.1.0
3. GitHub берет код → компилирует → выкладывает .dll
4. Люди скачивают и играют!

**Вопросы?** Создай GitHub Issue в репо!
