# 🚀 Быстрый старт - Palworld Living Ecosystem

## Ты в спешке? Вот самое важное:

---

## 👤 Я — пользователь (хочу играть с модом)

### Установка (5 минут)

1. **Скачайте мод** из Nexus Mods
2. **Распакуйте** в `Palworld/Mods/`
3. **Запустите Palworld** — мод загружается автоматически
4. **Введите в чате** `/ple_stats` — проверьте, что работает

### Первые шаги в игре

```
1. Найдите группу диких палов (например, Lamball)
2. Убейте несколько палов через атаку
3. Убедитесь, что они не бесконечно респавняются
4. Введите /ple_stats
5. Смотрите как популяция изменяется!
```

### Команды

```
/ple_stats           - Показать статистику экосистемы
/ple_watch Lamball   - Следить за Lamball
/ple_event           - Триггерить случайное событие
/ple_population      - Показать популяции всех видов
```

### Настройка

Отредактируйте `Config/EcosystemConfig.json`:

```json
{
  "Population": {
    "MaxHerbivoresPerBiome": 50,  // ↑ больше травоядных = больше еды для хищников
    "MaxCarnivoresPerBiome": 15   // ↑ больше хищников = сложнее для травоядных
  },
  "Hunting": {
    "HuntingProbability": 0.3     // 30% — как часто хищники охотятся
  },
  "Events": {
    "EventTriggerChancePerMinute": 0.05  // 5% в минуту — вероятность события
  }
}
```

**Сохраните и перезагрузите Palworld.**

---

## 👨‍💻 Я — разработчик (хочу модить/расширять мод)

### Компиляция (30 минут в первый раз)

1. **Установите**: Visual Studio 2022 + Unreal Engine 5.4
2. **Перейдите** в папку мода: `E:\SteamLibrary\steamapps\common\Palworld\Mods\Livingworld`
3. **Правой кнопкой на `Livingworld.uproject`** → Generate Visual Studio project files
4. **Откройте `Livingworld.sln`** в Visual Studio
5. **Build → Build Solution** (Ctrl+Shift+B)
6. **Ждите** 5-15 минут

### Первый запуск

```powershell
# Убедитесь, что DLL создан
ls Binaries/Win64/UE4Editor-Livingworld.dll

# Запустите Palworld
# Мод загрузится автоматически
# Проверьте консоль: [Livingworld] Экосистема инициализируется...
```

### Добавление нового компонента (например, PopulationManager)

**1. Создайте заголовок** `Source/Public/PopulationManager.h`:
```cpp
#pragma once
#include "CoreMinimal.h"

class AEcosystemManager;

class LIVINGWORLD_API FPopulationManager
{
public:
    FPopulationManager(AEcosystemManager* InManager);
    void Initialize();
    void UpdatePopulations(float DeltaTime);
    
private:
    AEcosystemManager* EcosystemManager;
};
```

**2. Реализуйте** `Source/Private/PopulationManager.cpp`:
```cpp
#include "PopulationManager.h"
#include "EcosystemManager.h"

FPopulationManager::FPopulationManager(AEcosystemManager* InManager)
    : EcosystemManager(InManager)
{
}

void FPopulationManager::Initialize()
{
    UE_LOG(LogTemp, Warning, TEXT("[Livingworld] PopulationManager initialized."));
}

void FPopulationManager::UpdatePopulations(float DeltaTime)
{
    // Ваша логика здесь
}
```

**3. Добавьте в EcosystemManager.h**:
```cpp
class FPopulationManager;

private:
    FPopulationManager* PopulationManager;
```

**4. Добавьте в EcosystemManager.cpp::InitializeEcosystem()**:
```cpp
PopulationManager = new FPopulationManager(this);
PopulationManager->Initialize();
```

**5. Добавьте в EcosystemManager.cpp::Tick()**:
```cpp
if (PopulationManager)
{
    PopulationManager->UpdatePopulations(DeltaTime);
}
```

**6. Пересоберите**:
```powershell
msbuild Livingworld.sln /p:Configuration=Development /p:Platform=Win64 /t:Rebuild
```

### Быстрая отладка

```cpp
// Логируйте все
UE_LOG(LogTemp, Warning, TEXT("[Livingworld] Debug: %s"), *Message);

// Используйте breakpoints в VS
// Добавьте точку отладки и запустите с F5
```

### Общая структура

