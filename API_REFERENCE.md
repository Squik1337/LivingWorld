# Palworld Living Ecosystem - API Reference

## 📚 Полный справочник по API модуля

---

## AEcosystemManager

Главный класс управления экосистемой. Инициализирует все подсистемы и управляет основным тиком.

### Публичные методы

#### Инициализация

```cpp
void InitializeEcosystem()
```
Инициализирует все компоненты экосистемы. Вызывается автоматически в BeginPlay().

**Пример:**
```cpp
if (EcosystemManager)
{
    EcosystemManager->InitializeEcosystem();
}
```

---

#### Управление популяциями

```cpp
void RegisterWildPal(APalCharacter* Pal)
```
Регистрирует дикого пала для отслеживания.

**Параметры:**
- `Pal` — указатель на APalCharacter

**Пример:**
```cpp
EcosystemManager->RegisterWildPal(SpawnedWildPal);
```

---

```cpp
void UnregisterWildPal(APalCharacter* Pal)
```
Удаляет пала из отслеживания.

**Пример:**
```cpp
EcosystemManager->UnregisterWildPal(DeadPal);
```

---

```cpp
void OnWildPalDeath(APalCharacter* DeadPal, APalCharacter* Killer)
```
Вызывается когда дикий пал умирает. Определяет причину смерти.

**Параметры:**
- `DeadPal` — умерший пал
- `Killer` — убийца (nullptr если не от хищника)

**Пример:**
```cpp
// Когда хищник убивает жертву
EcosystemManager->OnWildPalDeath(PreyPal, PredatorPal);

// Когда пал умирает от голода
EcosystemManager->OnWildPalDeath(StarvedPal, nullptr);
```

---

#### Статистика

```cpp
void GetBiomeStats(const FVector& Location, FBiomeStats& OutStats)
```
Получает статистику биома в заданной точке.

**Параметры:**
- `Location` — координата в мире
- `OutStats` — выходная структура с статистикой

**Пример:**
```cpp
FBiomeStats Stats;
EcosystemManager->GetBiomeStats(PlayerLocation, Stats);
UE_LOG(LogTemp, Warning, TEXT("Herbivores: %d/%d"), 
       Stats.TotalHerbivores, 50);
```

---

```cpp
int32 GetCurrentPopulation(const FString& PalSpecies, const FVector& Location)
```
Получает текущую популяцию вида в зоне.

**Возвращает:** Количество палов этого вида

**Пример:**
```cpp
int32 LambPop = EcosystemManager->GetCurrentPopulation(TEXT("Lamball"), PlayerLocation);
UE_LOG(LogTemp, Warning, TEXT("Lamball population: %d"), LambPop);
```

---

```cpp
int32 GetMaxPopulation(const FString& BiomeName, const FString& Species)
```
Получает максимально допустимую популяцию вида в биоме.

**Возвращает:** Максимум палов

**Пример:**
```cpp
int32 MaxLamb = EcosystemManager->GetMaxPopulation(TEXT("Grassland"), TEXT("Lamball"));
```

---

#### Запросы для AI

```cpp
bool ShouldHunt(APalCharacter* HunterPal)
```
Определяет, должен ли хищник охотиться прямо сейчас.

**Возвращает:** true если охота вероятна, false если нет

**Пример:**
```cpp
if (EcosystemManager->ShouldHunt(MyPal))
{
    // Начать охоту
}
```

---

```cpp
bool CanSpawnNewPal(const FString& Species, const FVector& Location)
```
Проверяет, можно ли спавнить нового пала этого вида в этом месте.

**Возвращает:** true если популяция ниже лимита

**Пример:**
```cpp
if (EcosystemManager->CanSpawnNewPal(TEXT("Lamball"), BirthLocation))
{
    // Спавнить молодого Lamball
}
```

---

```cpp
APalCharacter* FindPreyForHunter(APalCharacter* HunterPal, float SearchRadius = 2000.0f)
```
Находит ближайшую добычу для хищника.

**Параметры:**
- `HunterPal` — хищник, ищущий еду
- `SearchRadius` — радиус поиска (по умолчанию 2000м)

**Возвращает:** Указатель на палу-жертву или nullptr

