# Палvorld Living Ecosystem - Полный список файлов

## 📁 Структура проекта

```
Livingworld/
│
├── 📋 ДОКУМЕНТАЦИЯ И КОНФИГУРАЦИЯ
│   ├── README.md                      # Основная документация (начните с этого)
│   ├── QUICKSTART.md                  # Быстрый старт для игроков и разработчиков
│   ├── DEVELOPMENT.md                 # Гайд для разработчиков
│   ├── BUILD_INSTRUCTIONS.md          # Инструкции по компиляции
│   ├── API_REFERENCE.md               # Полный справочник API
│   ├── PROJECT_STRUCTURE.md           # Архитектура и структура
│   ├── FILES.md                       # Этот файл - список всех файлов
│   │
│   ├── Livingworld.uplugin            # Метаданные плагина для UE5
│   └── Livingworld.sln                # Visual Studio решение (генерируется)
│
├── 🔧 SOURCE CODE (ИСХОДНЫЙ КОД)
│   │
│   ├── Source/Livingworld/
│   │   ├── Livingworld.h              # Экспорт модуля (логирование)
│   │   └── Livingworld.cpp            # Инициализация модуля
│   │
│   ├── Source/Public/                 # ЗАГОЛОВОЧНЫЕ ФАЙЛЫ (.h)
│   │   │
│   │   ├── EcosystemManager.h         # 📌 Главный менеджер экосистемы
│   │   │   • RegisterWildPal()
│   │   │   • OnWildPalDeath()
│   │   │   • ShouldHunt()
│   │   │   • FindPreyForHunter()
│   │   │   • Управление популяциями и событиями
│   │   │
│   │   ├── EcosystemTypes.h           # 📌 Структуры и перечисления
│   │   │   • EPalSpeciesType (Herbivore, Carnivore, Apex)
│   │   │   • EPalDeathReason (PlayerKill, PredatorKill, Starvation, OldAge)
│   │   │   • EEcosystemEventType (Migration, War, Epidemic и т.д.)
│   │   │   • FBiomeStats (статистика биома)
│   │   │   • FWildPalInfo (информация о диком пале)
│   │   │   • FSpeciesDietInfo (информация о диете вида)
│   │   │   • FPalTrait (черты/мутации)
│   │   │   • FEcosystemEvent (информация о событии)
│   │   │
│   │   ├── HuntingSystem.h            # 📌 Система охоты и пищевой цепи
│   │   │   • CanHunt()
│   │   │   • FindPreyForHunter()
│   │   │   • IsPreyFor()
│   │   │   • GetDietInfo()
│   │   │   • ApplySatietyBuff()
│   │   │
│   │   ├── AIModifier.h               # 📌 Модификация AI поведения
│   │   │   • ModifyAIForHunting()
│   │   │   • ModifyAIForFleeing()
│   │   │   • ModifyAIForForaging()
│   │   │   • HookBehaviorTree()
│   │   │
│   │   ├── EventSystem.h              # 📌 Случайные события
│   │   │   • TriggerRandomEvent()
│   │   │   • GenerateMigration()
│   │   │   • GenerateEpidemic()
│   │   │   • UpdateActiveEvents()
│   │   │
│   │   └── SurvivalSystem.h           # 📌 Выживание палов
│   │       • UpdateWildPalSurvival()
│   │       • UpdateHunger()
│   │       • UpdateAge()
│   │       • IsStarving()
│   │       • OnFoodEaten()
│   │
│   ├── Source/Private/                # ФАЙЛЫ РЕАЛИЗАЦИИ (.cpp)
│   │   │
│   │   ├── EcosystemManager.cpp       # Реализация главного менеджера
│   │   │   ~ 450 строк
│   │   │   • Инициализация подсистем
│   │   │   • Регистрация/удаление палов
│   │   │   • Управление чанками
│   │   │   • Запросы для AI
│   │   │
│   │   ├── HuntingSystem.cpp          # Реализация охоты
│   │   │   ~ 250 строк
│   │   │   • База данных диеты видов
│   │   │   • Логика хищник-жертва
│   │   │   • Определение добычи
│   │   │
│   │   ├── AIModifier.cpp             # Реализация AI модификации
│   │   │   ~ 350 строк
│   │   │   • Модификация Blackboard
│   │   │   • Hooking поведения
│   │   │   • Кэширование целей
│   │   │
│   │   ├── EventSystem.cpp            # Реализация событий
│   │   │   ~ 300 строк
│   │   │   • Генерация событий (Migration, War, Epidemic и т.д.)
│   │   │   • Управление активными событиями
│   │   │   • Эффекты событий
│   │   │
│   │   └── SurvivalSystem.cpp         # Реализация выживания
│   │       ~ 300 строк
│   │       • Расчет голода
│   │       • Старение
│   │       • Восстановление здоровья
│   │       • Смерть от голода/старости
│   │
│   └── Source/Livingworld.Build.cs    # Конфигурация сборки
│       • Зависимости от модулей UE
│       • Пути включаемых файлов
│       • Параметры компиляции
│
├── ⚙️ КОНФИГУРАЦИЯ
│   └── Config/EcosystemConfig.json    # 📌 Конфигурационный файл
│       • Performance (Радиус симуляции, интервалы тиков)
│       • Population (Лимиты популяций)
│       • Hunting (Вероятность охоты, урон, радиусы)
│       • Survival (Голод, старость, восстановление)
│       • Reproduction (Рождение, мутации)
│       • Events (Вероятность, длительность событий)
│       • BiomeSettings (Уникальные параметры каждого биома)
│
└── 📦 СБОРКА (генерируется после компиляции)
    └── Binaries/
        └── Win64/
            ├── UE4Editor-Livingworld.dll      # 🎯 ГЛАВНЫЙ ФАЙЛ МОДА
            └── UE4Editor-Livingworld.lib      # Файл для линковки
```

