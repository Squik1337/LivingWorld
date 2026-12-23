# Palworld Living Ecosystem - Инструкции по компиляции

## 🔧 Требования

### ПО

- **Visual Studio 2022** (с C++ support)
- **Unreal Engine 5.4+** (установлен и зарегистрирован в Epic Games Launcher)
- **Windows SDK** (обычно идет с Visual Studio)
- **Git** (опционально, но рекомендуется)

### Оборудование

- **Процессор**: Intel i5/AMD Ryzen 5 или выше
- **Оперативная память**: 16GB минимум (32GB рекомендуется для UE5)
- **Место на диске**: 50GB минимум (для UE5 + проекта + компиляции)
- **Видеокарта**: Nvidia/AMD с 4GB VRAM

---

## 📋 Пошаговый процесс компиляции

### Шаг 1: Подготовка окружения

1. **Установите Visual Studio 2022** (если еще нет):
   - Скачайте с https://visualstudio.microsoft.com/vs/
   - Выберите "Desktop development with C++"
   - Установите

2. **Установите Unreal Engine 5.4** (если еще нет):
   - Откройте Epic Games Launcher
   - Перейти в "Unreal Engine" → "Library"
   - Нажимите "+" и выберите версию 5.4
   - Нажимите "Install"

3. **Убедитесь, что Palworld установлен**:
   ```
   E:\SteamLibrary\steamapps\common\Palworld\
   ```

---

### Шаг 2: Подготовка проекта мода

1. **Перейдите в папку мода**:
   ```powershell
   cd E:\SteamLibrary\steamapps\common\Palworld\Mods\Livingworld
   ```

2. **Создайте файл `.sln` через Unreal Engine** (если его еще нет):
   
   Способ A - Через Unreal Editor (если у вас есть проект):
   ```
   1. Откройте любой проект Palworld в UE5
   2. Перейти в Settings
   3. Plugins → Поиск "Livingworld"
   4. Если мод видится как плагин, нажимите правой кнопкой → Generate Visual Studio project files
   ```
   
   Способ B - Вручную (рекомендуется):
   ```powershell
   # Убедитесь, что вы в папке Livingworld
   # Создайте пустой файл .uproject
   "E:\SteamLibrary\steamapps\common\Palworld\Mods\Livingworld\Livingworld.uproject"
   ```

3. **Содержимое файла `Livingworld.uproject`** (если создавать вручную):
   ```json
   {
     "FileVersion": 3,
     "EngineAssociation": "5.4",
     "Category": "Modding",
     "Description": "Palworld Living Ecosystem Mod",
     "Modules": [
       {
         "Name": "Livingworld",
         "Type": "Runtime",
         "LoadingPhase": "Default"
       }
     ]
   }
   ```

---

### Шаг 3: Генерация Visual Studio проекта

1. **Правой кнопкой по `Livingworld.uproject`** → Generate Visual Studio project files
   
   Или через командную строку:
   ```powershell
   # Переменная окружения (замените путь на свой):
   $UEPath = "C:\Program Files\Epic Games\UE_5.4\Engine\Build\BatchFiles"

   # Генерируем файлы
   & "$UEPath\GenerateProjectFiles.bat" -projectfiles -project="$PSScriptRoot\Livingworld.uproject" -game -engine
   ```

2. **Проверьте, что создался файл `Livingworld.sln`**

---

### Шаг 4: Компиляция в Visual Studio

1. **Откройте `Livingworld.sln`** в Visual Studio 2022

2. **Выберите конфигурацию**:
   - **Development** (быстрая компиляция, есть отладка)
   - **Shipping** (оптимизированная версия для релиза)

3. **Выберите платформу: `Win64`**

4. **Компилируйте**:
   ```
   Build → Build Solution (Ctrl+Shift+B)
   ```

   Или через командную строку:
   ```powershell
   cd Livingworld
   msbuild Livingworld.sln /p:Configuration=Development /p:Platform=Win64
   ```