**Пример:**
```cpp
APalCharacter* Prey = EcosystemManager->FindPreyForHunter(MyHunterPal, 2000.0f);
if (Prey)
{
    // Начать атаку на добычу
}
```

---

#### Утилиты

```cpp
FString GetBiomeAtLocation(const FVector& Location)
```
Определяет биом в заданной точке.

**Возвращает:** Название биома (e.g., "Grassland", "Desert")

---

```cpp
EPalSpeciesType GetSpeciesType(const FString& SpeciesName)
```
Возвращает тип вида (травоядный, хищник, апекс).

**Возвращает:** EPalSpeciesType (Herbivore, Carnivore, Apex, Omnivore, Unknown)

**Пример:**
```cpp
EPalSpeciesType Type = EcosystemManager->GetSpeciesType(TEXT("Rushoar"));
// Возвращает EPalSpeciesType::Carnivore
```

---

```cpp
bool IsHerbivore(const FString& SpeciesName)
bool IsCarnivore(const FString& SpeciesName)
```
Удобные проверки типа вида.

**Пример:**
```cpp
if (EcosystemManager->IsHerbivore(TEXT("Lamball")))
{
    // Это травоядный пал
}
```

---

```cpp
void ExecuteConsoleCommand(const FString& Command)
```
Выполняет команду в консоли.

**Пример:**
```cpp
EcosystemManager->ExecuteConsoleCommand(TEXT("ple_stats"));
```

---

### Публичные свойства (UPROPERTY)

```cpp
// === Производительность ===
float DetailedSimulationRadius = 3000.0f;
float AbstractSimulationTickInterval = 5.0f;

// === Популяции ===
int32 MaxHerbivoresPerBiome = 50;
int32 MaxCarnivoresPerBiome = 15;

// === Охота ===
float HuntingProbability = 0.3f;
float HunterDamageMultiplier = 1.2f;

// === Выживание ===
float HungerDamagePerSecond = 1.0f;
float MaxWildPalAge = 3600.0f;
float OldAgeDamageMultiplier = 1.5f;

// === Размножение ===
float BirthProbabilityPerMinute = 0.01f;
float MutationChance = 0.05f;

// === События ===
bool bEnableRandomEvents = true;
float EventTriggerChancePerMinute = 0.05f;
```

---

## FHuntingSystem

Система управления охотой и пищевыми цепочками.

### Публичные методы

```cpp
void Initialize()
```
Инициализирует базу данных о диете видов.

---

```cpp
bool CanHunt(APalCharacter* HunterPal)
```
Проверяет, может ли пал охотиться (должен быть хищником).

**Возвращает:** true если хищник, false если травоядный

---

```cpp
bool IsPreyFor(APalCharacter* Prey, APalCharacter* Predator)
```
Проверяет, является ли Prey добычей для Predator.

**Пример:**
```cpp
if (HuntingSystem->IsPreyFor(Lamball, Rushoar))
{
    // Rushoar охотится на Lamball
}
```

---

```cpp
EPalSpeciesType GetSpeciesType(const FString& SpeciesName)
FSpeciesDietInfo GetDietInfo(const FString& SpeciesName)
```
Получает информацию о виде.

**Пример:**
```cpp
FSpeciesDietInfo DietInfo = HuntingSystem->GetDietInfo(TEXT("Rushoar"));
float SearchRadius = DietInfo.HunterSearchRadius; // 2000м
```

---

```cpp
void OnHuntingSuccess(APalCharacter* HunterPal, APalCharacter* PreyPal)
void OnHuntingFailure(APalCharacter* HunterPal)
```
Обработка результатов охоты.

---

## FAIModifier

Модификация поведения AI для охоты и бегства.

### Публичные методы

```cpp
void ModifyAIForHunting(APalCharacter* HunterPal)
```
Включает режим охоты для AI.

**Пример:**
```cpp
AIModifier->ModifyAIForHunting(RushoarPal);
// Теперь Rushoar будет активно искать добычу
```

---

```cpp
void ModifyAIForFleeing(APalCharacter* PreyPal)
```
Включает режим бегства для AI.

---

```cpp
bool ShouldStartHunting(APalCharacter* HunterPal)
bool ShouldFlee(APalCharacter* PreyPal)
```
Запросы текущего состояния.

---

## FEventSystem

Система случайных событий в экосистеме.