```
Source/
├── Public/
│   ├── EcosystemManager.h       ← Главный класс
│   ├── EcosystemTypes.h         ← Структуры
│   ├── HuntingSystem.h
│   ├── AIModifier.h
│   ├── EventSystem.h
│   └── SurvivalSystem.h
├── Private/
│   ├── EcosystemManager.cpp
│   ├── HuntingSystem.cpp
│   ├── AIModifier.cpp
│   ├── EventSystem.cpp
│   └── SurvivalSystem.cpp
└── Livingworld/
    └── Livingworld.cpp          ← Инициализация модуля
```

---

## 🔗 Документы по назначению

| Нужна? | Что сделать | Прочитайте |
|--------|------------|-----------|
| **Установить мод** | Просто поиграть | README.md |
| **Настроить мод** | Измененить параметры | README.md + EcosystemConfig.json |
| **Компилировать мод** | Развивать/модировать | BUILD_INSTRUCTIONS.md |
| **Добавить новую фичу** | Расширить функционал | DEVELOPMENT.md |
| **Использовать API** | Написать код | API_REFERENCE.md |
| **Понять архитектуру** | Узнать как это устроено | PROJECT_STRUCTURE.md |

---

## 🎯 Частые задачи

### Задача: Изменить максимум популяции

**Файл:** `Config/EcosystemConfig.json`
```json
"Population": {
  "MaxHerbivoresPerBiome": 100   // Было 50, теперь 100
}
```
**Перезагрузите игру** — изменения вступят в силу.

---

### Задача: Сделать охоту более частой

**Файл:** `Config/EcosystemConfig.json`
```json
"Hunting": {
  "HuntingProbability": 0.5   // Было 0.3, теперь 0.5 (50% вместо 30%)
}
```

---

### Задача: Добавить новый вид пала в охотников

**Файл:** `Source/Private/HuntingSystem.cpp`

Найдите функцию `PopulateDietDatabase()` и добавьте:
```cpp
// Новый хищник
CarnivoreInfo.PreySpecies.Add(TEXT("NewSpecies"));
DietDatabase[TEXT("NewSpecies")] = ...;
```

Затем **пересоберите** мод.

---

### Задача: Включить/отключить события

**Файл:** `Config/EcosystemConfig.json`
```json
"Events": {
  "EnableRandomEvents": false   // true = включены, false = отключены
}
```

---

## 🆘 Если что-то не работает

### Мод не загружается

**Проверьте:**
1. Папка находится в `Palworld/Mods/Livingworld/` ✓
2. Файл `Livingworld.uplugin` существует ✓
3. `Binaries/Win64/UE4Editor-Livingworld.dll` существует ✓

### Команды не работают

**Проверьте:**
1. Правильно ли введена команда: `/ple_stats` (с слешем)
2. Мод загружен (в консоли должно быть сообщение)

### Экосистема не симулируется

**Проверьте:**
1. `EnableEcosystem` = true в конфиге
2. `DetailedSimulationRadius` > 0
3. Дикие палы находятся в зоне симуляции

---

## 📞 Нужна помощь?

- **Пользователь**: Прочитайте README.md
- **Разработчик**: Прочитайте DEVELOPMENT.md
- **API вопрос**: Прочитайте API_REFERENCE.md
- **Компиляция**: Прочитайте BUILD_INSTRUCTIONS.md
- **Архитектура**: Прочитайте PROJECT_STRUCTURE.md

---

## ⚡ TL;DR (Совсем короткая версия)

### Для игроков
```
1. Скачайте мод
2. Распакуйте в Palworld/Mods/
3. Запустите игру
4. /ple_stats в чате
5. Наблюдайте за экосистемой!
```

### Для разработчиков
```
1. VS 2022 + UE 5.4
2. cd Mods\Livingworld
3. Правой кнопкой на .uproject → Generate VS files
4. Откройте .sln в VS
5. Build → Build Solution
6. Добавьте код в Source/
7. Пересоберите
8. Готово!
```

---

## 🎮 Первые 10 минут

1. **Запустите игру** (3 мин)
2. **Введите `/ple_stats`** (1 мин)
3. **Убейте несколько палов** (2 мин)
4. **Видите изменение популяции?** ✓ Мод работает!
5. **Введите `/ple_event`** чтобы триггерить события (2 мин)
6. **Экспериментируйте!** (5+ мин)

---

**Удачи! Экосистема Palworld теперь живая!** 🌍✨
