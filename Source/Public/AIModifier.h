#pragma once

#include "CoreMinimal.h"
#include "EcosystemTypes.h"

class APalCharacter;
class AEcosystemManager;
class FHuntingSystem;

/**
 * Модификатор поведения AI для диких палов.
 * Внедряет охоту, бегство и поиск еды в Behavior Tree.
 */
class LIVINGWORLD_API FAIModifier
{
public:
    FAIModifier(AEcosystemManager* InManager, FHuntingSystem* InHuntingSystem);
    ~FAIModifier();

    // === Инициализация ===
    void Initialize();

    // === Модификация поведения ===
    void ModifyAIForHunting(APalCharacter* HunterPal);
    void ModifyAIForFleeing(APalCharacter* PreyPal);
    void ModifyAIForForaging(APalCharacter* HerbivPal);

    // === Запросы ===
    bool ShouldStartHunting(APalCharacter* HunterPal);
    bool ShouldFlee(APalCharacter* PreyPal);
    APalCharacter* GetCurrentHuntTarget(APalCharacter* HunterPal);
    APalCharacter* GetCurrentThreat(APalCharacter* PreyPal);

    // === Hooking (внедрение в Behavior Tree) ===
    void HookBehaviorTree(APalCharacter* Pal);
    void UnhookBehaviorTree(APalCharacter* Pal);

    // === Кэш данных ===
    void UpdateAICacheForPal(APalCharacter* Pal);

private:
    AEcosystemManager* EcosystemManager;
    FHuntingSystem* HuntingSystem;

    // Кэш целей охоты (чтобы не переквычислять каждый тик)
    TMap<APalCharacter*, APalCharacter*> HuntTargetCache;
    TMap<APalCharacter*, float> LastHuntTargetUpdateTime;

    // Вспомогательные функции
    void CreateBehaviorTreeModifications(APalCharacter* Pal);
    void InjectHuntingBehavior(APalCharacter* HunterPal);
};
