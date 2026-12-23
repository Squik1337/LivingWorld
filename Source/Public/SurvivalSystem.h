#pragma once

#include "CoreMinimal.h"
#include "EcosystemTypes.h"

class APalCharacter;
class AEcosystemManager;

/**
 * Система выживания для диких палов.
 * Управляет голодом, старением, болезнями.
 */
class LIVINGWORLD_API FSurvivalSystem
{
public:
    FSurvivalSystem(AEcosystemManager* InManager);
    ~FSurvivalSystem();

    // === Инициализация ===
    void Initialize();

    // === Обновление состояния ===
    void UpdateWildPalSurvival(APalCharacter* Pal, float DeltaTime);
    void UpdateHunger(APalCharacter* Pal, float DeltaTime);
    void UpdateAge(APalCharacter* Pal, float DeltaTime);
    void UpdateHealth(APalCharacter* Pal, float DeltaTime);

    // === Запросы ===
    bool IsStarving(APalCharacter* Pal);
    bool IsOld(APalCharacter* Pal);
    float GetHungerLevel(APalCharacter* Pal);
    float GetCurrentAge(APalCharacter* Pal);

    // === Влияние событий ===
    void OnFoodEaten(APalCharacter* Pal, float NutritionValue);
    void OnPredatorAttacked(APalCharacter* PreyPal, float DamageAmount);
    void OnEpidemicAffected(APalCharacter* Pal, float Intensity);

    // === Восстановление ===
    void ApplyRestBuff(APalCharacter* Pal);
    void ApplySatietyBuff(APalCharacter* Pal);

private:
    AEcosystemManager* EcosystemManager;

    // Отслеживание состояния диких палов
    TMap<APalCharacter*, FWildPalInfo> WildPalStates;

    // === Вспомогательные функции ===
    bool CanFindFood(APalCharacter* Pal);
    FVector FindNearestFoodSource(APalCharacter* Pal, float SearchRadius);
};
