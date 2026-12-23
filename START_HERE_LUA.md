# 🎯 НАЧНИ ОТСЮДА - LUA ВЕРСИЯ

## ✅ ГОТОВО! МОД ПЕРЕПИСАН НА LUA!

**ЧТО ЭТО ЗНАЧИТ:**
- ❌ НЕ нужен Unreal Engine
- ❌ НЕ нужна компиляция
- ✅ Просто копируй файлы и играй!

---

## 🚀 ЧТО ДЕЛАТЬ ДАЛЬШЕ (3 ШАГА)

### ШАГ 1: СКАЧАЙ UE4SS (5 минут)

**Что это:** UE4SS - система для загрузки Lua модов в Palworld

**Где скачать:**
1. Перейди: https://github.com/UE4SS-RE/RE-UE4SS/releases
2. Скачай последнюю версию (файл типа `UE4SS_v3.x.x.zip`)
3. Или для Palworld: https://github.com/Okaetsu/RE-UE4SS/releases

**Размер:** ~100 MB

---

### ШАГ 2: УСТАНОВИ (2 минуты)

**Куда устанавливать UE4SS:**
```
E:\SteamLibrary\steamapps\common\Palworld\Pal\Binaries\Win64\
```

**Команды:**
```powershell
# 1. Распакуй скачанный UE4SS куда-нибудь временно
# 2. Скопируй файлы в Palworld:

# Скопируй dwmapi.dll
copy "путь\к\распакованному\dwmapi.dll" "E:\SteamLibrary\steamapps\common\Palworld\Pal\Binaries\Win64\"

# Скопируй папку ue4ss
xcopy /E /I "путь\к\распакованному\ue4ss" "E:\SteamLibrary\steamapps\common\Palworld\Pal\Binaries\Win64\ue4ss"
```

**Или просто:**
Распакуй UE4SS прямо в папку `Win64\` - всё встанет на место автоматически.

---

### ШАГ 3: УСТАНОВИ МОД (1 минута)

**Команда:**
```powershell
xcopy /E /I "E:\SteamLibrary\steamapps\common\Palworld\Mods\Livingworld\Lua" "E:\SteamLibrary\steamapps\common\Palworld\Pal\Binaries\Win64\ue4ss\Mods\Livingworld"
```

**Должно получиться:**
```
Win64\ue4ss\Mods\Livingworld\
├── main.lua
├── enabled.txt
├── README.md
└── scripts\
    └── config.lua
```

---

## 🎮 ШАГ 4: ЗАПУСТИ И ИГРАЙ!

```
1. Запусти Palworld
2. Нажми F10 (открыть консоль UE4SS)
3. Введи: ple_help
4. Видишь команды? РАБОТАЕТ! ✅
```

**Команды:**
- `ple_stats` - Статистика экосистемы
- `ple_event` - Триггерить событие
- `ple_help` - Помощь

---

## ⚡ БЫСТРАЯ УСТАНОВКА (ВСЁ ВМЕСТЕ)

```powershell
# 1. Скачай UE4SS вручную (см. ссылки выше)

# 2. Установи UE4SS (замени путь на свой)
$ue4ssPath = "C:\Downloads\UE4SS"  # <-- Путь где ты распаковал UE4SS
$palworldPath = "E:\SteamLibrary\steamapps\common\Palworld\Pal\Binaries\Win64"

copy "$ue4ssPath\dwmapi.dll" "$palworldPath\"
xcopy /E /I "$ue4ssPath\ue4ss" "$palworldPath\ue4ss"

# 3. Установи мод
xcopy /E /I "E:\SteamLibrary\steamapps\common\Palworld\Mods\Livingworld\Lua" "$palworldPath\ue4ss\Mods\Livingworld"

# 4. Готово!
Write-Host "✅ Установка завершена! Запускай Palworld!"
```

---

## 📚 ПОЛНАЯ ДОКУМЕНТАЦИЯ

Если нужны детали:
- **INSTALL_LUA_VERSION.md** - Подробная инструкция установки
- **Lua/README.md** - Описание Lua версии мода
- **Lua/scripts/config.lua** - Настройки мода

---

## 🎯 ИТОГО

**Время установки:** 10 минут  
**Что нужно:**
1. Скачать UE4SS (100 MB, бесплатно)
2. Скопировать в папку Palworld
3. Скопировать мод
4. Запустить игру

**НЕТ КОМПИЛЯЦИИ! НЕТ UNREAL ENGINE!** ✅

---

## 🐛 ЕСЛИ ЧТО-ТО НЕ РАБОТАЕТ

### Не могу открыть консоль?
- Нажми F10 или ~ (тильда)

### Мод не загружается?
- Проверь путь: `Win64\ue4ss\Mods\Livingworld\main.lua` существует?
- Проверь файл `enabled.txt` содержит `1`

### Команды не работают?
- Введи `ple_help` в консоли
- Смотри логи - должно быть `[Livingworld]`

---

## 🔗 ССЫЛКИ

| Что | Ссылка |
|-----|--------|
| **UE4SS Releases** | https://github.com/UE4SS-RE/RE-UE4SS/releases |
| **Palworld UE4SS** | https://github.com/Okaetsu/RE-UE4SS/releases |
| **GitHub мода** | https://github.com/Squik1337/LivingWorld |
| **UE4SS Docs** | https://docs.ue4ss.com/ |

---

## ✨ ЧТО ДАЛЬШЕ?

После установки:
1. Запусти Palworld
2. Введи `ple_stats` - проверь что мод работает
3. Играй и наслаждайся динамической экосистемой!
4. Настрой параметры в `config.lua` если хочешь

**УДАЧИ!** 🎮🌍

---

**Версия:** 0.2.0 (Lua)  
**Дата:** 23 декабря 2026  
**Статус:** ГОТОВ К УСТАНОВКЕ ✅