5. **Ждите компиляции** (обычно 5-15 минут в зависимости от ПК)

---

### Шаг 5: Проверка компиляции

Если успешно:
```
Build succeeded. 0 warnings, 0 errors
```

Генерируются файлы в:
```
Binaries/Win64/UE4Editor-Livingworld.dll
Binaries/Win64/UE4Editor-Livingworld.lib
```

---

## 🐛 Решение проблем при компиляции

### Проблема: "Cannot find Palworld SDK"

**Решение:**
```powershell
# Убедитесь, что Palworld SDK находится в правильном месте
# Он должен быть автоматически обнаружен в:
# C:\Program Files\Epic Games\UE_5.4\Engine\Plugins\Marketplace\Palworld

# Если его нет, скачайте/установите его вручную
```

---

### Проблема: "MSVCRT.lib not found"

**Решение:**
1. Visual Studio → Tools → Get Tools and Features
2. Modify → Check "Windows 10 SDK" or "Windows 11 SDK"
3. Install

---

### Проблема: "Unreal Engine 5.4 not found"

**Решение:**
```powershell
# Убедитесь, что UE5.4 установлен:
# Epic Games Launcher → Unreal Engine → Library

# Если установлен, но не распознается:
1. Откройте "Project Settings"
2. Выберите "Target Engine Version" → 5.4
3. Regenerate Visual Studio project files
```

---

### Проблема: "Out of memory" при компиляции

**Решение:**
```powershell
# Снизьте параллелизм компиляции:
msbuild Livingworld.sln /p:Configuration=Development /m:2 /p:Platform=Win64
# /m:2 = использовать только 2 ядра процессора вместо всех
```

---

### Проблема: Компиляция зависает

**Решение:**
1. Убедитесь, что достаточно места на диске (минимум 10GB свободного)
2. Закройте другие тяжелые приложения
3. Попробуйте "Clean Solution" перед компиляцией

---

## 🚀 Быстрый старт (для опытных)

```powershell
cd E:\SteamLibrary\steamapps\common\Palworld\Mods\Livingworld

# Генерируем решение
& "C:\Program Files\Epic Games\UE_5.4\Engine\Build\BatchFiles\GenerateProjectFiles.bat" -projectfiles -project="$PWD\Livingworld.uproject" -game -engine

# Компилируем
msbuild Livingworld.sln /p:Configuration=Development /p:Platform=Win64

# Готово!
# Binaries/Win64/UE4Editor-Livingworld.dll создан
```

---

## 📦 После компиляции

### Проверка корректности

1. **Проверьте структуру**:
   ```
   Livingworld/
   ├── Binaries/
   │   └── Win64/
   │       ├── UE4Editor-Livingworld.dll  ✓ (главный файл)
   │       └── UE4Editor-Livingworld.lib  ✓ (для линковки)
   ├── Source/                            ✓
   ├── Config/                            ✓
   └── Livingworld.uplugin               ✓
   ```

2. **Проверьте размер DLL**:
   ```
   UE4Editor-Livingworld.dll должен быть > 100 KB
   ```

3. **Проверьте дату изменения**:
   ```
   Должна совпадать с датой компиляции
   ```

---

## 🎮 Запуск мода в Palworld

1. **Убедитесь, что мод находится в правильном месте**:
   ```
   E:\SteamLibrary\steamapps\common\Palworld\Mods\Livingworld\
   ```

2. **Запустите Palworld** (Steam)

3. **Мод должен загрузиться автоматически** при запуске:
   ```
   Проверьте консоль (если включена отладка):
   [Livingworld] Экосистема инициализируется...
   [Livingworld] Инициализация завершена.
   ```

---

## 🔧 Режимы компиляции

### Development (Разработка)
```
Используйте для разработки и отладки
- Медленнее
- Есть отладочная информация
- Можно использовать breakpoints
```

