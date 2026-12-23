#include "EcosystemManager.h"
#include "EcosystemTypes.h"
#include "HuntingSystem.h"
#include "Pal/PalCharacter.h"
#include "Engine/World.h"
#include "TimerManager.h"
#include "Kismet/GameplayStatics.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "Json.h"
#include "JsonUtilities.h"

AEcosystemManager::AEcosystemManager()
{
    PrimaryActorTick.bCanEverTick = true;
    PrimaryActorTick.TickInterval = 0.1f; // Оптимизация: тикаем реже

    AbstractSimulationTimer = 0.0f;
    EventTickTimer = 0.0f;
}

void AEcosystemManager::BeginPlay()
{
    Super::BeginPlay();

    if (!HasAuthority())
    {
        return; // Только на сервере
    }

    UE_LOG(LogTemp, Warning, TEXT("[Livingworld] Экосистема инициализируется..."));

    InitializeEcosystem();
}

void AEcosystemManager::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    if (!HasAuthority())
    {
        return;
    }

    // Абстрактная симуляция для дальних чанков
    AbstractSimulationTimer += DeltaTime;
    if (AbstractSimulationTimer >= AbstractSimulationTickInterval)
    {
        TickAbstractSimulation(AbstractSimulationTimer);
        AbstractSimulationTimer = 0.0f;
    }

    // Случайные события
    EventTickTimer += DeltaTime;
    if (EventTickTimer >= 60.0f) // Каждую минуту
    {
        TickRandomEvents(EventTickTimer);
        EventTickTimer = 0.0f;
    }
}

void AEcosystemManager::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
    Super::EndPlay(EndPlayReason);

    // Очистка
    ChunkToPalsMap.Clear();
    BiomeStatsCache.Clear();

    UE_LOG(LogTemp, Warning, TEXT("[Livingworld] Экосистема завершена."));
}

void AEcosystemManager::InitializeEcosystem()
{
    // Загружаем конфиг
    FString ConfigPath = FPaths::ProjectPluginsDir() / TEXT("Livingworld/Config/EcosystemConfig.json");
    LoadConfigFromFile(ConfigPath);

    // Инициализируем хантинг систему
    // (Будет реализована позже)

    UE_LOG(LogTemp, Warning, TEXT("[Livingworld] Инициализация завершена."));
}

void AEcosystemManager::LoadConfigFromFile(const FString& ConfigPath)
{
    FString JsonString;
    if (!FFileHelper::LoadFileToString(JsonString, *ConfigPath))
    {
        UE_LOG(LogTemp, Warning, TEXT("[Livingworld] Конфиг не найден: %s. Используются значения по умолчанию."), *ConfigPath);
        return;
    }

    // Парсим JSON (реализация позже)
    UE_LOG(LogTemp, Warning, TEXT("[Livingworld] Конфиг загружен из: %s"), *ConfigPath);
}

void AEcosystemManager::RegisterWildPal(APalCharacter* Pal)
{
    if (!Pal)
    {
        return;
    }

    FIntPoint ChunkCoord = GetChunkCoordinate(Pal->GetActorLocation());
    if (!ChunkToPalsMap.Contains(ChunkCoord))
    {
        ChunkToPalsMap.Add(ChunkCoord, TSet<APalCharacter*>());
    }

    ChunkToPalsMap[ChunkCoord].Add(Pal);

    UE_LOG(LogTemp, Verbose, TEXT("[Livingworld] Дикий пал зарегистрирован: %s в чанке [%d, %d]"),
           *Pal->GetCharacterNickname().ToString(), ChunkCoord.X, ChunkCoord.Y);
}

void AEcosystemManager::UnregisterWildPal(APalCharacter* Pal)
{
    if (!Pal)
    {
        return;
    }

    FIntPoint ChunkCoord = GetChunkCoordinate(Pal->GetActorLocation());
    if (ChunkToPalsMap.Contains(ChunkCoord))
    {
        ChunkToPalsMap[ChunkCoord].Remove(Pal);
    }

    UE_LOG(LogTemp, Verbose, TEXT("[Livingworld] Дикий пал удален: %s"), *Pal->GetCharacterNickname().ToString());
}

void AEcosystemManager::OnWildPalDeath(APalCharacter* DeadPal, APalCharacter* Killer)
{
    if (!DeadPal)
    {
        return;
    }

    EPalDeathReason DeathReason = EPalDeathReason::Unknown;

    if (Killer)
    {
        if (Killer->IsPlayerControlled())
        {
            DeathReason = EPalDeathReason::PlayerKill;
        }
        else
        {
            DeathReason = EPalDeathReason::PredatorKill;
        }
    }
    else
    {
        // Определяем причину по состоянию пала
        // (будет реализовано позже с системой голода/старости)
        DeathReason = EPalDeathReason::Unknown;
    }

    UE_LOG(LogTemp, Warning, TEXT("[Livingworld] Пал мертв: %s (Причина: %d)"),
           *DeadPal->GetCharacterNickname().ToString(), (int32)DeathReason);

    UnregisterWildPal(DeadPal);
    UpdateBiomeStats();
}

