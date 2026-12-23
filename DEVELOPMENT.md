# Palworld Living Ecosystem - Гайд разработчика

## 🛠️ Настройка окружения

### Требования

- Unreal Engine 5.4+
- Visual Studio 2022 (C++ support)
- Palworld SDK
- Git (опционально)

### Шаги установки

1. **Клонируйте/распакуйте мод:**
   ```bash
   cd Palworld/Mods
   # Если уже есть папка Livingworld, она готова
   ```

2. **Откройте проект в Visual Studio:**
   ```
   Livingworld.sln (если создан через генератор VS)
   ```

3. **Соберите мод:**
   ```bash
   # Через Unreal Engine
   右 Project → Generate Visual Studio project files
   # Затем откройте .sln и соберите
   ```

---

## 📂 Структура проекта

```
Livingworld/
├── Source/
│   ├── Public/
│   │   ├── EcosystemManager.h       # Главный менеджер
│   │   ├── EcosystemTypes.h         # Структуры данных
│   │   ├── HuntingSystem.h          # Охота и пищевая цепь
│   │   ├── AIModifier.h             # Модификация AI
│   │   └── EventSystem.h            # Случайные события
│   ├── Private/
│   │   ├── EcosystemManager.cpp
│   │   ├── HuntingSystem.cpp
│   │   ├── AIModifier.cpp
│   │   ├── EventSystem.cpp
│   │   └── Livingworld.cpp          # Инициализация модуля
│   └── Livingworld/
│       └── Livingworld.h            # Экспорт модуля
├── Config/
│   └── EcosystemConfig.json         # Конфигурация
├── Binaries/
│   └── Win64/
├── Livingworld.Build.cs             # Файл сборки
├── Livingworld.uplugin              # Метаданные плагина
├── README.md                         # Документация пользователя
└── DEVELOPMENT.md                   # Этот файл
```

---

## 🔄 Основной цикл разработки

### 1. Добавление нового компонента

**Пример: PopulationManager**

**Файл:** `Source/Public/PopulationManager.h`
```cpp
#pragma once

#include "CoreMinimal.h"
#include "EcosystemTypes.h"

class AEcosystemManager;

class LIVINGWORLD_API FPopulationManager
{
public:
    FPopulationManager(AEcosystemManager* InManager);
    ~FPopulationManager();

    void Initialize();
    void UpdatePopulations(float DeltaTime);
    void SimulateBirth(const FString& Species, const FVector& Location);
    void SimulateDeath(APalCharacter* DeadPal, EPalDeathReason Reason);

private:
    AEcosystemManager* EcosystemManager;
    TMap<FString, int32> SpeciesDeathCounts;
};
```

**Файл:** `Source/Private/PopulationManager.cpp`
```cpp
#include "PopulationManager.h"
#include "EcosystemManager.h"

FPopulationManager::FPopulationManager(AEcosystemManager* InManager)
    : EcosystemManager(InManager)
{
}

FPopulationManager::~FPopulationManager()
{
}

void FPopulationManager::Initialize()
{
    UE_LOG(LogTemp, Warning, TEXT("[Livingworld] Population Manager initialized."));
}

void FPopulationManager::UpdatePopulations(float DeltaTime)
{
    // Логика обновления популяций
}

void FPopulationManager::SimulateBirth(const FString& Species, const FVector& Location)
{
    // Логика рождения
}

void FPopulationManager::SimulateDeath(APalCharacter* DeadPal, EPalDeathReason Reason)
{
    if (!DeadPal) return;
    
    FString SpeciesName = DeadPal->GetCharacterNickname().ToString();
    SpeciesDeathCounts[SpeciesName]++;
    
    UE_LOG(LogTemp, Warning, TEXT("[Livingworld] %s died. Reason: %d"), 
           *SpeciesName, (int32)Reason);
}
```

### 2. Интеграция в EcosystemManager

Добавьте в `EcosystemManager.h`:
```cpp
class FPopulationManager;

UCLASS()
class LIVINGWORLD_API AEcosystemManager : public AActor
{
    // ... существующий код ...
    
private:
    FPopulationManager* PopulationManager;
};
```

Добавьте в `EcosystemManager.cpp` → `BeginPlay()`:
```cpp
PopulationManager = new FPopulationManager(this);
PopulationManager->Initialize();
```

Добавьте в `EcosystemManager.cpp` → `Tick()`:
```cpp
if (PopulationManager)
{
    PopulationManager->UpdatePopulations(DeltaTime);
}
```

---

## 🎨 Система типов данных

### Добавление нового типа события

**В `EcosystemTypes.h`:**
```cpp
UENUM(BlueprintType)
enum class EEcosystemEventType : uint8
{
    // ... существующие ...
    YourNewEvent UMETA(DisplayName = "Описание события"),
};
```

### Добавление новой черты (Trait)

**В `EcosystemTypes.h`:**
```cpp
USTRUCT(BlueprintType)
struct FPalTrait
{
    GENERATED_BODY()

    UPROPERTY()
    FString TraitName;      // e.g., "FastRunner"
    
    UPROPERTY()
    float SpeedBonus = 0.0f;
};
```

---

## 🔗 Hooking в Palworld

### Перехват смерти пала

**Пример:** Когда пал умирает, сообщаем нашему менеджеру

