#include "SurvivalSystem.h"
#include "EcosystemManager.h"
#include "Pal/PalCharacter.h"

FSurvivalSystem::FSurvivalSystem(AEcosystemManager* InManager)
    : EcosystemManager(InManager)
{
}

FSurvivalSystem::~FSurvivalSystem()
{
    WildPalStates.Clear();
}

void FSurvivalSystem::Initialize()
{
    UE_LOG(LogTemp, Warning, TEXT("[Livingworld] Survival System инициализирована."));
}

void FSurvivalSystem::UpdateWildPalSurvival(APalCharacter* Pal, float DeltaTime)
{
    if (!Pal || !EcosystemManager)
    {
        return;
    }

    // Регистрируем пала если еще не зарегистрирован
    if (!WildPalStates.Contains(Pal))
    {
        FWildPalInfo NewPalInfo;
        NewPalInfo.PalReference = Pal;
        NewPalInfo.SpeciesName = Pal->GetCharacterNickname().ToString();
        NewPalInfo.CurrentHealth = Pal->GetMaxHp();
        WildPalStates.Add(Pal, NewPalInfo);
    }

    // Обновляем различные аспекты выживания
    UpdateHunger(Pal, DeltaTime);
    UpdateAge(Pal, DeltaTime);
    UpdateHealth(Pal, DeltaTime);
}

void FSurvivalSystem::UpdateHunger(APalCharacter* Pal, float DeltaTime)
{
    if (!Pal || !WildPalStates.Contains(Pal))
    {
        return;
    }

    FWildPalInfo& PalInfo = WildPalStates[Pal];

    // Увеличиваем голод со временем
    // Травоядные голодают быстрее
    float HungerRate = EcosystemManager->IsHerbivore(PalInfo.SpeciesName) ? 0.3f : 0.2f;
    PalInfo.Hunger += HungerRate * DeltaTime;

    // Если пал ищет еду, снижаем голод
    if (CanFindFood(Pal))
    {
        PalInfo.Hunger -= 0.2f * DeltaTime;
        PalInfo.Hunger = FMath::Clamp(PalInfo.Hunger, 0.0f, 100.0f);
    }

    // Если голод слишком высокий, наносим урон
    if (PalInfo.Hunger > 80.0f)
    {
        float DamageAmount = EcosystemManager->HungerDamagePerSecond * DeltaTime;
        Pal->TakeDamage(DamageAmount);
        PalInfo.CurrentHealth -= DamageAmount;

        if (PalInfo.CurrentHealth <= 0.0f)
        {
            // Пал умер от голода
            Pal->Die(nullptr);
            EcosystemManager->OnWildPalDeath(Pal, nullptr);
            WildPalStates.Remove(Pal);

            UE_LOG(LogTemp, Warning, TEXT("[Livingworld] %s умер от голода."), *PalInfo.SpeciesName);
        }
    }
}

void FSurvivalSystem::UpdateAge(APalCharacter* Pal, float DeltaTime)
{
    if (!Pal || !WildPalStates.Contains(Pal))
    {
        return;
    }

    FWildPalInfo& PalInfo = WildPalStates[Pal];

    // Увеличиваем возраст
    PalInfo.Age += DeltaTime;

    // Если пал достиг максимального возраста
    if (PalInfo.Age > EcosystemManager->MaxWildPalAge)
    {
        // Наносим урон от старости
        float OldAgeDamage = 10.0f * EcosystemManager->OldAgeDamageMultiplier * DeltaTime;
        Pal->TakeDamage(OldAgeDamage);
        PalInfo.CurrentHealth -= OldAgeDamage;

        if (PalInfo.CurrentHealth <= 0.0f)
        {
            // Пал умер от старости
            Pal->Die(nullptr);
            EcosystemManager->OnWildPalDeath(Pal, nullptr);
            WildPalStates.Remove(Pal);

            UE_LOG(LogTemp, Warning, TEXT("[Livingworld] %s умер от старости (возраст: %.1f сек)."),
                   *PalInfo.SpeciesName, PalInfo.Age);
        }
    }
}

void FSurvivalSystem::UpdateHealth(APalCharacter* Pal, float DeltaTime)
{
    if (!Pal || !WildPalStates.Contains(Pal))
    {
        return;
    }

    FWildPalInfo& PalInfo = WildPalStates[Pal];

    // Пал восстанавливает небольшое количество HP со временем (если не стрессирован)
    if (!PalInfo.bIsHunting && !PalInfo.bIsFleeing)
    {
        float RegenAmount = 5.0f * DeltaTime; // 5 HP в секунду
        PalInfo.CurrentHealth = FMath::Min(PalInfo.CurrentHealth + RegenAmount, Pal->GetMaxHp());
    }
}

bool FSurvivalSystem::IsStarving(APalCharacter* Pal)
{
    if (!Pal || !WildPalStates.Contains(Pal))
    {
        return false;
    }

    return WildPalStates[Pal].Hunger > 75.0f;
}

