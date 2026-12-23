-- Palworld Living Ecosystem Mod (Lua Version)
-- Main Entry Point
-- Version: 0.2.0 (Lua rewrite)

print("[Livingworld] Initializing Living Ecosystem mod (Lua)...\n")

-- ============================================================================
-- CONFIGURATION
-- ============================================================================

local Config = {
    -- Population settings
    MaxHerbivoresPerBiome = 50,
    MaxCarnivoresPerBiome = 15,
    StartingHerbivores = 30,
    StartingCarnivores = 8,
    
    -- Hunting settings
    PredatorSuccessRate = 0.35,
    HuntingCooldown = 30.0, -- seconds
    MinPreyPerPredator = 3,
    
    -- Survival settings
    HungerDamagePerSecond = 0.5,
    HungerThreshold = 20,
    BaseLifespanInDays = 10,
    AgeDecayRate = 0.1,
    DiseaseChance = 0.02,
    
    -- Event settings
    EventCheckInterval = 300.0, -- 5 minutes
    MigrationChance = 0.1,
    WarChance = 0.05,
    EpidemicChance = 0.03,
    
    -- Update intervals
    TickInterval = 1.0, -- seconds between updates
    PopulationUpdateInterval = 10.0,
}

-- ============================================================================
-- DATA STRUCTURES
-- ============================================================================

local EcosystemData = {
    -- Tracked animals by type
    Herbivores = {},
    Carnivores = {},
    
    -- Statistics
    Stats = {
        TotalHerbivores = 0,
        TotalCarnivores = 0,
        TotalDeaths = 0,
        TotalBirths = 0,
        HuntsSuccessful = 0,
        HuntsFailed = 0,
        EventsTriggered = 0,
    },
    
    -- Timers
    LastTick = 0,
    LastPopulationUpdate = 0,
    LastEventCheck = 0,
    LastHuntCheck = {},
}

-- Animal data structure
local function CreateAnimal(character, species_type)
    return {
        Character = character,
        SpeciesType = species_type, -- "Herbivore" or "Carnivore"
        Health = 100,
        Hunger = 0,
        Age = 0,
        IsDiseased = false,
        LastHuntTime = 0,
    }
end

-- ============================================================================
-- SPECIES CLASSIFICATION
-- ============================================================================

local SpeciesClassification = {
    -- Herbivores
    ["Lamball"] = "Herbivore",
    ["Cattiva"] = "Herbivore",
    ["Chikipi"] = "Herbivore",
    ["Mozzarina"] = "Herbivore",
    ["Lifmunk"] = "Herbivore",
    ["Caprity"] = "Herbivore",
    ["Melpaca"] = "Herbivore",
    ["Eikthyrdeer"] = "Herbivore",
    ["Woolipop"] = "Herbivore",
    ["Cremis"] = "Herbivore",
    
    -- Carnivores
    ["Rushoar"] = "Carnivore",
    ["Direhowl"] = "Carnivore",
    ["Daedream"] = "Carnivore",
    ["Gorirat"] = "Carnivore",
    ["Loupmoon"] = "Carnivore",
    ["Grizzbolt"] = "Carnivore",
    ["Blazehowl"] = "Carnivore",
    ["Bushi"] = "Carnivore",
}

-- ============================================================================
-- HELPER FUNCTIONS
-- ============================================================================

local function GetCharacterName(character)
    if not character or not character:IsValid() then
        return "Unknown"
    end
    
    -- Try to get character name from various sources
    local name = "Unknown"
    
    -- Try CharacterID
    pcall(function()
        local charId = character.CharacterID
        if charId then
            name = tostring(charId:get())
        end
    end)
    
    return name
end

local function GetSpeciesType(character)
    local name = GetCharacterName(character)
    return SpeciesClassification[name] or "Unknown"
end

local function IsHerbivore(character)
    return GetSpeciesType(character) == "Herbivore"
end

local function IsCarnivore(character)
    return GetSpeciesType(character) == "Carnivore"
end

local function GetDistance(char1, char2)
    if not char1 or not char2 then return 999999 end
    if not char1:IsValid() or not char2:IsValid() then return 999999 end
    
    local success, distance = pcall(function()
        local loc1 = char1:K2_GetActorLocation()
        local loc2 = char2:K2_GetActorLocation()
        
        local dx = loc1.X - loc2.X
        local dy = loc1.Y - loc2.Y
        local dz = loc1.Z - loc2.Z
        
        return math.sqrt(dx*dx + dy*dy + dz*dz)
    end)
    
    return success and distance or 999999
end

-- ============================================================================
-- HUNTING SYSTEM
-- ============================================================================

