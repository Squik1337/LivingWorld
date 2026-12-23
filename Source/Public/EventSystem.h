#pragma once

#include "CoreMinimal.h"
#include "EcosystemTypes.h"
#include "Containers/Queue.h"

class AEcosystemManager;
class APalCharacter;

/**
 * Система случайных событий в экосистеме.
 * Генерирует и триггерит события вроде миграций, войн, эпидемий.
 */
class LIVINGWORLD_API FEventSystem
{
public:
    FEventSystem(AEcosystemManager* InManager);
    ~FEventSystem();

    // === Инициализация ===
    void Initialize();

    // === Триггер событий ===
    void TriggerRandomEvent();
    void TriggerEvent(EEcosystemEventType EventType, const FVector& Location);

    // === Управление активными событиями ===
    void UpdateActiveEvents(float DeltaTime);
    void EndEvent(const FEcosystemEvent& Event);

    // === Запросы ===
    TArray<FEcosystemEvent> GetActiveEventsInRadius(const FVector& Location, float Radius);
    bool IsEventActive(EEcosystemEventType EventType);

private:
    AEcosystemManager* EcosystemManager;

    // Очередь активных событий
    TArray<FEcosystemEvent> ActiveEvents;

    // === Генераторы событий ===
    void GenerateMigration(const FVector& Location);
    void GenerateTerritorialWar(const FVector& Location);
    void GenerateAlphaPalAppearance(const FVector& Location);
    void GenerateEpidemic(const FVector& Location);
    void GenerateFoodAbundance(const FVector& Location);
    void GenerateNaturalDisaster(const FVector& Location);

    // === Вспомогательные функции ===
    FString GetRandomSpecies();
    FVector GetRandomLocationNearPlayer();
};
