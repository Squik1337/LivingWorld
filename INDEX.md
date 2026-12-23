# 📑 Палvorld Living Ecosystem - Полный индекс

## 🎯 Начните отсюда

**Новичок?** → Прочитайте **QUICKSTART.md** (5 минут)

**Опытный пользователь?** → Перейдите к **EcosystemConfig.json**

**Разработчик?** → Начните с **DEVELOPMENT.md**

---

## 📚 Все документы (8 файлов)

### 📖 Основная документация

| Файл | Размер | Для кого | Время чтения |
|------|--------|----------|------------|
| **README.md** | 20 KB | Всех | 20 мин |
| **QUICKSTART.md** | 15 KB | Поспешивающих | 5 мин |
| **DEVELOPMENT.md** | 25 KB | Разработчиков | 30 мин |
| **BUILD_INSTRUCTIONS.md** | 20 KB | Компилирующих | 25 мин |
| **API_REFERENCE.md** | 40 KB | Программистов | 45 мин |
| **PROJECT_STRUCTURE.md** | 30 KB | Архитекторов | 35 мин |
| **FILES.md** | 15 KB | Навигационных | 10 мин |
| **SUMMARY.txt** | 10 KB | Суммарных | 5 мин |

---

## 💾 Исходный код (11 файлов C++)

### Заголовочные файлы (.h) — 6 файлов

| Файл | Строк | Назначение |
|------|-------|-----------|
| **EcosystemTypes.h** | 200 | Структуры и перечисления (базовые типы) |
| **EcosystemManager.h** | 150 | Главный менеджер (управляет всем) |
| **HuntingSystem.h** | 90 | Система охоты (определяет хищник/жертва) |
| **AIModifier.h** | 80 | Модификация AI (Behavior Tree) |
| **EventSystem.h** | 80 | Случайные события (миграции, войны) |
| **SurvivalSystem.h** | 70 | Выживание палов (голод, старость) |

### Файлы реализации (.cpp) — 5 файлов

| Файл | Строк | Назначение |
|------|-------|-----------|
| **EcosystemManager.cpp** | 450 | Реализация главного менеджера |
| **HuntingSystem.cpp** | 250 | Реализация охоты (база диеты) |
| **AIModifier.cpp** | 350 | Реализация модификации AI |
| **EventSystem.cpp** | 300 | Реализация событий |
| **SurvivalSystem.cpp** | 300 | Реализация выживания |

### Модуль и сборка — 2 файла

| Файл | Назначение |
|------|-----------|
| **Livingworld.h / Livingworld.cpp** | Инициализация модуля |
| **Livingworld.Build.cs** | Конфигурация сборки |

---

## ⚙️ Конфигурация и метаданные

| Файл | Описание |
|------|---------|
| **EcosystemConfig.json** | Все игровые параметры (популяции, охота, события) |
| **Livingworld.uplugin** | Метаданные плагина для UE5 |

---

## 🗂️ Структура главных каталогов

```
Livingworld/
│
├── 📋 Документация (8 MD + 1 TXT)
│   ├── README.md              ← НАЧНИТЕ ОТСЮДА (пользователи)
│   ├── QUICKSTART.md          ← НАЧНИТЕ ОТСЮДА (разработчики)
│   ├── SUMMARY.txt            ← КРАТКИЙ ОБЗОР
│   ├── INDEX.md               ← ВЫ ЗДЕСЬ
│   ├── DEVELOPMENT.md         (гайд разработчика)
│   ├── BUILD_INSTRUCTIONS.md  (компиляция)
│   ├── API_REFERENCE.md       (справочник)
│   ├── PROJECT_STRUCTURE.md   (архитектура)
│   └── FILES.md               (список файлов)
│
├── 🔧 Source/ (11 C++ файлов)
│   ├── Public/ (6 заголовков)
│   │   ├── EcosystemTypes.h
│   │   ├── EcosystemManager.h
│   │   ├── HuntingSystem.h
│   │   ├── AIModifier.h
│   │   ├── EventSystem.h
│   │   └── SurvivalSystem.h
│   ├── Private/ (5 реализаций)
│   │   ├── EcosystemManager.cpp
│   │   ├── HuntingSystem.cpp
│   │   ├── AIModifier.cpp
│   │   ├── EventSystem.cpp
│   │   └── SurvivalSystem.cpp
│   ├── Livingworld/ (модуль)
│   │   ├── Livingworld.h
│   │   └── Livingworld.cpp
│   └── Livingworld.Build.cs
│
├── ⚙️ Config/ (1 файл)
│   └── EcosystemConfig.json
│
└── 📦 Binaries/ (генерируется)
    └── Win64/
        ├── UE4Editor-Livingworld.dll  ← ГЛАВНЫЙ ФАЙЛ
        └── UE4Editor-Livingworld.lib
```

