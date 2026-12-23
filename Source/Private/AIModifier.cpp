#include "AIModifier.h"
#include "EcosystemManager.h"
#include "HuntingSystem.h"
#include "Pal/PalCharacter.h"
#include "AIController.h"
#include "BehaviorTree/BehaviorTree.h"
#include "BehaviorTree/BlackboardComponent.h"

FAIModifier::FAIModifier(AEcosystemManager* InManager, FHuntingSystem* InHuntingSystem)
    : EcosystemManager(InManager), HuntingSystem(InHuntingSystem)
{
}

FAIModifier::~FAIModifier()
{
    HuntTargetCache.Clear();
    LastHuntTargetUpdateTime.Clear();
}

void FAIModifier::Initialize()
{
    UE_LOG(LogTemp, Warning, TEXT("[Livingworld] AI Modifier инициализирован."));
}

void FAIModifier::ModifyAIForHunting(APalCharacter* HunterPal)
{
    if (!HunterPal || !HuntingSystem)
    {
        return;
    }

    // Проверяем, может ли этот пал охотиться
    if (!HuntingSystem->CanHunt(HunterPal))
    {
        return;
    }

    // Ищем добычу
    float SearchRadius = HuntingSystem->GetDietInfo(HunterPal->GetCharacterNickname().ToString()).HunterSearchRadius;
    APalCharacter* Prey = HuntingSystem->FindPreyForHunter(HunterPal, SearchRadius);

    if (Prey)
    {
        // Кэшируем цель
        HuntTargetCache.Add(HunterPal, Prey);
        LastHuntTargetUpdateTime.Add(HunterPal, GetWorld()->GetTimeSeconds());

        // Модифицируем Blackboard для AI
        AAIController* AIController = Cast<AAIController>(HunterPal->GetController());
        if (AIController && AIController->GetBlackboardComponent())
        {
            AIController->GetBlackboardComponent()->SetValueAsObject(TEXT("HuntTarget"), Prey);
            AIController->GetBlackboardComponent()->SetValueAsBool(TEXT("IsHunting"), true);
        }

        UE_LOG(LogTemp, Verbose, TEXT("[Livingworld] %s начал охотиться на %s"),
               *HunterPal->GetCharacterNickname().ToString(),
               *Prey->GetCharacterNickname().ToString());
    }
}

void FAIModifier::ModifyAIForFleeing(APalCharacter* PreyPal)
{
    if (!PreyPal)
    {
        return;
    }

    // Поиск ближайшей угрозы (хищника)
    FVector PreyLocation = PreyPal->GetActorLocation();
    APalCharacter* NearestThreat = nullptr;
    float NearestDistance = 2000.0f;

    // Поиск в окружении
    TArray<FOverlapResult> OverlapResults;
    FCollisionQueryParams QueryParams;
    QueryParams.AddIgnoredActor(PreyPal);

    FCollisionShape SphereShape;
    SphereShape.SetSphere(2000.0f);

    if (PreyPal->GetWorld()->OverlapMultiByChannel(OverlapResults, PreyLocation, FQuat::Identity, ECC_Pawn, SphereShape, QueryParams))
    {
        for (const FOverlapResult& Result : OverlapResults)
        {
            APalCharacter* PotentialThreat = Cast<APalCharacter>(Result.GetActor());
            if (!PotentialThreat)
            {
                continue;
            }

            // Проверяем, является ли это хищником для нашей жертвы
            if (!HuntingSystem->IsPreyFor(PreyPal, PotentialThreat))
            {
                continue;
            }

            float Distance = FVector::Dist(PreyLocation, PotentialThreat->GetActorLocation());
            if (Distance < NearestDistance)
            {
                NearestThreat = PotentialThreat;
                NearestDistance = Distance;
            }
        }
    }

    if (NearestThreat)
    {
        // Кэшируем угрозу
        HuntTargetCache.Add(PreyPal, NearestThreat); // Используем как "текущая угроза"

        // Модифицируем Blackboard для бегства
        AAIController* AIController = Cast<AAIController>(PreyPal->GetController());
        if (AIController && AIController->GetBlackboardComponent())
        {
            AIController->GetBlackboardComponent()->SetValueAsObject(TEXT("CurrentThreat"), NearestThreat);
            AIController->GetBlackboardComponent()->SetValueAsBool(TEXT("ShouldFlee"), true);

            // Вычисляем точку для бегства (противоположно хищнику)
            FVector FleeDirection = (PreyLocation - NearestThreat->GetActorLocation()).GetSafeNormal();
            FVector FleeTarget = PreyLocation + FleeDirection * 1500.0f;
            AIController->GetBlackboardComponent()->SetValueAsVector(TEXT("FleeTarget"), FleeTarget);
        }

        UE_LOG(LogTemp, Verbose, TEXT("[Livingworld] %s бежит от %s"),
               *PreyPal->GetCharacterNickname().ToString(),
               *NearestThreat->GetCharacterNickname().ToString());
    }
}

