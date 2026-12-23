#pragma once

#include "CoreMinimal.h"
#include "EcosystemTypes.h"

class APalCharacter;
class AEcosystemManager;

/**
 * Система охоты и пищевой цепочки.
 * Управляет AI поведением хищников и жертв.
 */
class LIVINGWORLD_API FHuntingSystem
{
public:
    FHuntingSystem(AEcosystemManager* InManager);
    ~FHuntingSystem();

    // === Инициализация ===
    void Initialize();
    void LoadDietDatabase();

    // === Запросы для AI ===
    bool CanHunt(APalCharacter* HunterPal);
    APalCharacter* FindPreyForHunter(APalCharacter* HunterPal, float SearchRadius);
    bool IsPreyFor(APalCharacter* Prey, APalCharacter* Predator);

    // === Получение информации ===
    EPalSpeciesType GetSpeciesType(const FString& SpeciesName);
    FSpeciesDietInfo GetDietInfo(const FString& SpeciesName);
    float GetHunterDamageMultiplier(APalCharacter* HunterPal);
    float GetPreyFleeChance(APalCharacter* PreyPal, APalCharacter* PredatorPal);

    // === Изменение поведения ===
    void OnHuntingSuccess(APalCharacter* HunterPal, APalCharacter* PreyPal);
    void OnHuntingFailure(APalCharacter* HunterPal);
    void ApplySatietyBuff(APalCharacter* HunterPal, float Duration = 60.0f);

    // === Утилиты ===
    void LogHuntingEvent(APalCharacter* Hunter, APalCharacter* Prey, bool bSuccess);

private:
    // === Данные ===
    AEcosystemManager* EcosystemManager;

    // База данных о диете каждого вида
    TMap<FString, FSpeciesDietInfo> DietDatabase;

    // === Вспомогательные функции ===
    void PopulateDietDatabase();
    FString NormalizeSpeciesName(const FString& SpeciesName);
};
