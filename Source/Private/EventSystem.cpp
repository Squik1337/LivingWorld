#include "EventSystem.h"
#include "EcosystemManager.h"
#include "Pal/PalCharacter.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"

FEventSystem::FEventSystem(AEcosystemManager* InManager)
    : EcosystemManager(InManager)
{
}

FEventSystem::~FEventSystem()
{
    ActiveEvents.Empty();
}

void FEventSystem::Initialize()
{
    UE_LOG(LogTemp, Warning, TEXT("[Livingworld] Event System инициализирован."));
}

void FEventSystem::TriggerRandomEvent()
{
    FVector EventLocation = GetRandomLocationNearPlayer();
    int32 EventIndex = FMath::RandRange(0, 5);

    switch (EventIndex)
    {
        case 0:
            GenerateMigration(EventLocation);
            break;
        case 1:
            GenerateTerritorialWar(EventLocation);
            break;
        case 2:
            GenerateAlphaPalAppearance(EventLocation);
            break;
        case 3:
            GenerateEpidemic(EventLocation);
            break;
        case 4:
            GenerateFoodAbundance(EventLocation);
            break;
        case 5:
            GenerateNaturalDisaster(EventLocation);
            break;
    }
}

void FEventSystem::TriggerEvent(EEcosystemEventType EventType, const FVector& Location)
{
    switch (EventType)
    {
        case EEcosystemEventType::Migration:
            GenerateMigration(Location);
            break;
        case EEcosystemEventType::TerritorialWar:
            GenerateTerritorialWar(Location);
            break;
        case EEcosystemEventType::AlphaPalAppearance:
            GenerateAlphaPalAppearance(Location);
            break;
        case EEcosystemEventType::Epidemic:
            GenerateEpidemic(Location);
            break;
        case EEcosystemEventType::FoodAbundance:
            GenerateFoodAbundance(Location);
            break;
        case EEcosystemEventType::NaturalDisaster:
            GenerateNaturalDisaster(Location);
            break;
    }
}

void FEventSystem::UpdateActiveEvents(float DeltaTime)
{
    for (int32 i = ActiveEvents.Num() - 1; i >= 0; --i)
    {
        ActiveEvents[i].Duration -= DeltaTime;
        if (ActiveEvents[i].Duration <= 0.0f)
        {
            UE_LOG(LogTemp, Warning, TEXT("[Livingworld] Событие завершено: %d"), (int32)ActiveEvents[i].EventType);
            ActiveEvents.RemoveAt(i);
        }
    }
}

void FEventSystem::EndEvent(const FEcosystemEvent& Event)
{
    ActiveEvents.Remove(Event);
}

TArray<FEcosystemEvent> FEventSystem::GetActiveEventsInRadius(const FVector& Location, float Radius)
{
    TArray<FEcosystemEvent> Result;

    for (const FEcosystemEvent& Event : ActiveEvents)
    {
        if (FVector::Dist(Location, Event.EventLocation) <= Radius)
        {
            Result.Add(Event);
        }
    }

    return Result;
}

bool FEventSystem::IsEventActive(EEcosystemEventType EventType)
{
    for (const FEcosystemEvent& Event : ActiveEvents)
    {
        if (Event.EventType == EventType)
        {
            return true;
        }
    }

    return false;
}

void FEventSystem::GenerateMigration(const FVector& Location)
{
    FEcosystemEvent MigrationEvent;
    MigrationEvent.EventType = EEcosystemEventType::Migration;
    MigrationEvent.EventLocation = Location;
    MigrationEvent.EventRadius = 1500.0f;
    MigrationEvent.AffectedSpecies = GetRandomSpecies();
    MigrationEvent.Intensity = FMath::FRand() * 0.5f + 0.5f; // 0.5 - 1.0
    MigrationEvent.Duration = 120.0f;
    MigrationEvent.Description = FString::Printf(TEXT("Миграция %s в районе!"), *MigrationEvent.AffectedSpecies);

    ActiveEvents.Add(MigrationEvent);
    UE_LOG(LogTemp, Warning, TEXT("[Livingworld] СОБЫТИЕ: %s"), *MigrationEvent.Description);
}

void FEventSystem::GenerateTerritorialWar(const FVector& Location)
{
    FEcosystemEvent WarEvent;
    WarEvent.EventType = EEcosystemEventType::TerritorialWar;
    WarEvent.EventLocation = Location;
    WarEvent.EventRadius = 2000.0f;
    WarEvent.AffectedSpecies = GetRandomSpecies();
    WarEvent.Intensity = 0.8f;
    WarEvent.Duration = 90.0f;
    WarEvent.Description = FString::Printf(TEXT("Территориальная война %s!", *WarEvent.AffectedSpecies));

    ActiveEvents.Add(WarEvent);
    UE_LOG(LogTemp, Warning, TEXT("[Livingworld] СОБЫТИЕ: %s"), *WarEvent.Description);
}

