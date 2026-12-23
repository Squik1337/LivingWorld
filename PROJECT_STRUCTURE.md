# Palworld Living Ecosystem - Структура проекта

## 📁 Полная иерархия файлов

```
Livingworld/
│
├── 📄 Livingworld.uplugin              # Метаданные плагина для UE
├── 📄 Livingworld.sln                  # Visual Studio решение
│
├── Source/
│   ├── Livingworld/
│   │   ├── 📄 Livingworld.h            # Экспорт модуля
│   │   └── 📄 Livingworld.cpp          # Инициализация модуля
│   │
│   ├── Public/
│   │   ├── 📄 EcosystemManager.h       # Главный менеджер экосистемы
│   │   ├── 📄 EcosystemTypes.h         # Структуры и перечисления
│   │   ├── 📄 HuntingSystem.h          # Система охоты
│   │   ├── 📄 AIModifier.h             # Модификация AI поведения
│   │   ├── 📄 EventSystem.h            # Случайные события
│   │   └── 📄 SurvivalSystem.h         # Выживание (голод, старость)
│   │
│   ├── Private/
│   │   ├── 📄 EcosystemManager.cpp     # Реализация менеджера
│   │   ├── 📄 HuntingSystem.cpp        # Реализация охоты
│   │   ├── 📄 AIModifier.cpp           # Реализация AI модификации
│   │   ├── 📄 EventSystem.cpp          # Реализация событий
│   │   └── 📄 SurvivalSystem.cpp       # Реализация выживания
│   │
│   └── 📄 Livingworld.Build.cs         # Конфигурация сборки
│
├── Config/
│   └── 📄 EcosystemConfig.json         # Конфигурация (популяции, охота и т.д.)
│
├── Binaries/
│   ├── Win64/                          # Скомпилированные DLL для Windows
│   │   ├── UE4Editor-Livingworld.dll
│   │   └── UE4Editor-Livingworld.lib
│   │
│   └── Linux/                          # (будущая поддержка)
│
├── Intermediate/                       # Временные файлы компиляции
│
├── 📄 README.md                        # Документация для пользователя
├── 📄 DEVELOPMENT.md                   # Гайд для разработчиков
├── 📄 API_REFERENCE.md                 # Полный справочник API
├── 📄 PROJECT_STRUCTURE.md             # Этот файл
├── 📄 LICENSE.txt                      # Лицензия (опционально)
│
└── .gitignore                          # Файл для git (игнорирует Binaries, Intermediate)
```

---

## 🔄 Зависимости между модулями

```
┌─────────────────────────────────────┐
│  EcosystemManager (Main Hub)         │
│  ├─ Инициализирует все              │
│  ├─ Управляет тиком                │
│  └─ Содержит конфиг параметры       │
└─────────────────────────────────────┘
              │
        ┌─────┼─────┬─────┐
        │     │     │     │
        v     v     v     v
   ┌────────────┐ ┌──────────┐ ┌─────────────┐ ┌──────────────┐
   │ Hunting    │ │   AI     │ │   Event     │ │   Survival   │
   │ System     │ │Modifier  │ │  System     │ │   System     │
   ├────────────┤ ├──────────┤ ├─────────────┤ ├──────────────┤
   │• Diet DB   │ │• BT Mods │ │• Migration  │ │• Hunger calc │
   │• Prey/Hunt │ │• Fleeing │ │• War        │ │• Age & Death │
   │• Damage    │ │• Cache   │ │• Epidemic   │ │• Health regen│
   └────────────┘ └──────────┘ └─────────────┘ └──────────────┘
        │              │             │              │
        └──────────────┴─────────────┴──────────────┘
                       │
                       v
         ┌──────────────────────────┐
         │   APalCharacter          │
         │ (Дикие палы в мире)     │
         └──────────────────────────┘
```

---

## 📊 Поток данных

### Инициализация (BeginPlay)

```
1. AEcosystemManager::BeginPlay()
   ├─ LoadConfigFromFile()
   │  └─ Загружает EcosystemConfig.json
   │
   ├─ InitializeEcosystem()
   │  ├─ FHuntingSystem::Initialize()
   │  │  └─ PopulateDietDatabase()
   │  │
   │  ├─ FAIModifier::Initialize()
   │  │  └─ Подготовка Blackboard ключей
   │  │
   │  ├─ FEventSystem::Initialize()
   │  │  └─ Инициализация очереди событий
   │  │
   │  └─ FSurvivalSystem::Initialize()
   │     └─ Инициализация карты палов
   │
   └─ Ready for Tick!
```

### Основной цикл (Tick)