void AEcosystemManager::GetBiomeStats(const FVector& Location, FBiomeStats& OutStats)
{
    FString BiomeName = GetBiomeAtLocation(Location);

    if (BiomeStatsCache.Contains(BiomeName))
    {
        OutStats = BiomeStatsCache[BiomeName];
    }
}

int32 AEcosystemManager::GetCurrentPopulation(const FString& PalSpecies, const FVector& Location)
{
    FBiomeStats Stats;
    GetBiomeStats(Location, Stats);

    if (Stats.SpeciesData.Contains(PalSpecies))
    {
        return Stats.SpeciesData[PalSpecies].CurrentCount;
    }

    return 0;
}

int32 AEcosystemManager::GetMaxPopulation(const FString& BiomeName, const FString& Species)
{
    // Определяем максимум в зависимости от вида
    EPalSpeciesType SpeciesType = GetSpeciesType(Species);

    if (SpeciesType == EPalSpeciesType::Herbivore)
    {
        return MaxHerbivoresPerBiome;
    }
    else if (SpeciesType == EPalSpeciesType::Carnivore || SpeciesType == EPalSpeciesType::Apex)
    {
        return MaxCarnivoresPerBiome;
    }

    return MaxHerbivoresPerBiome / 2;
}

bool AEcosystemManager::ShouldHunt(APalCharacter* HunterPal)
{
    if (!HunterPal)
    {
        return false;
    }

    // Вероятность охоты
    float RollChance = FMath::FRand();
    return RollChance < HuntingProbability;
}

bool AEcosystemManager::CanSpawnNewPal(const FString& Species, const FVector& Location)
{
    int32 CurrentPop = GetCurrentPopulation(Species, Location);
    int32 MaxPop = GetMaxPopulation(GetBiomeAtLocation(Location), Species);

    return CurrentPop < MaxPop;
}

APalCharacter* AEcosystemManager::FindPreyForHunter(APalCharacter* HunterPal, float SearchRadius)
{
    if (!HunterPal)
    {
        return nullptr;
    }

    // Поиск ближайшей жертвы в радиусе
    FVector HunterLocation = HunterPal->GetActorLocation();
    APalCharacter* NearestPrey = nullptr;
    float NearestDistance = SearchRadius;

    for (auto& ChunkPair : ChunkToPalsMap)
    {
        for (APalCharacter* Pal : ChunkPair.Value)
        {
            if (!Pal || Pal == HunterPal)
            {
                continue;
            }

            float Distance = FVector::Dist(HunterLocation, Pal->GetActorLocation());
            if (Distance < NearestDistance)
            {
                // Проверяем, является ли это правильной жертвой
                // (будет реализовано через HuntingSystem)
                NearestDistance = Distance;
                NearestPrey = Pal;
            }
        }
    }

    return NearestPrey;
}

FString AEcosystemManager::GetBiomeAtLocation(const FVector& Location)
{
    // Упрощенная реализация (позже будет определяться по ландшафту)
    // Временно возвращаем "Grassland"
    return TEXT("Grassland");
}

EPalSpeciesType AEcosystemManager::GetSpeciesType(const FString& SpeciesName)
{
    // Таблица типов (позже будет загружаться из конфига)
    if (SpeciesName.Contains(TEXT("Lamball")) || SpeciesName.Contains(TEXT("Cattiva")) || SpeciesName.Contains(TEXT("Chikipi")))
    {
        return EPalSpeciesType::Herbivore;
    }
    else if (SpeciesName.Contains(TEXT("Rushoar")) || SpeciesName.Contains(TEXT("Direhowl")) || SpeciesName.Contains(TEXT("Daedream")))
    {
        return EPalSpeciesType::Carnivore;
    }
    else if (SpeciesName.Contains(TEXT("Grizzbolt")) || SpeciesName.Contains(TEXT("Lyleen")) || SpeciesName.Contains(TEXT("Blazamut")))
    {
        return EPalSpeciesType::Apex;
    }

    return EPalSpeciesType::Unknown;
}

bool AEcosystemManager::IsHerbivore(const FString& SpeciesName)
{
    return GetSpeciesType(SpeciesName) == EPalSpeciesType::Herbivore;
}