```cpp
// В EcosystemManager.cpp
void AEcosystemManager::OnWildPalDeath(APalCharacter* DeadPal, APalCharacter* Killer)
{
    // DeadPal — умерший пал
    // Killer — если nullptr, то не от хищника
    
    EPalDeathReason DeathReason = DetermineCauseOfDeath(DeadPal, Killer);
    UnregisterWildPal(DeadPal);
    
    if (PopulationManager)
    {
        PopulationManager->SimulateDeath(DeadPal, DeathReason);
    }
}
```

### Modding через Behavior Tree

Для внедрения охоты в AI:

1. Найдите Base Behavior Tree палов (обычно `BP_PalAI_Base`)
2. Добавьте новые ноды (Service nodes):
   - `Check for Hunt Target` → Проверка наличия добычи
   - `Move to Prey` → Движение к добыче
   - `Attack Prey` → Атака

3. Используйте Blackboard для коммуникации:
   ```cpp
   AIController->GetBlackboardComponent()->SetValueAsObject("HuntTarget", Prey);
   ```

---

## 🧪 Тестирование

### Unit Tests

**Файл:** `Tests/PopulationManagerTests.cpp` (если создадите)

```cpp
#include "Catch2/catch.hpp"
#include "PopulationManager.h"

TEST_CASE("Population Manager")
{
    SECTION("Birth rate increases with abundance")
    {
        // Тест логики рождения
        REQUIRE(BirthRate > BaseRate);
    }
}
```

### Play Tests (в игре)

```
1. Спавните в зону с дикими палами
2. Выполните: /ple_stats
3. Проверьте, что популяции отслеживаются
4. Убейте пала: /ple_event Migration
5. Проверьте, что событие триггерилось
```

---

## 📊 Профилирование

### Измерение производительности

**В EcosystemManager.cpp:**
```cpp
void AEcosystemManager::Tick(float DeltaTime)
{
    double StartTime = FPlatformTime::Seconds();
    
    // ... ваш код ...
    
    double EndTime = FPlatformTime::Seconds();
    double TickTime = (EndTime - StartTime) * 1000.0; // в миллисекундах
    
    if (TickTime > 1.0) // Если тик занял > 1мс
    {
        UE_LOG(LogTemp, Warning, TEXT("[Livingworld] Slow tick: %.2f ms"), TickTime);
    }
}
```

### Целевые метрики

- **Tick time**: < 0.5ms на детальный тик
- **Memory**: < 50MB для мода
- **GC pauses**: < 50ms (не чаще чем раз в 10 сек)

---

## 🐛 Отладка

### Вывод логов

```cpp
// Уровни логирования
UE_LOG(LogTemp, Verbose, TEXT("Debug info"));      // Детально
UE_LOG(LogTemp, Warning, TEXT("Important"));       // Важно
UE_LOG(LogTemp, Error, TEXT("Something failed!"));  // Ошибка
```

### Просмотр логов

```
Saved/Logs/Palworld.log
```

Поиск по фильтру:
```
grep "[Livingworld]" Palworld.log
```

### Команды отладки в игре

```
/ple_debug on          - Вкл детальный логинг
/ple_watch Lamball     - Отслеживать конкретного пала
/ple_population        - Вывести популяции
```

---

## 📦 Компиляция и развертывание

### Компиляция в Release

```bash
# Через Visual Studio
Build → Build Solution (Release)

# Или через командную строку
msbuild Livingworld.sln /p:Configuration=Release
```

### Пакирование для публикации

1. Убедитесь, что собраны Binaries для Win64
2. Создайте архив:
   ```
   Livingworld.rar или .zip
   ```
3. Включите:
   - `Binaries/`
   - `Config/`
   - `Livingworld.uplugin`
   - `README.md`
   - `LICENSE.txt` (опционально)

---

## 🤝 Сотрудничество

### Git workflow

```bash
# Создайте ветку для фичи
git checkout -b feature/hunting-system

# Работайте и коммитьте
git add .
git commit -m "Implement hunting mechanics"

# Push в remote
git push origin feature/hunting-system

# Создайте Pull Request
```

### Code Style

- **Переменные**: `CamelCase` для членов класса, `bBool` префикс для bool
- **Функции**: `PascalCase`
- **Константы**: `UPPER_CASE`
- **Инклюды**: Сортировать по группам (Core, Engine, Plugin)

---

## 📚 Полезные ссылки

- [Unreal Engine C++ Documentation](https://docs.unrealengine.com/)
- [Palworld Modding Community](https://nexusmods.com/palworld)
- [Behavior Tree Documentation](https://docs.unrealengine.com/latest/INT/Engine/AI/BehaviorTrees/)

---

## 🚨 Common Issues

### Проблема: Мод не загружается
**Решение:**
1. Проверьте Binaries/Win64/ существуют
2. Проверьте версию UE (должна быть 5.4+)
3. Переостройте проект

### Проблема: AI не охотится
**Решение:**
1. Проверьте, что вид правильно классифицирован (Carnivore)
2. Убедитесь, что HuntingSystem инициализирован
3. Проверьте Blackboard ключи в AI Controller

### Проблема: Лаги/низкий FPS
**Решение:**
1. Снизьте `DetailedSimulationRadius`
2. Снизьте `MaxHerbivoresPerBiome` и `MaxCarnivoresPerBiome`
3. Отключите `bEnableRandomEvents` временно для тестирования

---

Удачи в разработке! 🚀