---

## 📊 Статистика кода

| Компонент | Строк кода | Файлы |
|-----------|-----------|-------|
| **EcosystemManager** | ~450 | .h + .cpp |
| **HuntingSystem** | ~250 | .h + .cpp |
| **AIModifier** | ~350 | .h + .cpp |
| **EventSystem** | ~300 | .h + .cpp |
| **SurvivalSystem** | ~300 | .h + .cpp |
| **EcosystemTypes** | ~200 | .h только |
| **Документация** | ~3000 | .md файлы |
| **Конфиг** | ~100 | .json |
| **ВСЕГО** | ~5300+ | 20+ файлов |

---

## 🎯 Файлы по назначению

### 👤 Если ты — ПОЛЬЗОВАТЕЛЬ
Начни с этих файлов:
1. **README.md** ← Основная документация
2. **QUICKSTART.md** ← Быстрый старт (5 минут)
3. **EcosystemConfig.json** ← Настройка параметров

### 👨‍💻 Если ты — РАЗРАБОТЧИК
Прочитай в этом порядке:
1. **QUICKSTART.md** ← Быстрый старт (30 мин)
2. **DEVELOPMENT.md** ← Гайд разработчика (1 час)
3. **API_REFERENCE.md** ← Справочник API (для кода)
4. **BUILD_INSTRUCTIONS.md** ← Компиляция (если нужна помощь)
5. **PROJECT_STRUCTURE.md** ← Архитектура (понимание)

### 🔧 Если ты хочешь понять КОД
Прочитай эти файлы:
1. **EcosystemTypes.h** ← Все структуры и перечисления
2. **EcosystemManager.h** ← Главный класс
3. **HuntingSystem.h** ← Логика охоты
4. **AIModifier.h** ← Модификация AI
5. **EventSystem.h** ← Случайные события
6. **SurvivalSystem.h** ← Выживание

### 📚 Полная справка
- **API_REFERENCE.md** ← Все методы и параметры
- **PROJECT_STRUCTURE.md** ← Архитектура и зависимости

---

## 🔄 Зависимости между файлами

```
EcosystemTypes.h
├── Содержит все структуры и перечисления
├── Используется в: EcosystemManager, HuntingSystem, AIModifier, EventSystem, SurvivalSystem
└── Не зависит ни от чего (базовый файл)

EcosystemManager.h (.cpp)
├── Главный класс, инициализирует все
├── Управляет: HuntingSystem, AIModifier, EventSystem, SurvivalSystem
├── Используется: всеми подсистемами
└── Зависит от: EcosystemTypes, всех систем

HuntingSystem.h (.cpp)
├── База данных диеты видов
├── Определение хищник/жертва
├── Используется: EcosystemManager, AIModifier, Survival System
└── Зависит от: EcosystemTypes, EcosystemManager

AIModifier.h (.cpp)
├── Модификация Behavior Tree AI
├── Hooking в Blackboard
├── Используется: EcosystemManager
└── Зависит от: EcosystemTypes, HuntingSystem, EcosystemManager

EventSystem.h (.cpp)
├── Генерация и управление событиями
├── Используется: EcosystemManager
└── Зависит от: EcosystemTypes, EcosystemManager

SurvivalSystem.h (.cpp)
├── Голод, старость, болезни
├── Отслеживание состояния палов
├── Используется: EcosystemManager
└── Зависит от: EcosystemTypes, EcosystemManager
```