bool FSurvivalSystem::IsOld(APalCharacter* Pal)
{
    if (!Pal || !WildPalStates.Contains(Pal))
    {
        return false;
    }

    return WildPalStates[Pal].Age > EcosystemManager->MaxWildPalAge * 0.9f; // 90% от макс возраста
}

float FSurvivalSystem::GetHungerLevel(APalCharacter* Pal)
{
    if (!Pal || !WildPalStates.Contains(Pal))
    {
        return 0.0f;
    }

    return WildPalStates[Pal].Hunger;
}

float FSurvivalSystem::GetCurrentAge(APalCharacter* Pal)
{
    if (!Pal || !WildPalStates.Contains(Pal))
    {
        return 0.0f;
    }

    return WildPalStates[Pal].Age;
}

void FSurvivalSystem::OnFoodEaten(APalCharacter* Pal, float NutritionValue)
{
    if (!Pal || !WildPalStates.Contains(Pal))
    {
        return;
    }

    FWildPalInfo& PalInfo = WildPalStates[Pal];

    // Едим, голод уменьшается
    PalInfo.Hunger -= NutritionValue;
    PalInfo.Hunger = FMath::Clamp(PalInfo.Hunger, 0.0f, 100.0f);

    // Восстанавливаем здоровье
    float HealthRestore = NutritionValue * 2.0f; // 2 HP за каждый пункт питания
    PalInfo.CurrentHealth = FMath::Min(PalInfo.CurrentHealth + HealthRestore, Pal->GetMaxHp());

    UE_LOG(LogTemp, Verbose, TEXT("[Livingworld] %s поел. Голод: %.1f%%"),
           *PalInfo.SpeciesName, PalInfo.Hunger);
}

void FSurvivalSystem::OnPredatorAttacked(APalCharacter* PreyPal, float DamageAmount)
{
    if (!PreyPal || !WildPalStates.Contains(PreyPal))
    {
        return;
    }

    FWildPalInfo& PalInfo = WildPalStates[PreyPal];
    PalInfo.CurrentHealth -= DamageAmount;
    PalInfo.bIsFleeing = true;

    // Если здоровье упало ниже определенного порога, паника
    if (PalInfo.CurrentHealth < Pal->GetMaxHp() * 0.3f)
    {
        UE_LOG(LogTemp, Verbose, TEXT("[Livingworld] %s в панике! Здоровье: %.1f%%"),
               *PalInfo.SpeciesName, (PalInfo.CurrentHealth / PreyPal->GetMaxHp()) * 100.0f);
    }
}

void FSurvivalSystem::OnEpidemicAffected(APalCharacter* Pal, float Intensity)
{
    if (!Pal || !WildPalStates.Contains(Pal))
    {
        return;
    }

    FWildPalInfo& PalInfo = WildPalStates[Pal];

    // Болезнь наносит урон
    float EpidemicDamage = Pal->GetMaxHp() * Intensity * 0.1f; // 10% урона от макс HP * интенсивность
    Pal->TakeDamage(EpidemicDamage);
    PalInfo.CurrentHealth -= EpidemicDamage;

    UE_LOG(LogTemp, Warning, TEXT("[Livingworld] %s заболел! Урон: %.1f"),
           *PalInfo.SpeciesName, EpidemicDamage);
}

void FSurvivalSystem::ApplyRestBuff(APalCharacter* Pal)
{
    if (!Pal || !WildPalStates.Contains(Pal))
    {
        return;
    }

    FWildPalInfo& PalInfo = WildPalStates[Pal];
    PalInfo.bIsHunting = false;
    PalInfo.bIsFleeing = false;

    // Быстрое восстановление здоровья при отдыхе
    PalInfo.CurrentHealth = Pal->GetMaxHp();
}

void FSurvivalSystem::ApplySatietyBuff(APalCharacter* Pal)
{
    if (!Pal || !WildPalStates.Contains(Pal))
    {
        return;
    }

    FWildPalInfo& PalInfo = WildPalStates[Pal];

    // После успешной охоты пал полностью сыт
    PalInfo.Hunger = 0.0f;

    // И восстанавливает здоровье
    float HealthRestore = Pal->GetMaxHp() * 0.3f; // 30% от макс HP
    PalInfo.CurrentHealth = FMath::Min(PalInfo.CurrentHealth + HealthRestore, Pal->GetMaxHp());
}

bool FSurvivalSystem::CanFindFood(APalCharacter* Pal)
{
    if (!Pal)
    {
        return false;
    }

    FVector FoodLocation = FindNearestFoodSource(Pal, 1000.0f);
    return FoodLocation != FVector::ZeroVector;
}

FVector FSurvivalSystem::FindNearestFoodSource(APalCharacter* Pal, float SearchRadius)
{
    // Упрощенная реализация (позже будет проверка узлов еды)
    // Пока возвращаем ZeroVector, что означает "еда не найдена"

    return FVector::ZeroVector;
}