```
1. AEcosystemManager::Tick(DeltaTime)
   │
   ├─ Abstract Simulation Timer += DeltaTime
   │  ├─ Если >= 5 сек:
   │  │  └─ TickAbstractSimulation()
   │  │     ├─ Обновить статистику биомов
   │  │     ├─ Пересчитать популяции (Math model)
   │  │     └─ Триггер рождений/смертей
   │  │
   │  └─ UpdateBiomeStats()
   │     └─ Пересчитать TotalHerbivores, TotalCarnivores
   │
   ├─ Event Tick Timer += DeltaTime
   │  ├─ Если >= 60 сек:
   │  │  └─ TickRandomEvents()
   │  │     ├─ Вероятность триггера события
   │  │     └─ Создать/обновить активные события
   │  │
   │  └─ EventSystem::UpdateActiveEvents()
   │     └─ Снизить Duration для каждого события
   │
   └─ Для каждого зарегистрированного пала:
      ├─ FAIModifier::UpdateAICacheForPal()
      │  └─ Если нужна обновка: переквычислить цель охоты
      │
      ├─ FSurvivalSystem::UpdateWildPalSurvival()
      │  ├─ UpdateHunger()
      │  │  └─ Если голод > 80: наносим урон
      │  │
      │  ├─ UpdateAge()
      │  │  └─ Если возраст > MaxAge: наносим урон от старости
      │  │
      │  └─ UpdateHealth()
      │     └─ Regeneration if not hunting/fleeing
      │
      └─ FHuntingSystem::OnHuntingSuccess/Failure()
         └─ Прикладываем эффекты
```

### Обработка события (OnWildPalDeath)

```
1. EcosystemManager::OnWildPalDeath(DeadPal, Killer)
   │
   ├─ Определить причину смерти:
   │  ├─ Killer != nullptr && Killer->IsPlayerControlled() 
   │  │  → EPalDeathReason::PlayerKill
   │  │
   │  ├─ Killer != nullptr && !IsPlayerControlled()
   │  │  → EPalDeathReason::PredatorKill
   │  │
   │  └─ Killer == nullptr
   │     → Проверить SurvivalSystem (Starvation? OldAge?)
   │
   ├─ UnregisterWildPal(DeadPal)
   │  └─ Удалить из ChunkToPalsMap
   │
   ├─ PopulationManager::SimulateDeath(DeadPal, Reason)
   │  └─ Обновить счетчики смертей по виду
   │
   ├─ UpdateBiomeStats()
   │  └─ Пересчитать биом статистику
   │
   └─ Log evento:
      [Livingworld] Пал мертв: Lamball (Причина: 1 = PredatorKill)
```

---

## 🎲 Система параметров (Config)

### EcosystemConfig.json структура

```json
{
  "EcosystemSettings": {
    "EnableEcosystem": boolean,
    "LogLevel": "Verbose" | "Warning" | "Error"
  },
  
  "Performance": {
    "DetailedSimulationRadius": float,      // Метры
    "AbstractSimulationTickInterval": float, // Секунды
    "ChunkSize": float,                     // Метры
    "MaxActiveChunks": int32
  },
  
  "Population": {
    "MaxHerbivoresPerBiome": int32,
    "MaxCarnivoresPerBiome": int32,
    "MaxApexPredatorsPerBiome": int32
  },
  
  "Hunting": {
    "HuntingProbability": float,            // 0.0-1.0
    "HunterDamageMultiplier": float,        // 1.0 = baseline
    "SearchRadiusForPrey": float,           // Метры
    "AttackRadiusForHunter": float,         // Метры
    "FleeRadiusForPrey": float              // Метры
  },
  
  "Survival": {
    "HungerDamagePerSecond": float,
    "MaxWildPalAge": float,                 // Секунды
    "OldAgeDamageMultiplier": float,
    "StarvationTimeUntilDeath": float       // Секунды
  },
  
  "Reproduction": {
    "BirthProbabilityPerMinute": float,     // 0.0-1.0
    "MinPopulationForBirth": int32,
    "MutationChance": float                 // 0.0-1.0
  },
  
  "Events": {
    "EnableRandomEvents": boolean,
    "EventTriggerChancePerMinute": float,   // 0.0-1.0
    "MigrationEventDuration": float,        // Секунды
    "EpidemicEventDuration": float,
    "MigrationGroupSize": int32
  },
  
  "BiomeSettings": {
    "BiomeName": {
      "MaxHerbivores": int32,
      "MaxCarnivores": int32,
      "CommonSpecies": ["Species1", "Species2"]
    }
  }
}
```

---

## 🔀 Классы и их ответственность

| Класс | Ответственность | Зависит от |
|-------|-----------------|-----------|
| **AEcosystemManager** | Главный органайзер, тик, инициализация | Все |
| **FHuntingSystem** | Определение хищник/жертва, база диеты | - |
| **FAIModifier** | Модификация Behavior Tree, Blackboard | HuntingSystem |
| **FEventSystem** | Генерация и управление событиями | EcosystemManager |
| **FSurvivalSystem** | Голод, старость, здоровье | EcosystemManager |
| **FPopulationManager** (будущее) | Рождение, смерть, статистика | - |

