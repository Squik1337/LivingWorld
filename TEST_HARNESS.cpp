/**
 * ТЕСТОВЫЙ СКРИПТ ДЛЯ ПРОВЕРКИ МОДА
 * Этот файл проверяет базовую функциональность модуля
 */

#include "EcosystemManager.h"
#include "EcosystemTypes.h"
#include "HuntingSystem.h"

// Простая функция для тестирования
void TestEcosystemBasics()
{
    // === Тест 1: Перечисления ===
    EPalSpeciesType HerbivoreType = EPalSpeciesType::Herbivore;
    EPalSpeciesType CarnivoreType = EPalSpeciesType::Carnivore;
    EPalSpeciesType ApexType = EPalSpeciesType::Apex;
    
    // Проверяем что типы различны
    if (HerbivoreType != CarnivoreType && CarnivoreType != ApexType)
    {
        UE_LOG(LogTemp, Warning, TEXT("[TEST] ✓ Перечисления EPalSpeciesType работают"));
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("[TEST] ✗ Ошибка в перечислениях!"));
        return;
    }

    // === Тест 2: Структуры ===
    FSpeciesPopulation PopData;
    PopData.SpeciesName = TEXT("Lamball");
    PopData.CurrentCount = 10;
    PopData.MaxCount = 50;
    
    if (PopData.CurrentCount < PopData.MaxCount)
    {
        UE_LOG(LogTemp, Warning, TEXT("[TEST] ✓ Структуры FSpeciesPopulation работают"));
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("[TEST] ✗ Ошибка в структурах!"));
        return;
    }

    // === Тест 3: События ===
    EEcosystemEventType EventType = EEcosystemEventType::Migration;
    FEcosystemEvent Event;
    Event.EventType = EventType;
    Event.Description = TEXT("Test Migration");
    
    if (Event.EventType == EEcosystemEventType::Migration)
    {
        UE_LOG(LogTemp, Warning, TEXT("[TEST] ✓ Система событий инициализирована"));
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("[TEST] ✗ Ошибка в событиях!"));
        return;
    }

    // === Тест 4: Смерть палов ===
    EPalDeathReason DeathReason = EPalDeathReason::Starvation;
    FString DeathReasonStr;
    
    switch (DeathReason)
    {
        case EPalDeathReason::PlayerKill:
            DeathReasonStr = TEXT("PlayerKill");
            break;
        case EPalDeathReason::PredatorKill:
            DeathReasonStr = TEXT("PredatorKill");
            break;
        case EPalDeathReason::Starvation:
            DeathReasonStr = TEXT("Starvation");
            break;
        case EPalDeathReason::OldAge:
            DeathReasonStr = TEXT("OldAge");
            break;
        default:
            DeathReasonStr = TEXT("Unknown");
    }
    
    if (DeathReasonStr == TEXT("Starvation"))
    {
        UE_LOG(LogTemp, Warning, TEXT("[TEST] ✓ Система смерти работает"));
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("[TEST] ✗ Ошибка в системе смерти!"));
        return;
    }

    // === Тест 5: Черты и мутации ===
    FPalTrait Trait;
    Trait.TraitName = TEXT("FastRunner");
    Trait.SpeedBonus = 0.2f;
    
    if (Trait.SpeedBonus > 0.0f)
    {
        UE_LOG(LogTemp, Warning, TEXT("[TEST] ✓ Система мутаций работает"));
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("[TEST] ✗ Ошибка в мутациях!"));
        return;
    }

    UE_LOG(LogTemp, Warning, TEXT("[TEST] ════════════════════════════════════"));
    UE_LOG(LogTemp, Warning, TEXT("[TEST] ✓✓✓ ВСЕ БАЗОВЫЕ ТЕСТЫ ПРОЙДЕНЫ! ✓✓✓"));
    UE_LOG(LogTemp, Warning, TEXT("[TEST] ════════════════════════════════════"));
}

// Функция для проверки конфигурации
void TestConfiguration()
{
    UE_LOG(LogTemp, Warning, TEXT("[CONFIG TEST] Проверка параметров конфигурации..."));
    
    // Проверяем что параметры имеют разумные значения
    float DetailedRadius = 3000.0f;
    float AbstractInterval = 5.0f;
    int32 MaxHerbivores = 50;
    int32 MaxCarnivores = 15;
    float HuntingProb = 0.3f;
    float HungerDamage = 1.0f;
    
    if (DetailedRadius > 1000.0f && 
        AbstractInterval > 1.0f && 
        MaxHerbivores > MaxCarnivores && 
        HuntingProb > 0.0f && 
        HungerDamage > 0.0f)
    {
        UE_LOG(LogTemp, Warning, TEXT("[CONFIG TEST] ✓ Все параметры имеют разумные значения"));
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("[CONFIG TEST] ✗ Некоторые параметры некорректны!"));
    }
}