---

## 💾 Размеры файлов

| Файл | Размер | Описание |
|------|--------|---------|
| **EcosystemManager.cpp** | ~20 KB | Самый большой файл с логикой |
| **HuntingSystem.cpp** | ~12 KB | База диеты видов |
| **AIModifier.cpp** | ~15 KB | Модификация AI |
| **EventSystem.cpp** | ~14 KB | Генерация событий |
| **SurvivalSystem.cpp** | ~13 KB | Выживание палов |
| **EcosystemTypes.h** | ~18 KB | Структуры данных |
| **EcosystemConfig.json** | ~3 KB | Конфигурация |
| **UE4Editor-Livingworld.dll** | ~500 KB | Скомпилированный мод |

---

## 🗂️ Как найти нужный файл

### Нужно изменить параметры?
→ **Config/EcosystemConfig.json**

### Нужно понять, как это работает?
→ **API_REFERENCE.md**

### Нужно добавить новую фичу?
→ **Source/Public/YourNewSystem.h** + **Source/Private/YourNewSystem.cpp**

### Нужно модифицировать охоту?
→ **Source/Public/HuntingSystem.h** + **Source/Private/HuntingSystem.cpp**

### Нужно изменить AI поведение?
→ **Source/Public/AIModifier.h** + **Source/Private/AIModifier.cpp**

### Нужно добавить новое событие?
→ **Source/Public/EventSystem.h** + **Source/Private/EventSystem.cpp**

### Нужно модифицировать голод/старость?
→ **Source/Public/SurvivalSystem.h** + **Source/Private/SurvivalSystem.cpp**

---

## 📝 Порядок компиляции файлов

При компиляции мода файлы компилируются в этом порядке:

1. **EcosystemTypes.h** ← Определение структур
2. **EcosystemManager.h** ← Главный класс
3. **HuntingSystem.h** ← Система охоты
4. **AIModifier.h** ← Модификация AI
5. **EventSystem.h** ← События
6. **SurvivalSystem.h** ← Выживание
7. **Livingworld.h** ← Экспорт модуля
8. **Все .cpp файлы** ← Реализация

Результат:
9. **UE4Editor-Livingworld.dll** ← Скомпилированный мод

---

## 🎯 Быстрые ссылки по задачам

| Задача | Файл | Функция |
|--------|------|---------|
| Изменить максимум популяции | EcosystemConfig.json | Population.MaxHerbivoresPerBiome |
| Включить/выключить охоту | EcosystemConfig.json | Hunting.HuntingProbability |
| Добавить новый вид | HuntingSystem.cpp | PopulateDietDatabase() |
| Изменить урон от голода | EcosystemConfig.json | Survival.HungerDamagePerSecond |
| Добавить новое событие | EventSystem.cpp | GenerateYourEvent() |
| Изменить AI поведение | AIModifier.cpp | ModifyAIForHunting() |
| Триггерить событие в коде | EventSystem.h | TriggerEvent() |
| Проверить смерть пала | EcosystemManager.cpp | OnWildPalDeath() |

---

## ✅ Контрольный список при разработке

При добавлении новой фичи убедитесь что создали:

- [ ] Заголовочный файл в **Source/Public/**
- [ ] Реализацию в **Source/Private/**
- [ ] Добавили в **EcosystemManager** инициализацию
- [ ] Добавили в **EcosystemManager::Tick()** обновление
- [ ] Добавили в **EcosystemTypes.h** если нужны новые структуры
- [ ] Обновили **API_REFERENCE.md** с новыми методами
- [ ] Обновили **DEVELOPMENT.md** с примерами
- [ ] Пересоберили мод
- [ ] Протестировали в игре

---

**Удачи в разработке!** 🚀

Если потеряетесь в файлах, вернитесь сюда и найдите нужный файл по назначению.
