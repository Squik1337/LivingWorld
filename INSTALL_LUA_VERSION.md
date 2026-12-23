# 🚀 УСТАНОВКА LUA ВЕРСИИ МОДА (БЕЗ КОМПИЛЯЦИИ!)

**ЭТО ТО ЧТО ТЕБЕ НУЖНО!** Никакой Unreal Engine, никакой компиляции!

---

## ✅ ШАГ 1: СКАЧАЙ UE4SS

UE4SS - это система загрузки Lua модов для Palworld.

**Скачать:**
1. Перейди на: https://github.com/UE4SS-RE/RE-UE4SS/releases
2. Скачай **последнюю версию** (файл типа `UE4SS_v3.x.x.zip`)
3. Или конкретно для Palworld: https://github.com/Okaetsu/RE-UE4SS/releases

**Что скачивать:**
- Ищи файл: `UE4SS-Palworld-xxxxxxxx-zDev.zip`
- Или просто: `UE4SS_vX.X.X.zip`

---

## 📂 ШАГ 2: УСТАНОВИ UE4SS

**Куда устанавливать:**
```
E:\SteamLibrary\steamapps\common\Palworld\Pal\Binaries\Win64\
```

**Что делать:**
1. Распакуй скачанный архив
2. Копируй ВСЮ папку `ue4ss` в `Win64` папку
3. Копируй файл `dwmapi.dll` в `Win64` папку

**Должно получиться:**
```
E:\SteamLibrary\steamapps\common\Palworld\Pal\Binaries\Win64\
├── dwmapi.dll              ← Это UE4SS
├── ue4ss/                  ← Папка UE4SS
│   ├── Mods/               ← Сюда кладутся моды
│   ├── UE4SS-settings.ini
│   └── ... (другие файлы)
└── Palworld-Win64-Shipping.exe  ← Игра
```

---

## 🎮 ШАГ 3: УСТАНОВИ МОД

**Копируй папку мода:**

```powershell
# Из твоего текущего расположения:
E:\SteamLibrary\steamapps\common\Palworld\Mods\Livingworld\Lua\

# В:
E:\SteamLibrary\steamapps\common\Palworld\Pal\Binaries\Win64\ue4ss\Mods\Livingworld\
```

**Команда:**
```powershell
xcopy /E /I "E:\SteamLibrary\steamapps\common\Palworld\Mods\Livingworld\Lua" "E:\SteamLibrary\steamapps\common\Palworld\Pal\Binaries\Win64\ue4ss\Mods\Livingworld"
```

**Должно получиться:**
```
ue4ss\Mods\Livingworld\
├── main.lua          ← Главный файл мода
├── enabled.txt       ← Включен ли мод (1 = да)
└── scripts/
    └── config.lua    ← Настройки мода
```

---

## ⚙️ ШАГ 4: НАСТРОЙ UE4SS (ОПЦИОНАЛЬНО)

Открой файл:
```
E:\SteamLibrary\steamapps\common\Palworld\Pal\Binaries\Win64\ue4ss\UE4SS-settings.ini
```

Убедись что эти строки такие:
```ini
[Debug]
ConsoleEnabled = 1
GuiConsoleEnabled = 1
GuiConsoleVisible = 1

[Mods]
ModLoaderEnabled = 1
```

**Это включит:**
- Консоль UE4SS (для отладки)
- Загрузку модов

---

## 🎯 ШАГ 5: ЗАПУСТИ PALWORLD

```
1. Запусти Palworld через Steam
2. Когда игра загрузится - нажми ~ или F10 (консоль UE4SS)
3. Должен увидеть:
   [Livingworld] Initializing Living Ecosystem mod (Lua)...
   [Livingworld] Living Ecosystem mod loaded!
```

**Если видишь это - МОД РАБОТАЕТ!** ✅

---

## 🕹️ ШАГ 6: ПРОВЕРЬ КОМАНДЫ

В консоли введи:
```
ple_stats
```

Должно вывести:
```
=== LIVING ECOSYSTEM STATISTICS ===
Herbivores: 0
Carnivores: 0
Total Deaths: 0
...
```

**Другие команды:**
```
ple_event    - Триггерит случайное событие
ple_stats    - Показывает статистику
```

---

## 🎉 ГОТОВО!

**ТЫ УСТАНОВИЛ МОД БЕЗ КОМПИЛЯЦИИ!**

Теперь мод:
- ✅ Работает без Unreal Engine
- ✅ Не требует компиляции
- ✅ Просто Lua скрипты
- ✅ Легко редактировать (config.lua)

---

## ⚙️ НАСТРОЙКА

Чтобы изменить параметры мода:

Открой:
```
ue4ss\Mods\Livingworld\scripts\config.lua
```

Измени значения:
```lua
PredatorSuccessRate = 0.35,  -- Измени на 0.5 для 50% шанса охоты
HungerDamagePerSecond = 0.5, -- Измени на 1.0 для быстрого голода
```

Сохрани → Перезапусти Palworld → Изменения применятся!

---

## 🐛 ЕСЛИ НЕ РАБОТАЕТ

### Проблема: Консоль не открывается
**Решение:**
- Нажми F10 или ~ (тильда)
- Проверь UE4SS-settings.ini (ConsoleEnabled = 1)

### Проблема: Мода нет в списке
**Решение:**
- Проверь путь: `ue4ss\Mods\Livingworld\main.lua` существует?
- Проверь файл: `enabled.txt` содержит `1`

### Проблема: Ошибки в консоли
**Решение:**
- Скопируй текст ошибки
- Создай Issue на GitHub с ошибкой
- Или опиши мне проблему

---

## 📋 БЫСТРАЯ ПРОВЕРКА

Запусти PowerShell:
```powershell
# Проверь структуру
ls "E:\SteamLibrary\steamapps\common\Palworld\Pal\Binaries\Win64\dwmapi.dll"
ls "E:\SteamLibrary\steamapps\common\Palworld\Pal\Binaries\Win64\ue4ss"
ls "E:\SteamLibrary\steamapps\common\Palworld\Pal\Binaries\Win64\ue4ss\Mods\Livingworld\main.lua"

# Если все файлы найдены - структура правильная ✓
```

---

## 🎯 ИТОГО

**Что нужно:**
1. Скачать UE4SS (100 MB, бесплатно)
2. Скопировать в папку Palworld
3. Скопировать мод в ue4ss\Mods\
4. Запустить игру
5. ИГРАТЬ! 🎮

**Время установки: 5-10 минут**

**БЕЗ КОМПИЛЯЦИИ! БЕЗ UNREAL ENGINE!** ✅

---

## 🔗 ССЫЛКИ

- **UE4SS Releases:** https://github.com/UE4SS-RE/RE-UE4SS/releases
- **Palworld UE4SS:** https://github.com/Okaetsu/RE-UE4SS/releases
- **UE4SS Документация:** https://docs.ue4ss.com/
- **Palworld Modding Wiki:** https://pwmodding.wiki/

---

**ВОПРОСЫ?** Создай Issue на GitHub или спроси меня! 🚀
