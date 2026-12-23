#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Containers/Map.h"
#include "Containers/Set.h"
#include "EcosystemTypes.h"
#include "EcosystemManager.generated.h"

class APalCharacter;
class AEcosystemSimulator;

/**
 * Главный менеджер экосистемы.
 * Управляет популяциями, пищевыми цепочками, событиями и симуляцией.
 */
UCLASS()
class LIVINGWORLD_API AEcosystemManager : public AActor
{
    GENERATED_BODY()

public:
    AEcosystemManager();

    virtual void BeginPlay() override;
    virtual void Tick(float DeltaTime) override;
    virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

    // === Инициализация ===
    void InitializeEcosystem();
    void LoadConfigFromFile(const FString& ConfigPath);

    // === Управление популяциями ===
    void RegisterWildPal(APalCharacter* Pal);
    void UnregisterWildPal(APalCharacter* Pal);
    void OnWildPalDeath(APalCharacter* DeadPal, APalCharacter* Killer);

    // === Статистика экосистемы ===
    void GetBiomeStats(const FVector& Location, FBiomeStats& OutStats);
    int32 GetCurrentPopulation(const FString& PalSpecies, const FVector& Location);
    int32 GetMaxPopulation(const FString& BiomeName, const FString& Species);

    // === Запросы для AI ===
    bool ShouldHunt(APalCharacter* HunterPal);
    bool CanSpawnNewPal(const FString& Species, const FVector& Location);
    APalCharacter* FindPreyForHunter(APalCharacter* HunterPal, float SearchRadius = 2000.0f);

    // === Утилиты ===
    FString GetBiomeAtLocation(const FVector& Location);
    EPalSpeciesType GetSpeciesType(const FString& SpeciesName);
    bool IsHerbivore(const FString& SpeciesName);
    bool IsCarnivore(const FString& SpeciesName);

    // === Команды чата (для наблюдения) ===
    void ExecuteConsoleCommand(const FString& Command);

public:
    // Настройки производительности
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ecosystem|Performance")
    float DetailedSimulationRadius = 3000.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ecosystem|Performance")
    float AbstractSimulationTickInterval = 5.0f;

    // Настройки популяций
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ecosystem|Population")
    int32 MaxHerbivoresPerBiome = 50;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ecosystem|Population")
    int32 MaxCarnivoresPerBiome = 15;

    // Настройки охоты
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ecosystem|Hunting")
    float HuntingProbability = 0.3f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ecosystem|Hunting")
    float HunterDamageMultiplier = 1.2f;

    // Настройки голода и старости
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ecosystem|Survival")
    float HungerDamagePerSecond = 1.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ecosystem|Survival")
    float MaxWildPalAge = 3600.0f; // 1 час в игре

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ecosystem|Survival")
    float OldAgeDamageMultiplier = 1.5f;

    // Настройки размножения
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ecosystem|Reproduction")
    float BirthProbabilityPerMinute = 0.01f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ecosystem|Reproduction")
    float MutationChance = 0.05f;

    // Настройки событий
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ecosystem|Events")
    bool bEnableRandomEvents = true;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ecosystem|Events")
    float EventTriggerChancePerMinute = 0.05f;

private:
    // === Внутренние структуры данных ===

    // Отслеживание диких палов по чанкам
    TMap<FIntPoint, TSet<APalCharacter*>> ChunkToPalsMap;

    // Статистика по биомам
    TMap<FString, FBiomeStats> BiomeStatsCache;

    // Таймеры
    float AbstractSimulationTimer;
    float EventTickTimer;

    // === Вспомогательные функции ===

    void TickAbstractSimulation(float DeltaTime);
    void TickRandomEvents(float DeltaTime);
    void UpdateBiomeStats();
    void SimulatePalBirth();
    void SimulatePalDeath();
    void TriggerRandomEvent();

    FIntPoint GetChunkCoordinate(const FVector& Location, float ChunkSize = 5000.0f);
    bool IsLocationInDetailedRadius(const FVector& Location);
};