---

## 🚀 Быстрая навигация по задачам

### "Я хочу играть!"
1. Прочитайте: **README.md**
2. Установите мод
3. Запустите: `/ple_stats`
4. Готово! 🎮

### "Я хочу настроить параметры"
1. Отредактируйте: **Config/EcosystemConfig.json**
2. Измените нужные значения (популяции, охота, события)
3. Перезагрузите Palworld
4. Готово! ⚙️

### "Я хочу компилировать мод"
1. Прочитайте: **BUILD_INSTRUCTIONS.md** (30 мин)
2. Установите: VS 2022 + UE 5.4
3. Следуйте пошаговым инструкциям
4. Готово! 🔧

### "Я хочу добавить новую фичу"
1. Прочитайте: **DEVELOPMENT.md**
2. Прочитайте: **API_REFERENCE.md**
3. Создайте новый файл в Source/Public/
4. Реализуйте в Source/Private/
5. Пересоберите мод
6. Готово! ✨

### "Я хочу понять архитектуру"
1. Прочитайте: **PROJECT_STRUCTURE.md**
2. Посмотрите диаграммы зависимостей
3. Изучите **EcosystemTypes.h** (базовые типы)
4. Изучите **EcosystemManager.h** (главный класс)
5. Готово! 🏗️

---

## 📞 Часто используемые ссылки

| Нужна? | Прочитайте |
|--------|-----------|
| Установка мода | README.md |
| Быстрый старт (5 мин) | QUICKSTART.md |
| Краткий обзор | SUMMARY.txt |
| Настройка параметров | EcosystemConfig.json |
| Компиляция мода | BUILD_INSTRUCTIONS.md |
| Гайд разработчика | DEVELOPMENT.md |
| Справочник API | API_REFERENCE.md |
| Архитектура проекта | PROJECT_STRUCTURE.md |
| Список всех файлов | FILES.md |
| Навигация (вы здесь) | INDEX.md |

---

## 🎯 Навигация по компонентам

### Если вы хотите работать с охотой:

**Файлы:**
- **Source/Public/HuntingSystem.h** (interface)
- **Source/Public/EcosystemTypes.h** (структуры)
- **Source/Private/HuntingSystem.cpp** (реализация)

**Методы:**
```cpp
bool CanHunt(APalCharacter* HunterPal);
bool IsPreyFor(APalCharacter* Prey, APalCharacter* Predator);
APalCharacter* FindPreyForHunter(...);
FSpeciesDietInfo GetDietInfo(const FString& SpeciesName);
```

**Документация:**
- API_REFERENCE.md → Секция "FHuntingSystem"

---

### Если вы хотите работать с AI:

**Файлы:**
- **Source/Public/AIModifier.h**
- **Source/Private/AIModifier.cpp**

**Методы:**
```cpp
void ModifyAIForHunting(APalCharacter* HunterPal);
void ModifyAIForFleeing(APalCharacter* PreyPal);
void HookBehaviorTree(APalCharacter* Pal);
```

**Документация:**
- API_REFERENCE.md → Секция "FAIModifier"

---

### Если вы хотите работать с событиями:

**Файлы:**
- **Source/Public/EventSystem.h**
- **Source/Private/EventSystem.cpp**

**Методы:**
```cpp
void TriggerRandomEvent();
void TriggerEvent(EEcosystemEventType EventType, const FVector& Location);
TArray<FEcosystemEvent> GetActiveEventsInRadius(...);
```

**Документация:**
- API_REFERENCE.md → Секция "FEventSystem"

---

### Если вы хотите работать с выживанием:

**Файлы:**
- **Source/Public/SurvivalSystem.h**
- **Source/Private/SurvivalSystem.cpp**

**Методы:**
```cpp
void UpdateWildPalSurvival(APalCharacter* Pal, float DeltaTime);
bool IsStarving(APalCharacter* Pal);
void OnFoodEaten(APalCharacter* Pal, float NutritionValue);
```

**Документация:**
- API_REFERENCE.md → Секция "FSurvivalSystem"

---

## 📊 Статистика проекта