---

## 🛠️ Процесс разработки нового компонента

### Шаг 1: Создать заголовок (Public)

```cpp
// Source/Public/YourNewSystem.h
class LIVINGWORLD_API FYourNewSystem
{
public:
    FYourNewSystem(AEcosystemManager* InManager);
    void Initialize();
    void Tick(float DeltaTime);
};
```

### Шаг 2: Реализовать (Private)

```cpp
// Source/Private/YourNewSystem.cpp
#include "YourNewSystem.h"
#include "EcosystemManager.h"

FYourNewSystem::FYourNewSystem(AEcosystemManager* InManager)
    : EcosystemManager(InManager)
{
}

void FYourNewSystem::Initialize()
{
    UE_LOG(LogTemp, Warning, TEXT("[Livingworld] YourNewSystem initialized."));
}

void FYourNewSystem::Tick(float DeltaTime)
{
    // Логика здесь
}
```

### Шаг 3: Интегрировать в EcosystemManager

**В EcosystemManager.h:**
```cpp
class FYourNewSystem;

private:
    FYourNewSystem* YourNewSystem;
```

**В EcosystemManager.cpp::InitializeEcosystem():**
```cpp
YourNewSystem = new FYourNewSystem(this);
YourNewSystem->Initialize();
```

**В EcosystemManager.cpp::Tick():**
```cpp
if (YourNewSystem)
{
    YourNewSystem->Tick(DeltaTime);
}
```

### Шаг 4: Документировать

- Добавить в README.md секцию
- Добавить примеры в API_REFERENCE.md
- Обновить DEVELOPMENT.md

---

## 🧪 Тестирование компонентов

### Unit Tests (будущее)

```cpp
// Tests/HuntingSystemTests.cpp
#include "Catch2/catch.hpp"
#include "HuntingSystem.h"

TEST_CASE("HuntingSystem - IsPreyFor")
{
    FHuntingSystem System(nullptr);
    REQUIRE(System.IsPreyFor(LambPal, RushoarPal) == true);
    REQUIRE(System.IsPreyFor(RushoarPal, LambPal) == false);
}
```

### Integration Tests (в игре)

```
1. Запустить в PIE (Play In Editor)
2. Спавнить диких палов
3. Выполнить /ple_stats
4. Убить несколько палов
5. Проверить, что статистика обновляется
```

---

## 📈 Масштабирование

### Как добавить новый биом

**В EcosystemConfig.json:**
```json
"BiomeSettings": {
  "NewBiome": {
    "MaxHerbivores": 40,
    "MaxCarnivores": 10,
    "CommonSpecies": ["Species1", "Species2"]
  }
}
```

**В EcosystemManager::GetBiomeAtLocation():**
```cpp
// Добавить логику определения биома
if (Location.X < 5000 && Location.Y < 5000)
{
    return TEXT("NewBiome");
}
```

### Как добавить новый вид пала

**В HuntingSystem::PopulateDietDatabase():**
```cpp
FSpeciesDietInfo NewSpeciesInfo;
NewSpeciesInfo.Type = EPalSpeciesType::Herbivore;
NewSpeciesInfo.PreySpecies = {};
NewSpeciesInfo.PredatorSpecies = { TEXT("ExistingPredator") };
DietDatabase.Add(TEXT("NewSpecies"), NewSpeciesInfo);
```

**В EcosystemManager::GetSpeciesType():**
```cpp
if (SpeciesName.Contains(TEXT("NewSpecies")))
{
    return EPalSpeciesType::Herbivore;
}
```

---

## 📚 Справочные документы

| Документ | Для кого | Содержит |
|----------|----------|----------|
| **README.md** | Пользователей | Описание, установка, основной гайд |
| **DEVELOPMENT.md** | Разработчиков | Setup, структура, CI/CD |
| **API_REFERENCE.md** | Программистов | Все классы, методы, примеры |
| **PROJECT_STRUCTURE.md** | Всех | Архитектура, иерархия, процесс разработки |

---

## 🚀 Развертывание

### Для Nexus Mods

```
1. Компилировать Binaries/
2. Убедиться, что все .h/.cpp файлы в Source/
3. Включить документацию (README.md)
4. Создать архив: Livingworld_v0.1.0.rar
5. Загрузить на Nexus с описанием
```

### Для собственного сервера/репозитория

```bash
git init
git add .
git commit -m "Initial commit: Palworld Living Ecosystem"
git remote add origin https://github.com/yourname/livingworld.git
git push -u origin main
```

---

Удачи в разработке мода! 🌍✨