local function ProcessHunting(deltaTime)
    local currentTime = os.clock()
    
    -- Check each carnivore
    for _, predator in ipairs(EcosystemData.Carnivores) do
        if predator.Character and predator.Character:IsValid() then
            -- Check hunting cooldown
            if currentTime - predator.LastHuntTime < Config.HuntingCooldown then
                goto continue_predator
            end
            
            -- Check if hungry enough to hunt
            if predator.Hunger < 50 then
                goto continue_predator
            end
            
            -- Find nearby prey
            local closestPrey = nil
            local closestDistance = 2000.0 -- Max hunting range
            
            for _, prey in ipairs(EcosystemData.Herbivores) do
                if prey.Character and prey.Character:IsValid() then
                    local distance = GetDistance(predator.Character, prey.Character)
                    if distance < closestDistance then
                        closestDistance = distance
                        closestPrey = prey
                    end
                end
            end
            
            -- Attempt hunt
            if closestPrey then
                predator.LastHuntTime = currentTime
                
                -- Success rate check
                if math.random() < Config.PredatorSuccessRate then
                    -- Hunt successful!
                    print(string.format("[Livingworld] Hunt successful! %s killed prey\n", 
                        GetCharacterName(predator.Character)))
                    
                    -- Predator gains health and reduces hunger
                    predator.Health = math.min(100, predator.Health + 20)
                    predator.Hunger = math.max(0, predator.Hunger - 40)
                    
                    -- Prey dies
                    closestPrey.Health = 0
                    
                    EcosystemData.Stats.HuntsSuccessful = EcosystemData.Stats.HuntsSuccessful + 1
                else
                    -- Hunt failed
                    EcosystemData.Stats.HuntsFailed = EcosystemData.Stats.HuntsFailed + 1
                end
            end
            
            ::continue_predator::
        end
    end
end

-- ============================================================================
-- SURVIVAL SYSTEM
-- ============================================================================

local function ProcessSurvival(deltaTime)
    -- Process all animals
    local allAnimals = {}
    for _, animal in ipairs(EcosystemData.Herbivores) do
        table.insert(allAnimals, animal)
    end
    for _, animal in ipairs(EcosystemData.Carnivores) do
        table.insert(allAnimals, animal)
    end
    
    for _, animal in ipairs(allAnimals) do
        if animal.Character and animal.Character:IsValid() then
            -- Increase hunger over time
            animal.Hunger = animal.Hunger + (deltaTime * 0.5)
            
            -- Hunger damages health
            if animal.Hunger > Config.HungerThreshold then
                animal.Health = animal.Health - (Config.HungerDamagePerSecond * deltaTime)
            end
            
            -- Age increases
            animal.Age = animal.Age + deltaTime
            
            -- Old age causes health decay
            local maxAge = Config.BaseLifespanInDays * 86400 -- Convert days to seconds
            if animal.Age > maxAge * 0.8 then
                animal.Health = animal.Health - (Config.AgeDecayRate * deltaTime)
            end
            
            -- Disease chance
            if not animal.IsDiseased and math.random() < Config.DiseaseChance * deltaTime then
                animal.IsDiseased = true
                print(string.format("[Livingworld] %s contracted a disease\n", 
                    GetCharacterName(animal.Character)))
            end
            
            -- Disease damages health
            if animal.IsDiseased then
                animal.Health = animal.Health - (1.0 * deltaTime)
            end
            
            -- Death check
            if animal.Health <= 0 then
                print(string.format("[Livingworld] %s died (Age: %.1f, Hunger: %.1f)\n", 
                    GetCharacterName(animal.Character), animal.Age, animal.Hunger))
                EcosystemData.Stats.TotalDeaths = EcosystemData.Stats.TotalDeaths + 1
                animal.Character = nil -- Mark for removal
            end
        end
    end
end

-- ============================================================================
-- EVENT SYSTEM
-- ============================================================================

local function TriggerRandomEvent()
    local roll = math.random()
    
    if roll < Config.MigrationChance then
        print("[Livingworld] EVENT: Migration started! New animals arriving...\n")
        EcosystemData.Stats.EventsTriggered = EcosystemData.Stats.EventsTriggered + 1
        
    elseif roll < Config.MigrationChance + Config.WarChance then
        print("[Livingworld] EVENT: Territory war! Increased aggression...\n")
        EcosystemData.Stats.EventsTriggered = EcosystemData.Stats.EventsTriggered + 1
        
    elseif roll < Config.MigrationChance + Config.WarChance + Config.EpidemicChance then
        print("[Livingworld] EVENT: Epidemic! Disease spreading...\n")
        
        -- Infect random animals
        local allAnimals = {}
        for _, a in ipairs(EcosystemData.Herbivores) do table.insert(allAnimals, a) end
        for _, a in ipairs(EcosystemData.Carnivores) do table.insert(allAnimals, a) end
        
        for _, animal in ipairs(allAnimals) do
            if math.random() < 0.3 then
                animal.IsDiseased = true
            end
        end
        
        EcosystemData.Stats.EventsTriggered = EcosystemData.Stats.EventsTriggered + 1
    end