### Shipping (Релиз)
```
Используйте для публикации
- Быстрее
- Оптимизировано
- Нет отладочной информации
```

### Компилировать конкретный режим
```powershell
# Development
msbuild Livingworld.sln /p:Configuration=Development /p:Platform=Win64

# Shipping
msbuild Livingworld.sln /p:Configuration=Shipping /p:Platform=Win64
```

---

## 📊 Оптимизация компиляции

### Использовать многопоточность
```powershell
# Компилировать быстрее (использовать все ядра)
msbuild Livingworld.sln /m /p:Configuration=Development /p:Platform=Win64
```

### Параллельная компиляция исходников
Добавьте в `Livingworld.Build.cs`:
```cpp
bAllowUATToDecideBuildType = true;
bCompileWithStaticAnalysis = false; // Выключить анализ для скорости
```

---

## 🔄 Пересборка (Rebuild)

Если у вас проблемы с компиляцией:

```powershell
# 1. Удалите промежуточные файлы
rm -Recurse -Force Intermediate/
rm -Recurse -Force Binaries/

# 2. Регенерируйте Visual Studio файлы
& "C:\Program Files\Epic Games\UE_5.4\Engine\Build\BatchFiles\GenerateProjectFiles.bat" -projectfiles -project="$PWD\Livingworld.uproject" -game -engine

# 3. Пересоберите
msbuild Livingworld.sln /p:Configuration=Development /p:Platform=Win64 /t:Rebuild
```

---

## 📝 Логирование компиляции

Если хотите сохранить лог компиляции:

```powershell
msbuild Livingworld.sln /p:Configuration=Development /p:Platform=Win64 > build_log.txt 2>&1

# Просмотрите логи
Get-Content build_log.txt | Select-String "error" -Context 5
```

---

## 🚨 Критические ошибки

### Ошибка: "LNK2019: unresolved external symbol"

**Причина:** Не все файлы скомпилированы

**Решение:**
```
Build → Clean Solution
Build → Build Solution
```

---

### Ошибка: "C1083: Cannot open include file"

**Причина:** Неправильный путь к заголовку

**Решение:**
1. Проверьте `Livingworld.Build.cs` → PublicIncludePaths
2. Убедитесь, что пути правильные

---

### Ошибка: "LINK : fatal error LNK1181: cannot open file 'UE4.lib'"

**Причина:** UE5 SDK не найден

**Решение:**
1. Проверьте версию Unreal Engine (должна быть 5.4)
2. Убедитесь, что файл `.uproject` имеет правильный EngineAssociation

---

## 📚 Полезные команды

```powershell
# Проверить версию VS
msbuild /version

# Посмотреть доступные конфигурации
msbuild Livingworld.sln /? | Select-String "Configuration"

# Компилировать в фоне
Start-Process msbuild -ArgumentList "Livingworld.sln /p:Configuration=Development /p:Platform=Win64" -NoNewWindow

# Компилировать и дождаться завершения
& msbuild Livingworld.sln /p:Configuration=Development /p:Platform=Win64
if ($LASTEXITCODE -eq 0) { 
    Write-Host "✓ Build succeeded!" -ForegroundColor Green 
} else { 
    Write-Host "✗ Build failed!" -ForegroundColor Red 
}
```

---

## ✅ Контрольный список перед компиляцией

- [ ] Visual Studio 2022 установлена
- [ ] Unreal Engine 5.4 установлен
- [ ] Palworld установлен в правильное место
- [ ] `Livingworld.uproject` существует
- [ ] `Source/` папка содержит все файлы
- [ ] `Livingworld.Build.cs` конфигурирован правильно
- [ ] Достаточно свободного места на диске (10GB+)
- [ ] Интернет соединение (для загрузки зависимостей)

---

Удачи в компиляции! 🚀

Если возникнут проблемы, проверьте:
1. README.md - основная документация
2. DEVELOPMENT.md - гайд разработчика
3. API_REFERENCE.md - справочник API
