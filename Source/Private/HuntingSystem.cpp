#include "HuntingSystem.h"
#include "EcosystemManager.h"
#include "Pal/PalCharacter.h"

FHuntingSystem::FHuntingSystem(AEcosystemManager* InManager)
    : EcosystemManager(InManager)
{
}

FHuntingSystem::~FHuntingSystem()
{
}

void FHuntingSystem::Initialize()
{
    LoadDietDatabase();
    UE_LOG(LogTemp, Warning, TEXT("[Livingworld] Система охоты инициализирована."));
}

void FHuntingSystem::LoadDietDatabase()
{
    PopulateDietDatabase();
}

void FHuntingSystem::PopulateDietDatabase()
{
    // Травоядные: Lamball, Cattiva, Chikipi, Mozzarina
    FSpeciesDietInfo HerbivoreInfo;
    HerbivoreInfo.Type = EPalSpeciesType::Herbivore;
    HerbivoreInfo.BaseAttackPower = 10.0f;
    HerbivoreInfo.BaseHealth = 50.0f;
    HerbivoreInfo.PreySpecies = {};
    HerbivoreInfo.PredatorSpecies = { TEXT("Rushoar"), TEXT("Direhowl"), TEXT("Daedream"), TEXT("Grizzbolt") };

    DietDatabase.Add(TEXT("Lamball"), HerbivoreInfo);
    DietDatabase.Add(TEXT("Cattiva"), HerbivoreInfo);
    DietDatabase.Add(TEXT("Chikipi"), HerbivoreInfo);
    DietDatabase.Add(TEXT("Mozzarina"), HerbivoreInfo);

    // Хищники: Rushoar, Direhowl, Daedream
    FSpeciesDietInfo CarnivoreInfo;
    CarnivoreInfo.Type = EPalSpeciesType::Carnivore;
    CarnivoreInfo.BaseAttackPower = 25.0f;
    CarnivoreInfo.BaseHealth = 100.0f;
    CarnivoreInfo.PreySpecies = { TEXT("Lamball"), TEXT("Cattiva"), TEXT("Chikipi") };
    CarnivoreInfo.PredatorSpecies = { TEXT("Grizzbolt"), TEXT("Lyleen"), TEXT("Blazamut") };

    DietDatabase.Add(TEXT("Rushoar"), CarnivoreInfo);
    DietDatabase.Add(TEXT("Direhowl"), CarnivoreInfo);
    DietDatabase.Add(TEXT("Daedream"), CarnivoreInfo);

    // Апекс-хищники: Grizzbolt, Lyleen, Blazamut
    FSpeciesDietInfo ApexInfo;
    ApexInfo.Type = EPalSpeciesType::Apex;
    ApexInfo.BaseAttackPower = 40.0f;
    ApexInfo.BaseHealth = 150.0f;
    ApexInfo.PreySpecies = { TEXT("Rushoar"), TEXT("Direhowl"), TEXT("Daedream"), TEXT("Lamball"), TEXT("Cattiva") };
    ApexInfo.PredatorSpecies = {};

    DietDatabase.Add(TEXT("Grizzbolt"), ApexInfo);
    DietDatabase.Add(TEXT("Lyleen"), ApexInfo);
    DietDatabase.Add(TEXT("Blazamut"), ApexInfo);
}

bool FHuntingSystem::CanHunt(APalCharacter* HunterPal)
{
    if (!HunterPal || !EcosystemManager)
    {
        return false;
    }

    FString SpeciesName = HunterPal->GetCharacterNickname().ToString();
    EPalSpeciesType HunterType = GetSpeciesType(SpeciesName);

    // Только хищники могут охотиться
    return HunterType == EPalSpeciesType::Carnivore || HunterType == EPalSpeciesType::Apex;
}

APalCharacter* FHuntingSystem::FindPreyForHunter(APalCharacter* HunterPal, float SearchRadius)
{
    if (!HunterPal)
    {
        return nullptr;
    }

    return EcosystemManager->FindPreyForHunter(HunterPal, SearchRadius);
}

bool FHuntingSystem::IsPreyFor(APalCharacter* Prey, APalCharacter* Predator)
{
    if (!Prey || !Predator)
    {
        return false;
    }

    FString PreySpecies = Prey->GetCharacterNickname().ToString();
    FString PredatorSpecies = Predator->GetCharacterNickname().ToString();

    if (DietDatabase.Contains(PredatorSpecies))
    {
        FSpeciesDietInfo PredatorDiet = DietDatabase[PredatorSpecies];
        return PredatorDiet.PreySpecies.Contains(PreySpecies);
    }

    return false;
}

EPalSpeciesType FHuntingSystem::GetSpeciesType(const FString& SpeciesName)
{
    return EcosystemManager->GetSpeciesType(SpeciesName);
}

FSpeciesDietInfo FHuntingSystem::GetDietInfo(const FString& SpeciesName)
{
    if (DietDatabase.Contains(SpeciesName))
    {
        return DietDatabase[SpeciesName];
    }

    return FSpeciesDietInfo();
}

float FHuntingSystem::GetHunterDamageMultiplier(APalCharacter* HunterPal)
{
    if (!HunterPal || !EcosystemManager)
    {
        return 1.0f;
    }

    return EcosystemManager->HunterDamageMultiplier;
}

float FHuntingSystem::GetPreyFleeChance(APalCharacter* PreyPal, APalCharacter* PredatorPal)
{
    if (!PreyPal || !PredatorPal)
    {
        return 0.0f;
    }

    // Вероятность бегства зависит от разницы уровней и здоровья
    // (реализация позже)
    return 0.5f;
}

void FHuntingSystem::OnHuntingSuccess(APalCharacter* HunterPal, APalCharacter* PreyPal)
{
    if (!HunterPal || !PreyPal)
    {
        return;
    }

    ApplySatietyBuff(HunterPal);
    LogHuntingEvent(HunterPal, PreyPal, true);
}

void FHuntingSystem::OnHuntingFailure(APalCharacter* HunterPal)
{
    if (!HunterPal)
    {
        return;
    }

    LogHuntingEvent(HunterPal, nullptr, false);
}

void FHuntingSystem::ApplySatietyBuff(APalCharacter* HunterPal, float Duration)
{
    if (!HunterPal)
    {
        return;
    }

    // Восстанавливаем здоровье успешного охотника
    // (реализация позже через систему багов/дебаффов)
    UE_LOG(LogTemp, Warning, TEXT("[Livingworld] Охотник сыт: %s"), *HunterPal->GetCharacterNickname().ToString());
}

void FHuntingSystem::LogHuntingEvent(APalCharacter* Hunter, APalCharacter* Prey, bool bSuccess)
{
    if (!Hunter)
    {
        return;
    }

    FString PreyName = Prey ? Prey->GetCharacterNickname().ToString() : TEXT("Unknown");
    FString Result = bSuccess ? TEXT("SUCCESS") : TEXT("FAILED");

    UE_LOG(LogTemp, Warning, TEXT("[Livingworld] Охота %s: %s -> %s"),
           *Result, *Hunter->GetCharacterNickname().ToString(), *PreyName);
}

FString FHuntingSystem::NormalizeSpeciesName(const FString& SpeciesName)
{
    // Удаляем суффиксы вроде "_Default_C"
    return SpeciesName.Replace(TEXT("_Default_C"), TEXT(""));
}
