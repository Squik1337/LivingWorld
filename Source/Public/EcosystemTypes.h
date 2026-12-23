#pragma once

#include "CoreMinimal.h"
#include "EcosystemTypes.generated.h"

/**
 * Типы палов в пищевой цепочке
 */
UENUM(BlueprintType)
enum class EPalSpeciesType : uint8
{
    Herbivore UMETA(DisplayName = "Травоядный"),
    Carnivore UMETA(DisplayName = "Хищник"),
    Apex UMETA(DisplayName = "Апекс-хищник"),
    Omnivore UMETA(DisplayName = "Всеядный"),
    Unknown UMETA(DisplayName = "Неизвестный")
};

/**
 * Причины смерти пала
 */
UENUM(BlueprintType)
enum class EPalDeathReason : uint8
{
    PlayerKill UMETA(DisplayName = "Убит игроком"),
    PredatorKill UMETA(DisplayName = "Убит хищником"),
    Starvation UMETA(DisplayName = "Голод"),
    OldAge UMETA(DisplayName = "Старость"),
    Unknown UMETA(DisplayName = "Неизвестная причина")
};

/**
 * Типы случайных событий
 */
UENUM(BlueprintType)
enum class EEcosystemEventType : uint8
{
    Migration UMETA(DisplayName = "Миграция"),
    TerritorialWar UMETA(DisplayName = "Территориальная война"),
    AlphaPalAppearance UMETA(DisplayName = "Появление Альфа-пала"),
    Epidemic UMETA(DisplayName = "Эпидемия"),
    FoodAbundance UMETA(DisplayName = "Изобилие еды"),
    NaturalDisaster UMETA(DisplayName = "Стихийное бедствие")
};

/**
 * Структура для отслеживания популяции по виду
 */
USTRUCT(BlueprintType)
struct FSpeciesPopulation
{
    GENERATED_BODY()

    UPROPERTY()
    FString SpeciesName;

    UPROPERTY()
    int32 CurrentCount = 0;

    UPROPERTY()
    int32 MaxCount = 50;

    UPROPERTY()
    int32 DeathsThisHour = 0;

    UPROPERTY()
    int32 BirthsThisHour = 0;

    UPROPERTY()
    float AverageHealth = 100.0f;

    UPROPERTY()
    float AverageAge = 0.0f;
};

/**
 * Статистика биома
 */
USTRUCT(BlueprintType)
struct FBiomeStats
{
    GENERATED_BODY()

    UPROPERTY()
    FString BiomeName;

    UPROPERTY()
    TMap<FString, FSpeciesPopulation> SpeciesData;

    UPROPERTY()
    int32 TotalHerbivores = 0;

    UPROPERTY()
    int32 TotalCarnivores = 0;

    UPROPERTY()
    float HealthBalance = 0.0f; // Положительное = хищников много, отрицательное = жертв много

    UPROPERTY()
    float LastUpdateTime = 0.0f;
};

/**
 * Информация о пищевой цепочке для вида
 */
USTRUCT(BlueprintType)
struct FSpeciesDietInfo
{
    GENERATED_BODY()

    UPROPERTY()
    FString SpeciesName;

    UPROPERTY()
    EPalSpeciesType Type = EPalSpeciesType::Unknown;

    UPROPERTY()
    TArray<FString> PreySpecies;

    UPROPERTY()
    TArray<FString> PredatorSpecies;

    UPROPERTY()
    float BaseAttackPower = 20.0f;

    UPROPERTY()
    float BaseHealth = 100.0f;

    UPROPERTY()
    float HunterSearchRadius = 2000.0f;

    UPROPERTY()
    float HunterAttackRadius = 500.0f;

    UPROPERTY()
    float PreyFleeRadius = 1500.0f;
};

/**
 * Черта (Trait) для мутаций и наследования
 */
USTRUCT(BlueprintType)
struct FPalTrait
{
    GENERATED_BODY()

    UPROPERTY()
    FString TraitName;

    UPROPERTY()
    FString Description;

    UPROPERTY()
    float HealthBonus = 0.0f;

    UPROPERTY()
    float AttackBonus = 0.0f;

    UPROPERTY()
    float DefenseBonus = 0.0f;

    UPROPERTY()
    float SpeedBonus = 0.0f;
};

/**
 * Информация о диком пале для отслеживания
 */
USTRUCT(BlueprintType)
struct FWildPalInfo
{
    GENERATED_BODY()

    UPROPERTY()
    APalCharacter* PalReference = nullptr;

    UPROPERTY()
    FString SpeciesName;

    UPROPERTY()
    float Age = 0.0f;

    UPROPERTY()
    float Hunger = 0.0f; // 0 = не голоден, 100 = мертв от голода

    UPROPERTY()
    float CurrentHealth = 100.0f;

    UPROPERTY()
    FVector LastSeenLocation = FVector::ZeroVector;

    UPROPERTY()
    APalCharacter* CurrentPrey = nullptr;

    UPROPERTY()
    APalCharacter* CurrentThreat = nullptr;

    UPROPERTY()
    TArray<FPalTrait> Traits;

    UPROPERTY()
    float LastHuntTime = 0.0f;

    UPROPERTY()
    bool bIsHunting = false;

    UPROPERTY()
    bool bIsFleeing = false;
};

/**
 * Информация о случайном событии
 */
USTRUCT(BlueprintType)
struct FEcosystemEvent
{
    GENERATED_BODY()

    UPROPERTY()
    EEcosystemEventType EventType;

    UPROPERTY()
    FVector EventLocation = FVector::ZeroVector;

    UPROPERTY()
    float EventRadius = 1000.0f;

    UPROPERTY()
    FString AffectedSpecies;

    UPROPERTY()
    float Intensity = 1.0f; // 0.0 - 1.0

    UPROPERTY()
    float Duration = 0.0f;

    UPROPERTY()
    FString Description;
};