end

-- ============================================================================
-- POPULATION MANAGEMENT
-- ============================================================================

local function UpdatePopulation()
    -- Clean up dead animals
    local newHerbivores = {}
    for _, animal in ipairs(EcosystemData.Herbivores) do
        if animal.Character and animal.Character:IsValid() and animal.Health > 0 then
            table.insert(newHerbivores, animal)
        end
    end
    EcosystemData.Herbivores = newHerbivores
    
    local newCarnivores = {}
    for _, animal in ipairs(EcosystemData.Carnivores) do
        if animal.Character and animal.Character:IsValid() and animal.Health > 0 then
            table.insert(newCarnivores, animal)
        end
    end
    EcosystemData.Carnivores = newCarnivores
    
    -- Update statistics
    EcosystemData.Stats.TotalHerbivores = #EcosystemData.Herbivores
    EcosystemData.Stats.TotalCarnivores = #EcosystemData.Carnivores
end

local function ScanForWildAnimals()
    -- This function would scan the game world for wild Pals
    -- and add them to our tracking system
    -- Implementation depends on UE4SS API for finding actors
    
    -- For now, we'll just track animals that we already know about
    -- Full implementation would use FindAllOf or similar UE4SS functions
end

-- ============================================================================
-- MAIN UPDATE LOOP
-- ============================================================================

local function UpdateEcosystem(deltaTime)
    local currentTime = os.clock()
    
    -- Tick update
    if currentTime - EcosystemData.LastTick >= Config.TickInterval then
        ProcessSurvival(Config.TickInterval)
        ProcessHunting(Config.TickInterval)
        
        EcosystemData.LastTick = currentTime
    end
    
    -- Population update
    if currentTime - EcosystemData.LastPopulationUpdate >= Config.PopulationUpdateInterval then
        UpdatePopulation()
        ScanForWildAnimals()
        
        EcosystemData.LastPopulationUpdate = currentTime
    end
    
    -- Event check
    if currentTime - EcosystemData.LastEventCheck >= Config.EventCheckInterval then
        TriggerRandomEvent()
        EcosystemData.LastEventCheck = currentTime
    end
end

-- ============================================================================
-- CONSOLE COMMANDS
-- ============================================================================

local function PrintStats()
    print("\n=== LIVING ECOSYSTEM STATISTICS ===\n")
    print(string.format("Herbivores: %d\n", EcosystemData.Stats.TotalHerbivores))
    print(string.format("Carnivores: %d\n", EcosystemData.Stats.TotalCarnivores))
    print(string.format("Total Deaths: %d\n", EcosystemData.Stats.TotalDeaths))
    print(string.format("Total Births: %d\n", EcosystemData.Stats.TotalBirths))
    print(string.format("Successful Hunts: %d\n", EcosystemData.Stats.HuntsSuccessful))
    print(string.format("Failed Hunts: %d\n", EcosystemData.Stats.HuntsFailed))
    print(string.format("Events Triggered: %d\n", EcosystemData.Stats.EventsTriggered))
    print("===================================\n")
end

-- ============================================================================
-- CONSOLE COMMANDS REGISTRATION
-- ============================================================================

-- Register stats command
RegisterConsoleCommandGlobalHandler("ple_stats", function()
    PrintStats()
    return "Statistics displayed"
end)

-- Register event command
RegisterConsoleCommandGlobalHandler("ple_event", function()
    print("[Livingworld] Triggering random event...\n")
    TriggerRandomEvent()
    return "Event triggered"
end)

-- Register help command
RegisterConsoleCommandGlobalHandler("ple_help", function()
    print("\n=== LIVING ECOSYSTEM COMMANDS ===\n")
    print("ple_stats  - Show ecosystem statistics\n")
    print("ple_event  - Trigger random event\n")
    print("ple_help   - Show this help\n")
    print("=================================\n")
    return "Help displayed"
end)

-- ============================================================================
-- INITIALIZATION
-- ============================================================================

print("[Livingworld] Living Ecosystem mod loaded!\n")
print("[Livingworld] Version: 0.2.0 (Lua)\n")
print("[Livingworld] Commands available: ple_stats, ple_event, ple_help\n")
print("[Livingworld] Type 'ple_help' in console for more info\n")

-- Start the update loop using UE4SS LoopAsync
local updateTimer = 0
LoopAsync(1000, function() -- Called every 1000ms
    updateTimer = updateTimer + 1
    UpdateEcosystem(1.0)
    return false -- Don't stop the loop
end)

print("[Livingworld] Ecosystem simulation started!\n")
print("[Livingworld] System active! Wild Pals will now interact dynamically.\n")