bool AEcosystemManager::IsCarnivore(const FString& SpeciesName)
{
    EPalSpeciesType Type = GetSpeciesType(SpeciesName);
    return Type == EPalSpeciesType::Carnivore || Type == EPalSpeciesType::Apex;
}

void AEcosystemManager::ExecuteConsoleCommand(const FString& Command)
{
    if (Command.StartsWith(TEXT("ple_watch")))
    {
        // Команда отслеживания пала
        UE_LOG(LogTemp, Warning, TEXT("[Livingworld] Watch: %s"), *Command);
    }
    else if (Command.StartsWith(TEXT("ple_event")))
    {
        // Команда запуска события
        TriggerRandomEvent();
    }
    else if (Command.StartsWith(TEXT("ple_stats")))
    {
        // Команда статистики
        UpdateBiomeStats();
    }
}

void AEcosystemManager::TickAbstractSimulation(float DeltaTime)
{
    // Абстрактная симуляция для дальних чанков
    // Пересчитываем популяции без спавна реальных актеров

    for (auto& ChunkPair : ChunkToPalsMap)
    {
        // Проверяем, находится ли чанк далеко от игрока
        // Если да, используем упрощенную симуляцию
    }

    UE_LOG(LogTemp, Verbose, TEXT("[Livingworld] Абстрактная симуляция: %f сек"), DeltaTime);
}

void AEcosystemManager::TickRandomEvents(float DeltaTime)
{
    if (!bEnableRandomEvents)
    {
        return;
    }

    float EventChance = FMath::FRand();
    if (EventChance < (EventTriggerChancePerMinute / 60.0f) * DeltaTime)
    {
        TriggerRandomEvent();
    }
}

void AEcosystemManager::UpdateBiomeStats()
{
    BiomeStatsCache.Clear();

    for (auto& ChunkPair : ChunkToPalsMap)
    {
        for (APalCharacter* Pal : ChunkPair.Value)
        {
            if (!Pal)
            {
                continue;
            }

            FString BiomeName = GetBiomeAtLocation(Pal->GetActorLocation());
            if (!BiomeStatsCache.Contains(BiomeName))
            {
                BiomeStatsCache.Add(BiomeName, FBiomeStats());
                BiomeStatsCache[BiomeName].BiomeName = BiomeName;
            }

            FString SpeciesName = Pal->GetCharacterNickname().ToString();
            if (!BiomeStatsCache[BiomeName].SpeciesData.Contains(SpeciesName))
            {
                BiomeStatsCache[BiomeName].SpeciesData.Add(SpeciesName, FSpeciesPopulation());
                BiomeStatsCache[BiomeName].SpeciesData[SpeciesName].SpeciesName = SpeciesName;
            }

            BiomeStatsCache[BiomeName].SpeciesData[SpeciesName].CurrentCount++;

            if (IsHerbivore(SpeciesName))
            {
                BiomeStatsCache[BiomeName].TotalHerbivores++;
            }
            else if (IsCarnivore(SpeciesName))
            {
                BiomeStatsCache[BiomeName].TotalCarnivores++;
            }
        }
    }
}

void AEcosystemManager::SimulatePalBirth()
{
    // Реализация позже
}

void AEcosystemManager::SimulatePalDeath()
{
    // Реализация позже
}

void AEcosystemManager::TriggerRandomEvent()
{
    if (ChunkToPalsMap.Num() == 0)
    {
        return;
    }

    EEcosystemEventType EventTypes[] = {
        EEcosystemEventType::Migration,
        EEcosystemEventType::TerritorialWar,
        EEcosystemEventType::AlphaPalAppearance,
        EEcosystemEventType::Epidemic
    };

    int32 RandomIndex = FMath::RandRange(0, 3);
    EEcosystemEventType SelectedEvent = EventTypes[RandomIndex];

    UE_LOG(LogTemp, Warning, TEXT("[Livingworld] Случайное событие: %d"), (int32)SelectedEvent);
}

FIntPoint AEcosystemManager::GetChunkCoordinate(const FVector& Location, float ChunkSize)
{
    int32 ChunkX = FMath::FloorToInt(Location.X / ChunkSize);
    int32 ChunkY = FMath::FloorToInt(Location.Y / ChunkSize);
    return FIntPoint(ChunkX, ChunkY);
}

bool AEcosystemManager::IsLocationInDetailedRadius(const FVector& Location)
{
    // Проверяем, находится ли локация в радиусе детальной симуляции от игрока
    APlayerController* PlayerController = GetWorld()->GetFirstPlayerController();
    if (!PlayerController)
    {
        return false;
    }

    FVector PlayerLocation = PlayerController->GetPawn()->GetActorLocation();
    return FVector::Dist(Location, PlayerLocation) <= DetailedSimulationRadius;
}