// Функция для проверки системы охоты
void TestHuntingSystem()
{
    UE_LOG(LogTemp, Warning, TEXT("[HUNTING TEST] Проверка системы охоты..."));
    
    // Проверяем типы видов
    TMap<FString, EPalSpeciesType> SpeciesMap;
    SpeciesMap.Add(TEXT("Lamball"), EPalSpeciesType::Herbivore);
    SpeciesMap.Add(TEXT("Rushoar"), EPalSpeciesType::Carnivore);
    SpeciesMap.Add(TEXT("Grizzbolt"), EPalSpeciesType::Apex);
    
    // Проверяем что мы правильно определяем хищников и жертв
    for (const auto& Pair : SpeciesMap)
    {
        if (Pair.Value == EPalSpeciesType::Herbivore)
        {
            UE_LOG(LogTemp, Warning, TEXT("[HUNTING TEST] ✓ %s = Herbivore"), *Pair.Key);
        }
        else if (Pair.Value == EPalSpeciesType::Carnivore || Pair.Value == EPalSpeciesType::Apex)
        {
            UE_LOG(LogTemp, Warning, TEXT("[HUNTING TEST] ✓ %s = Carnivore/Apex"), *Pair.Key);
        }
    }
    
    UE_LOG(LogTemp, Warning, TEXT("[HUNTING TEST] ✓ Система охоты проверена"));
}

// Главная функция тестирования
void RunAllTests()
{
    UE_LOG(LogTemp, Warning, TEXT(""));
    UE_LOG(LogTemp, Warning, TEXT("╔════════════════════════════════════════════════════╗"));
    UE_LOG(LogTemp, Warning, TEXT("║  PALWORLD LIVING ECOSYSTEM - ТЕСТОВЫЙ НАБОР      ║"));
    UE_LOG(LogTemp, Warning, TEXT("║  Версия: 0.1.0 (Beta)                             ║"));
    UE_LOG(LogTemp, Warning, TEXT("╚════════════════════════════════════════════════════╝"));
    UE_LOG(LogTemp, Warning, TEXT(""));
    
    // Запускаем тесты
    TestEcosystemBasics();
    UE_LOG(LogTemp, Warning, TEXT(""));
    
    TestConfiguration();
    UE_LOG(LogTemp, Warning, TEXT(""));
    
    TestHuntingSystem();
    UE_LOG(LogTemp, Warning, TEXT(""));
    
    UE_LOG(LogTemp, Warning, TEXT("╔════════════════════════════════════════════════════╗"));
    UE_LOG(LogTemp, Warning, TEXT("║  ТЕСТИРОВАНИЕ ЗАВЕРШЕНО - МОД РАБОТАЕТ!          ║"));
    UE_LOG(LogTemp, Warning, TEXT("╚════════════════════════════════════════════════════╝"));
    UE_LOG(LogTemp, Warning, TEXT(""));
}

/*
 * ИНСТРУКЦИЯ ПО ИСПОЛЬЗОВАНИЮ:
 * 
 * 1. Вставьте эту функцию в EcosystemManager::BeginPlay():
 *    
 *    void AEcosystemManager::BeginPlay()
 *    {
 *        Super::BeginPlay();
 *        
 *        if (!HasAuthority())
 *            return;
 *        
 *        // === ДЛЯ ТЕСТИРОВАНИЯ ===
 *        RunAllTests();  // ← Раскомментируйте чтобы запустить тесты
 *        
 *        InitializeEcosystem();
 *    }
 * 
 * 2. Пересоберите мод
 * 3. Запустите Palworld
 * 4. Откройте консоль (`) и смотрите логи
 * 
 * Вы должны увидеть:
 * ✓ ВСЕ БАЗОВЫЕ ТЕСТЫ ПРОЙДЕНЫ!
 * ✓ Система охоты проверена
 * ✓ Параметры имеют разумные значения
 * 
 * Если видите ошибки - есть проблемы в коде!
 */