void FEventSystem::GenerateAlphaPalAppearance(const FVector& Location)
{
    FEcosystemEvent AlphaEvent;
    AlphaEvent.EventType = EEcosystemEventType::AlphaPalAppearance;
    AlphaEvent.EventLocation = Location;
    AlphaEvent.EventRadius = 1000.0f;
    AlphaEvent.AffectedSpecies = TEXT("Alpha Grizzbolt");
    AlphaEvent.Intensity = 1.0f;
    AlphaEvent.Duration = 300.0f;
    AlphaEvent.Description = TEXT("Появился мощный Альфа-пал!");

    ActiveEvents.Add(AlphaEvent);
    UE_LOG(LogTemp, Warning, TEXT("[Livingworld] СОБЫТИЕ: %s"), *AlphaEvent.Description);
}

void FEventSystem::GenerateEpidemic(const FVector& Location)
{
    FEcosystemEvent EpidemicEvent;
    EpidemicEvent.EventType = EEcosystemEventType::Epidemic;
    EpidemicEvent.EventLocation = Location;
    EpidemicEvent.EventRadius = 1500.0f;
    EpidemicEvent.AffectedSpecies = GetRandomSpecies();
    EpidemicEvent.Intensity = FMath::FRand() * 0.3f + 0.4f; // 0.4 - 0.7
    EpidemicEvent.Duration = 180.0f;
    EpidemicEvent.Description = FString::Printf(TEXT("Эпидемия среди %s!", *EpidemicEvent.AffectedSpecies));

    ActiveEvents.Add(EpidemicEvent);
    UE_LOG(LogTemp, Warning, TEXT("[Livingworld] СОБЫТИЕ: %s"), *EpidemicEvent.Description);
}

void FEventSystem::GenerateFoodAbundance(const FVector& Location)
{
    FEcosystemEvent FoodEvent;
    FoodEvent.EventType = EEcosystemEventType::FoodAbundance;
    FoodEvent.EventLocation = Location;
    FoodEvent.EventRadius = 2000.0f;
    FoodEvent.AffectedSpecies = TEXT("All");
    FoodEvent.Intensity = 0.9f;
    FoodEvent.Duration = 240.0f;
    FoodEvent.Description = TEXT("Изобилие еды! Палы резко размножаются!");

    ActiveEvents.Add(FoodEvent);
    UE_LOG(LogTemp, Warning, TEXT("[Livingworld] СОБЫТИЕ: %s"), *FoodEvent.Description);
}

void FEventSystem::GenerateNaturalDisaster(const FVector& Location)
{
    FEcosystemEvent DisasterEvent;
    DisasterEvent.EventType = EEcosystemEventType::NaturalDisaster;
    DisasterEvent.EventLocation = Location;
    DisasterEvent.EventRadius = 1500.0f;
    DisasterEvent.AffectedSpecies = TEXT("All");
    DisasterEvent.Intensity = 0.7f;
    DisasterEvent.Duration = 60.0f;
    DisasterEvent.Description = TEXT("Стихийное бедствие! Палы массово мигрируют!");

    ActiveEvents.Add(DisasterEvent);
    UE_LOG(LogTemp, Warning, TEXT("[Livingworld] СОБЫТИЕ: %s"), *DisasterEvent.Description);
}

FString FEventSystem::GetRandomSpecies()
{
    TArray<FString> SpeciesList = {
        TEXT("Lamball"),
        TEXT("Cattiva"),
        TEXT("Chikipi"),
        TEXT("Rushoar"),
        TEXT("Direhowl"),
        TEXT("Daedream"),
        TEXT("Grizzbolt")
    };

    return SpeciesList[FMath::RandRange(0, SpeciesList.Num() - 1)];
}

FVector FEventSystem::GetRandomLocationNearPlayer()
{
    if (!EcosystemManager)
    {
        return FVector::ZeroVector;
    }

    APlayerController* PlayerController = EcosystemManager->GetWorld()->GetFirstPlayerController();
    if (!PlayerController || !PlayerController->GetPawn())
    {
        return FVector::ZeroVector;
    }

    FVector PlayerLocation = PlayerController->GetPawn()->GetActorLocation();
    FVector RandomOffset(
        FMath::FRandRange(-2000.0f, 2000.0f),
        FMath::FRandRange(-2000.0f, 2000.0f),
        0.0f
    );

    return PlayerLocation + RandomOffset;
}
