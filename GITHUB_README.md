# 🌍 Palworld Living Ecosystem - GitHub Edition

[![Build Mod](https://github.com/YOUR_USERNAME/palworld-living-ecosystem/workflows/Build%20Mod/badge.svg)](https://github.com/YOUR_USERNAME/palworld-living-ecosystem/actions)
[![License](https://img.shields.io/badge/license-Free-green)]()
[![Version](https://img.shields.io/badge/version-0.1.0-blue)]()

**Живая экосистема для Palworld с автоматической охотой, популяционной динамикой и случайными событиями.**

## 🎮 Быстрый старт

### Для игроков (Установка мода)

1. **Скачай готовый мод:**
   - Перейди в [Releases](https://github.com/YOUR_USERNAME/palworld-living-ecosystem/releases)
   - Скачай `UE4Editor-Livingworld.dll`

2. **Установи в Palworld:**
   ```
   E:\SteamLibrary\steamapps\common\Palworld\Mods\Livingworld\Binaries\Win64\
   ```

3. **Запусти Palworld:**
   ```
   Мод загружается автоматически!
   ```

4. **Проверь что работает:**
   ```
   Консоль (`) → /ple_stats
   ```

### Для разработчиков (Компиляция)

**Требования:**
- Visual Studio 2022 Community (C++)
- Unreal Engine 5.4

**Компиляция:**
```bash
# Генерируем VS файлы
# (Правой кнопкой на Livingworld.uproject → Generate VS project files)

# Компилируем
msbuild Livingworld.sln /p:Configuration=Development /p:Platform=Win64

# Готовый мод в:
# Binaries/Win64/UE4Editor-Livingworld.dll
```

---

## ✨ Возможности

✓ **Охота и хищничество** - реалистичная пищевая цепь  
✓ **Динамика популяций** - рождение, смерть, старение  
✓ **Случайные события** - миграции, войны, эпидемии  
✓ **Естественный отбор** - выжившие становятся сильнее  
✓ **Оптимизированная симуляция** - не влияет на FPS  

---

## 🎯 Команды в игре

```
/ple_stats           ← Показать статистику экосистемы
/ple_event           ← Триггерить случайное событие
/ple_watch [Pal]     ← Следить за палом
/ple_population      ← Показать популяции
```

---

## 📁 Структура проекта

```
Livingworld/
├── Source/
│   ├── Public/           (Заголовочные файлы)
│   │   ├── EcosystemManager.h
│   │   ├── HuntingSystem.h
│   │   ├── AIModifier.h
│   │   ├── EventSystem.h
│   │   ├── SurvivalSystem.h
│   │   └── EcosystemTypes.h
│   ├── Private/          (Реализация)
│   │   ├── EcosystemManager.cpp
│   │   ├── HuntingSystem.cpp
│   │   ├── AIModifier.cpp
│   │   ├── EventSystem.cpp
│   │   └── SurvivalSystem.cpp
│   └── Livingworld/      (Модуль)
├── Config/
│   └── EcosystemConfig.json
├── Documentation/        (Гайды)
├── Livingworld.Build.cs
└── Livingworld.uplugin
```

---

## 🔧 Компиляция через GitHub Actions

Мод **автоматически компилируется** при каждом push:

1. Push в `main` или `develop` → GitHub Actions запускается
2. Компилирует код на облачных серверах Microsoft
3. Загружает .dll артефакт
4. При создании tag → автоматически создается Release

**Результат:** Всегда готовый .dll для скачивания!

---

## 📚 Документация

| Документ | Описание |
|----------|---------|
| [README.md](README.md) | Основная документация |
| [QUICKSTART.md](QUICKSTART.md) | Быстрый старт |
| [DEVELOPMENT.md](DEVELOPMENT.md) | Гайд разработчика |
| [API_REFERENCE.md](API_REFERENCE.md) | Полный API |
| [PROJECT_STRUCTURE.md](PROJECT_STRUCTURE.md) | Архитектура |

---

## 🤝 Вклад в проект

Приветствуются:
- Pull Requests с новыми фичами
- Issues с багами
- Улучшения документации
- Переводы

```bash
# Форк проекта
# Создай ветку для своей фичи
git checkout -b feature/my-feature

# Commit и Push
git add .
git commit -m "Add my awesome feature"
git push origin feature/my-feature

# Создай Pull Request
```

---

## 📊 Статистика

| Метрика | Значение |
|---------|----------|
| Строк C++ кода | ~1850 |
| Строк документации | ~3500 |
| Компонентов | 5 |
| Команд | 4+ |
| Версия | 0.1.0 (Beta) |

---

## 🎓 Примеры использования

### Пример 1: Проверить охоту
```
1. Найди зону с Lamball и Rushoar
2. Смотри как Rushoar охотится
3. Если работает - мод активен ✓
```

### Пример 2: Триггерить событие
```
1. Открой консоль (`)
2. /ple_event
3. Увидишь "СОБЫТИЕ: Миграция/Война/Эпидемия"
```

### Пример 3: Смотреть статистику
```
1. /ple_stats
2. Видишь популяции в каждом биоме
3. Убиваешь несколько палов
4. /ple_stats снова
5. Числа изменились - экосистема работает!
```

---

## 📝 Лицензия

Этот проект распространяется свободно.

---

## 🚀 Дорожная карта

### Phase 1 (Текущая) ✓
- [x] 5 основных систем
- [x] Охота и хищничество
- [x] Динамика популяций
- [x] Выживание и смерть
- [x] Случайные события

### Phase 2 (Планы)
- [ ] Система болезней
- [ ] Территории и логово
- [ ] Сезонные изменения
- [ ] Влияние игрока
- [ ] Мультиплеер поддержка

---

## 📞 Контакты

- **GitHub Issues:** Для багов и предложений
- **Discussions:** Для обсуждений и идей

---

## 🙏 Спасибо

Спасибо сообществу Palworld за вдохновение!

**Удачи в игре! 🌍✨**

---

**Последнее обновление:** 2026-12-23  
**Статус:** Beta (Активная разработка)