### Публичные методы

```cpp
void TriggerRandomEvent()
```
Триггерит случайное событие.

**Пример:**
```cpp
EventSystem->TriggerRandomEvent();
// Может быть Migration, War, Alpha Appearance и т.д.
```

---

```cpp
void TriggerEvent(EEcosystemEventType EventType, const FVector& Location)
```
Триггерит конкретное событие в локации.

**Пример:**
```cpp
EventSystem->TriggerEvent(EEcosystemEventType::Epidemic, PlayerLocation);
```

---

```cpp
TArray<FEcosystemEvent> GetActiveEventsInRadius(const FVector& Location, float Radius)
```
Получает активные события в радиусе.

**Пример:**
```cpp
TArray<FEcosystemEvent> Events = EventSystem->GetActiveEventsInRadius(Location, 2000.0f);
for (const FEcosystemEvent& Event : Events)
{
    if (Event.EventType == EEcosystemEventType::Epidemic)
    {
        // Есть эпидемия рядом!
    }
}
```

---

## FSurvivalSystem

Система выживания для диких палов (голод, старость, болезни).

### Публичные методы

```cpp
void UpdateWildPalSurvival(APalCharacter* Pal, float DeltaTime)
```
Обновляет состояние выживания пала. Вызывается в основном тике.

---

```cpp
bool IsStarving(APalCharacter* Pal)
bool IsOld(APalCharacter* Pal)
```
Запросы состояния пала.

**Пример:**
```cpp
if (SurvivalSystem->IsStarving(WildPal))
{
    // Пал близок к смерти от голода
    // AI должна попытаться найти еду
}
```

---

```cpp
float GetHungerLevel(APalCharacter* Pal)
float GetCurrentAge(APalCharacter* Pal)
```
Получает конкретные значения голода и возраста.

---

```cpp
void OnFoodEaten(APalCharacter* Pal, float NutritionValue)
```
Вызывается когда пал ест.

**Пример:**
```cpp
SurvivalSystem->OnFoodEaten(WildPal, 50.0f); // 50 единиц питания
// Голод снизится на 50, восстановится 100 HP
```

---

```cpp
void OnPredatorAttacked(APalCharacter* PreyPal, float DamageAmount)
```
Вызывается когда жертву атакует хищник.

---

```cpp
void OnEpidemicAffected(APalCharacter* Pal, float Intensity)
```
Применяет эффекты эпидемии события.

**Пример:**
```cpp
// Во время события Epidemic
SurvivalSystem->OnEpidemicAffected(WildPal, 0.7f); // 70% интенсивность
// Пал получит урон и будет ослаблен
```

---

## Перечисления (Enums)

### EPalSpeciesType
```cpp
enum class EPalSpeciesType : uint8
{
    Herbivore,  // Травоядный
    Carnivore,  // Хищник
    Apex,       // Апекс-хищник
    Omnivore,   // Всеядный
    Unknown     // Неизвестный
};
```

---

### EPalDeathReason
```cpp
enum class EPalDeathReason : uint8
{
    PlayerKill,      // Убит игроком
    PredatorKill,    // Убит хищником
    Starvation,      // Голод
    OldAge,          // Старость
    Unknown          // Неизвестная причина
};
```

---

### EEcosystemEventType
```cpp
enum class EEcosystemEventType : uint8
{
    Migration,           // Миграция
    TerritorialWar,      // Территориальная война
    AlphaPalAppearance,  // Появление Альфа-пала
    Epidemic,            // Эпидемия
    FoodAbundance,       // Изобилие еды
    NaturalDisaster      // Стихийное бедствие
};
```

---

## Структуры данных (Structs)

### FBiomeStats
```cpp
struct FBiomeStats
{
    FString BiomeName;                              // Название биома
    TMap<FString, FSpeciesPopulation> SpeciesData;  // Данные по видам
    int32 TotalHerbivores;                          // Всего травоядных
    int32 TotalCarnivores;                          // Всего хищников
    float HealthBalance;                            // Баланс экосистемы
    float LastUpdateTime;                           // Когда обновилась последний раз
};
```

---

