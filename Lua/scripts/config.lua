-- Living Ecosystem Configuration
-- Edit these values to customize the mod behavior

return {
    -- Population Limits
    Population = {
        MaxHerbivoresPerBiome = 50,
        MaxCarnivoresPerBiome = 15,
        StartingHerbivores = 30,
        StartingCarnivores = 8,
    },
    
    -- Hunting Mechanics
    Hunting = {
        PredatorSuccessRate = 0.35,  -- 35% chance of successful hunt
        HuntingCooldown = 30.0,      -- Seconds between hunts
        HuntingRange = 2000.0,       -- Max distance for hunting
        MinPreyPerPredator = 3,
        MaxPreyPerPredator = 10,
    },
    
    -- Survival Mechanics
    Survival = {
        HungerIncreaseRate = 0.5,    -- Hunger per second
        HungerDamagePerSecond = 0.5, -- Health loss when hungry
        HungerThreshold = 20,         -- Hunger level before damage
        BaseLifespanInDays = 10,
        AgeDecayRate = 0.1,          -- Health loss per second when old
        DiseaseChance = 0.02,        -- Chance per second to get disease
        DiseaseDamagePerSecond = 1.0,
    },
    
    -- Random Events
    Events = {
        CheckInterval = 300.0,       -- Check for events every 5 minutes
        MigrationChance = 0.1,       -- 10% chance
        WarChance = 0.05,            -- 5% chance
        EpidemicChance = 0.03,       -- 3% chance
        EpidemicInfectionRate = 0.3, -- 30% of animals infected
    },
    
    -- Update Intervals
    TickInterval = 1.0,              -- Main update every 1 second
    PopulationUpdateInterval = 10.0, -- Scan for animals every 10 seconds
}