| Метрика | Значение |
|---------|----------|
| **Строк C++ кода** | ~1850 |
| **Строк документации** | ~3500 |
| **Всего файлов** | 21 |
| **Версия** | 0.1.0 (Beta) |
| **Платформа** | Windows (UE 5.4+) |
| **Язык** | C++ / Markdown |
| **Лицензия** | Свободная |

---

## ✅ Контрольный список

### Установка (для пользователей)
- [ ] Скачан мод с Nexus
- [ ] Распакован в Palworld/Mods/
- [ ] Palworld запущен
- [ ] Введена команда `/ple_stats`
- [ ] Мод работает! ✓

### Компиляция (для разработчиков)
- [ ] Установлены VS 2022 и UE 5.4
- [ ] Скачан исходный код
- [ ] Генерированы VS файлы
- [ ] Решение собирается без ошибок
- [ ] DLL создан в Binaries/Win64/
- [ ] Мод работает! ✓

### Разработка новой фичи
- [ ] Создан .h файл в Source/Public/
- [ ] Создан .cpp файл в Source/Private/
- [ ] Добавлена инициализация в EcosystemManager
- [ ] Добавлен Tick в EcosystemManager
- [ ] Написана документация
- [ ] Пересобран мод
- [ ] Протестировано в игре
- [ ] Готово! ✓

---

## 🔗 Быстрые ссылки по назначению

**Пользователи** (устанавливают мод):
→ README.md → QUICKSTART.md → Игра!

**Игроки** (настраивают параметры):
→ EcosystemConfig.json → Перезагрузка → Результат!

**Разработчики** (компилируют мод):
→ QUICKSTART.md → BUILD_INSTRUCTIONS.md → Visual Studio!

**Программисты** (пишут код):
→ DEVELOPMENT.md → API_REFERENCE.md → Код!

**Архитекторы** (понимают дизайн):
→ PROJECT_STRUCTURE.md → Диаграммы → Понимание!

---

## 🎓 Обучающие ресурсы

| Тема | Файл | Раздел |
|------|------|--------|
| Как это работает | README.md | "Основные механики" |
| API для новичков | QUICKSTART.md | "Первый запуск" |
| Добавление фичи | DEVELOPMENT.md | "Цикл разработки" |
| Вся архитектура | PROJECT_STRUCTURE.md | Вся статья |
| Все методы | API_REFERENCE.md | Все секции |
| Компиляция | BUILD_INSTRUCTIONS.md | Все секции |

---

## 🆘 Если что-то не работает

| Проблема | Прочитайте |
|----------|-----------|
| Мод не загружается | README.md → Установка |
| Команды не работают | QUICKSTART.md → Команды |
| Ошибка компиляции | BUILD_INSTRUCTIONS.md → Решение проблем |
| Не понимаю код | API_REFERENCE.md → Нужный компонент |
| Нужна архитектура | PROJECT_STRUCTURE.md |
| Потерялся в файлах | FILES.md |

---

## 📌 Самые важные файлы

🔴 **ОБЯЗАТЕЛЬНО:**
1. **README.md** — основная информация
2. **EcosystemConfig.json** — настройка параметров
3. **UE4Editor-Livingworld.dll** — сам мод (после компиляции)

🟡 **ВАЖНО:**
4. **EcosystemManager.h** — главный класс
5. **DEVELOPMENT.md** — гайд разработчика

🟢 **ПОЛЕЗНО:**
6. **API_REFERENCE.md** — справочник
7. **PROJECT_STRUCTURE.md** — архитектура

---

## 🎯 Путь к успеху

```
Новичок
  ↓
Прочитайте README.md
  ↓
Установите мод
  ↓
Введите /ple_stats
  ↓
Мод работает!
  ↓
Захотите модифицировать
  ↓
Прочитайте QUICKSTART.md
  ↓
Установите VS + UE5.4
  ↓
Компилируйте мод
  ↓
Добавляйте новые фичи
  ↓
Станьте экспертом!
```

---

## 📝 Версионирование

| Версия | Дата | Статус | Изменения |
|--------|------|--------|----------|
| 0.1.0 | 2026-12-23 | Beta | Начальная версия, 5 основных систем |
| (будущее) | TBD | Planned | Болезни, территории, сезоны |

---

**Последнее обновление: 2026-12-23**

**Статус: Завершено (Phase 1) ✓**

**Начните с README.md или QUICKSTART.md → Удачи! 🚀**