### FWildPalInfo
```cpp
struct FWildPalInfo
{
    APalCharacter* PalReference;        // Указатель на пала
    FString SpeciesName;                // Вид
    float Age;                          // Возраст (секунды)
    float Hunger;                       // Голод (0-100)
    float CurrentHealth;                // Текущее здоровье
    FVector LastSeenLocation;           // Последняя известная позиция
    APalCharacter* CurrentPrey;         // Текущая добыча
    APalCharacter* CurrentThreat;       // Текущая угроза
    TArray<FPalTrait> Traits;           // Черты (мутации)
    bool bIsHunting;                    // Охотится ли сейчас
    bool bIsFleeing;                    // Бежит ли сейчас
};
```

---

### FEcosystemEvent
```cpp
struct FEcosystemEvent
{
    EEcosystemEventType EventType;      // Тип события
    FVector EventLocation;              // Локация события
    float EventRadius;                  // Радиус влияния
    FString AffectedSpecies;            // Затронутый вид
    float Intensity;                    // Интенсивность (0-1)
    float Duration;                     // Длительность (секунды)
    FString Description;                // Описание события
};
```

---

## Примеры использования

### Пример 1: Проверка охоты хищника

```cpp
void AMyAIController::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    APalCharacter* MyPal = GetCharacter<APalCharacter>();
    if (!MyPal) return;

    // Проверяем, должен ли хищник охотиться
    if (EcosystemManager->IsCarnivore(MyPal->GetCharacterNickname().ToString()))
    {
        if (EcosystemManager->ShouldHunt(MyPal))
        {
            // Ищем добычу
            APalCharacter* Prey = EcosystemManager->FindPreyForHunter(MyPal, 2000.0f);
            if (Prey)
            {
                // Начинаем охоту
                AIModifier->ModifyAIForHunting(MyPal);
                SetFocus(Prey, EAIFocusPriority::Gameplay);
            }
        }
    }
}
```

---

### Пример 2: Отслеживание популяций

```cpp
void AMyGameMode::DisplayEcosystemStats()
{
    FBiomeStats Stats;
    FVector PlayerLocation = GetWorld()->GetFirstPlayerController()->GetPawn()->GetActorLocation();
    
    EcosystemManager->GetBiomeStats(PlayerLocation, Stats);

    UE_LOG(LogTemp, Warning, TEXT("=== ECOSYSTEM STATS ==="));
    UE_LOG(LogTemp, Warning, TEXT("Biome: %s"), *Stats.BiomeName);
    UE_LOG(LogTemp, Warning, TEXT("Herbivores: %d"), Stats.TotalHerbivores);
    UE_LOG(LogTemp, Warning, TEXT("Carnivores: %d"), Stats.TotalCarnivores);
    UE_LOG(LogTemp, Warning, TEXT("Balance: %.2f"), Stats.HealthBalance);
}
```

---

### Пример 3: Обработка смерти пала

```cpp
void AMyGameMode::OnCharacterDied(APalCharacter* DeadPal, AActor* Killer)
{
    // Определяем причину смерти
    APalCharacter* KillerPal = Cast<APalCharacter>(Killer);
    
    // Уведомляем менеджер экосистемы
    if (EcosystemManager && DeadPal->IsWildPal()) // Если это дикий пал
    {
        EcosystemManager->OnWildPalDeath(DeadPal, KillerPal);
    }
}
```

---

## Лучшие практики

1. **Всегда проверяйте nullptr** перед использованием указателей:
   ```cpp
   if (EcosystemManager && Pal)
   {
       // Безопасно использовать
   }
   ```

2. **Кэшируйте результаты запросов**:
   ```cpp
   // Плохо: переделаем поиск каждый тик
   if (EcosystemManager->ShouldHunt(MyPal))
   {
       APalCharacter* Prey = EcosystemManager->FindPreyForHunter(MyPal);
   }

   // Хорошо: кэшируем на время
   static float LastHuntCheckTime = 0.0f;
   if (GetWorld()->GetTimeSeconds() - LastHuntCheckTime > 5.0f)
   {
       LastHuntCheckTime = GetWorld()->GetTimeSeconds();
       CurrentPrey = EcosystemManager->FindPreyForHunter(MyPal);
   }
   ```

3. **Используйте правильные логирование уровни**:
   - `Verbose` — детальная информация для отладки
   - `Warning` — важные события
   - `Error` — ошибки

---

Удачи в разработке! 🚀