void FAIModifier::ModifyAIForForaging(APalCharacter* HerbivPal)
{
    if (!HerbivPal)
    {
        return;
    }

    // Поиск еды в окружении
    // (реализация позже - поиск узлов еды, растительности и т.д.)

    AAIController* AIController = Cast<AAIController>(HerbivPal->GetController());
    if (AIController && AIController->GetBlackboardComponent())
    {
        AIController->GetBlackboardComponent()->SetValueAsBool(TEXT("ShouldForage"), true);
    }
}

bool FAIModifier::ShouldStartHunting(APalCharacter* HunterPal)
{
    if (!HunterPal || !EcosystemManager)
    {
        return false;
    }

    return EcosystemManager->ShouldHunt(HunterPal);
}

bool FAIModifier::ShouldFlee(APalCharacter* PreyPal)
{
    if (!PreyPal)
    {
        return false;
    }

    // Проверяем наличие угрозы в кэше
    return HuntTargetCache.Contains(PreyPal);
}

APalCharacter* FAIModifier::GetCurrentHuntTarget(APalCharacter* HunterPal)
{
    if (!HunterPal || !HuntTargetCache.Contains(HunterPal))
    {
        return nullptr;
    }

    return HuntTargetCache[HunterPal];
}

APalCharacter* FAIModifier::GetCurrentThreat(APalCharacter* PreyPal)
{
    if (!PreyPal)
    {
        return nullptr;
    }

    return GetCurrentHuntTarget(PreyPal); // В нашей системе используем одинаковый кэш
}

void FAIModifier::HookBehaviorTree(APalCharacter* Pal)
{
    if (!Pal)
    {
        return;
    }

    CreateBehaviorTreeModifications(Pal);
}

void FAIModifier::UnhookBehaviorTree(APalCharacter* Pal)
{
    if (!Pal)
    {
        return;
    }

    HuntTargetCache.Remove(Pal);
    LastHuntTargetUpdateTime.Remove(Pal);
}

void FAIModifier::UpdateAICacheForPal(APalCharacter* Pal)
{
    if (!Pal)
    {
        return;
    }

    // Переинициализируем кэш для пала (на случай если он устарел)
    float CurrentTime = GetWorld()->GetTimeSeconds();
    if (LastHuntTargetUpdateTime.Contains(Pal))
    {
        float LastUpdate = LastHuntTargetUpdateTime[Pal];
        if (CurrentTime - LastUpdate > 5.0f) // Обновляем каждые 5 секунд
        {
            HuntTargetCache.Remove(Pal);
            LastHuntTargetUpdateTime.Remove(Pal);
        }
    }
}

void FAIModifier::CreateBehaviorTreeModifications(APalCharacter* Pal)
{
    if (!Pal)
    {
        return;
    }

    AAIController* AIController = Cast<AAIController>(Pal->GetController());
    if (!AIController || !AIController->GetBlackboardComponent())
    {
        return;
    }

    // Инициализируем Blackboard ключи для охоты и бегства
    AIController->GetBlackboardComponent()->InitializeKey(FName(TEXT("HuntTarget")), UObject::StaticClass());
    AIController->GetBlackboardComponent()->InitializeKey(FName(TEXT("IsHunting")), UBoolProperty::StaticClass());
    AIController->GetBlackboardComponent()->InitializeKey(FName(TEXT("CurrentThreat")), UObject::StaticClass());
    AIController->GetBlackboardComponent()->InitializeKey(FName(TEXT("ShouldFlee")), UBoolProperty::StaticClass());
    AIController->GetBlackboardComponent()->InitializeKey(FName(TEXT("FleeTarget")), UVector::StaticClass());
    AIController->GetBlackboardComponent()->InitializeKey(FName(TEXT("ShouldForage")), UBoolProperty::StaticClass());

    UE_LOG(LogTemp, Verbose, TEXT("[Livingworld] Behavior Tree модифицирован для: %s"), *Pal->GetCharacterNickname().ToString());
}

void FAIModifier::InjectHuntingBehavior(APalCharacter* HunterPal)
{
    if (!HunterPal)
    {
        return;
    }

    // Это будет использовано для внедрения задач охоты в BT
    // (реализация через hooking в Behavior Tree тиск)
}
