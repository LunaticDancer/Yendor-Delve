#include "enemy.h"
#include <stdlib.h>
#include <stdio.h>
#include "colors.h"

bool IsEnemyIrrelevant(Enemy e)
{
    return e.optionalToKill;
}

Enemy InitEnemyData(ENEMY_ID id)
{
    switch(id)
    {
        case EN_NONE:
        return (Enemy){
            id,
            (CreatureStats){
                .baseStats = (CreatureBaseStats){
                    .name = "Empty Space",
                    .tileset = TL_GENERAL,
                    .tileLookupPosition = (Vector2){1,0},
                    .color = gray,

                    .ticksUntilNextTurn = 0,
                    .currentHealth = 0,
                    .health = 0,
                    .currentStamina = 1000,
                    .stamina = 1000,
                    .staminaRegen = 100,
                    .speed = 100,
                    .defense = 0,
                    .armor = 0,
                    .poise = 0,
                    .critBonus = 100,
                    .critRate = 5,
                    .critCounter = 0,
                    .mastery = 0,
                    .targetPriority = 0,
                },
                .statusEffects = {},
                .encounterStats = CreateEmptyStatBonuses(),
                .itemStats = CreateEmptyStatBonuses(),
                .temporaryStats = {},
                .lingeringEffects = {},
                .abilities = InitAbilities((ABILITY[]){AB_WAIT},1),
                .abilityCount = 1,
            },
            TG_TRUE_RANDOM,
            {},
            AB_WAIT,
            "\0",
            false,
        };
        break;
        
        case ENB_DUNGEON_MASTER:
        return (Enemy){
            id,
            (CreatureStats){
                .baseStats = (CreatureBaseStats){
                    .name = "Dungeon Master",
                    .tileset = TL_BIG_CREATURES,
                    .tileLookupPosition = (Vector2){5,3},
                    .color = gold,

                    .ticksUntilNextTurn = 0,
                    .currentHealth = 30000,
                    .health = 30000,
                    .currentStamina = 1000,
                    .stamina = 1000,
                    .staminaRegen = 300,
                    .speed = 400,
                    .defense = 150,
                    .armor = 5,
                    .poise = 900,
                    .critBonus = 100,
                    .critRate = 10,
                    .critCounter = 0,
                    .mastery = 0,
                    .targetPriority = 500,
                },
                .statusEffects = {},
                .encounterStats = CreateEmptyStatBonuses(),
                .itemStats = CreateEmptyStatBonuses(),
                .temporaryStats = {},
                .lingeringEffects = {},
                .abilities = InitAbilities((ABILITY[]){AB_CULTIST_SPAWN_ENROOT, AB_CULTIST_SPAWN_SPORES,AB_CULTIST_SPAWN_GROW,AB_CULTIST_SPAWN_INVIGORATE,AB_WAIT}, 5),
                .abilityCount = 5,
            },
            TG_WEIGHTED_RANDOM,
            {},
            AB_WAIT,
            "\0",
            false,
        };
        break;
        
        case ENB_BLACK_DRAGON:
        return (Enemy){
            id,
            (CreatureStats){
                .baseStats = (CreatureBaseStats){
                    .name = "Black Dragon",
                    .tileset = TL_BIG_JTAD,
                    .tileLookupPosition = (Vector2){6,0},
                    .color = darkgray,

                    .ticksUntilNextTurn = 0,
                    .currentHealth = 8000,
                    .health = 8000,
                    .currentStamina = 1000,
                    .stamina = 1000,
                    .staminaRegen = 200,
                    .speed = 250,
                    .defense = 200,
                    .armor = 10,
                    .poise = 300,
                    .critBonus = 100,
                    .critRate = 10,
                    .critCounter = 0,
                    .mastery = 0,
                    .targetPriority = 500,
                },
                .statusEffects = {},
                .encounterStats = CreateEmptyStatBonuses(),
                .itemStats = CreateEmptyStatBonuses(),
                .temporaryStats = {},
                .lingeringEffects = {},
                .creatureEffect = LE_ONHIT_BLACK_DRAGON,
                .abilities = InitAbilities((ABILITY[]){AB_BLACK_DRAGON_VITALITY_SAP,AB_BLACK_DRAGON_VISAGE_OF_DEATH,
                    AB_BLACK_DRAGON_DISINTEGRATION_BREATH,AB_BLACK_DRAGON_CURSE_OF_WITHERING,AB_WAIT}, 5),
                .abilityCount = 5,
            },
            TG_WEIGHTED_RANDOM,
            {},
            AB_BLACK_DRAGON_VITALITY_SAP,
            "\0",
            false,
        };
        break;
        
        case ENB_CAT_WIZARD:
        return (Enemy){
            id,
            (CreatureStats){
                .baseStats = (CreatureBaseStats){
                    .name = "Nebulon the Archmage",
                    .tileset = TL_CREATURES,
                    .tileLookupPosition = (Vector2){0,9},
                    .color = purple,

                    .ticksUntilNextTurn = 0,
                    .currentHealth = 2500,
                    .health = 2500,
                    .currentStamina = 1000,
                    .stamina = 1000,
                    .staminaRegen = 200,
                    .speed = 300,
                    .defense = 50,
                    .armor = 1,
                    .poise = 500,
                    .critBonus = 100,
                    .critRate = 10,
                    .critCounter = 0,
                    .mastery = 0,
                    .targetPriority = 500,
                },
                .statusEffects = {},
                .encounterStats = CreateEmptyStatBonuses(),
                .itemStats = CreateEmptyStatBonuses(),
                .temporaryStats = {},
                .lingeringEffects = {},
                .abilities = InitAbilities((ABILITY[]){AB_CAT_WIZARD_ARCANE_BLAST, AB_CAT_WIZARD_CURSE_OF_MEEK, AB_CAT_WIZARD_HEX_OF_AMBITION,
                    AB_CAT_WIZARD_THOUSAND_SCRATCHES, AB_CAT_WIZARD_CRUSH, AB_CAT_WIZARD_ERECT_PILLAR, AB_CAT_WIZARD_ERECT_PILLAR,AB_WAIT}, 8),
                .abilityCount = 8,
            },
            TG_WEIGHTED_RANDOM,
            {},
            AB_WAIT,
            "\0",
            false,
        };
        break;
        
        case ENB_CAT_WIZARD_PILLAR:
        return (Enemy){
            id,
            (CreatureStats){
                .baseStats = (CreatureBaseStats){
                    .name = "Arcane Resonator",
                    .tileset = TL_JTAD,
                    .tileLookupPosition = (Vector2){1,1},
                    .color = skyblue,

                    .ticksUntilNextTurn = 500,
                    .currentHealth = 300,
                    .health = 300,
                    .currentStamina = 1000,
                    .stamina = 1000,
                    .staminaRegen = 200,
                    .speed = 100,
                    .defense = 200,
                    .armor = 5,
                    .poise = 1000,
                    .critBonus = 100,
                    .critRate = 10,
                    .critCounter = 0,
                    .mastery = 0,
                    .targetPriority = 500,
                },
                .statusEffects = {},
                .encounterStats = CreateEmptyStatBonuses(),
                .itemStats = CreateEmptyStatBonuses(),
                .temporaryStats = {},
                .lingeringEffects = {},
                .abilities = InitAbilities((ABILITY[]){AB_CAT_WIZARD_PILLAR_ZAP,AB_CAT_WIZARD_PILLAR_OVERCLOCK,AB_CAT_WIZARD_PILLAR_AMPLIFY,AB_WAIT}, 4),
                .abilityCount = 4,
                .creatureEffect = LE_ONABIL_CAT_WIZARD_PILLAR,
            },
            TG_WEIGHTED_RANDOM,
            {},
            AB_WAIT,
            "The arcane pillar crumbles.",
            true,
        };
        break;
        
        case ENB_GREEN_DRAGON:
        return (Enemy){
            id,
            (CreatureStats){
                .baseStats = (CreatureBaseStats){
                    .name = "Green Dragon",
                    .tileset = TL_BIG_JTAD,
                    .tileLookupPosition = (Vector2){2,0},
                    .color = green,

                    .ticksUntilNextTurn = 0,
                    .currentHealth = 2500,
                    .health = 2500,
                    .currentStamina = 1000,
                    .stamina = 1000,
                    .staminaRegen = 200,
                    .speed = 50,
                    .defense = 100,
                    .armor = 5,
                    .poise = 200,
                    .critBonus = 100,
                    .critRate = 10,
                    .critCounter = 0,
                    .mastery = 0,
                    .targetPriority = 500,
                },
                .statusEffects = {},
                .encounterStats = CreateEmptyStatBonuses(),
                .itemStats = CreateEmptyStatBonuses(),
                .temporaryStats = {},
                .lingeringEffects = {},
                .abilities = InitAbilities((ABILITY[]){AB_GREEN_DRAGON_THRUM,AB_GREEN_DRAGON_TAIL_SWEEP,AB_GREEN_DRAGON_FIRE_BREATH,AB_GREEN_DRAGON_STALK,AB_WAIT}, 5),
                .abilityCount = 5,
                .creatureEffect = LE_ONHIT_GREEN_DRAGON,
            },
            TG_WEIGHTED_RANDOM,
            {},
            AB_WAIT,
            "\0",
            false,
        };
        break;
        
        case ENB_CHOIR_LEFT:
        return (Enemy){
            id,
            (CreatureStats){
                .baseStats = (CreatureBaseStats){
                    .name = "Choir",
                    .tileset = TL_BIG_JTAD,
                    .tileLookupPosition = (Vector2){3,0},
                    .color = orange,

                    .ticksUntilNextTurn = 0,
                    .currentHealth = 900,
                    .health = 900,
                    .currentStamina = 1000,
                    .stamina = 1000,
                    .staminaRegen = 200,
                    .speed = 150,
                    .defense = 100,
                    .armor = 0,
                    .poise = 0,
                    .critBonus = 100,
                    .critRate = 10,
                    .critCounter = 0,
                    .mastery = 0,
                    .targetPriority = 500,
                },
                .statusEffects = {},
                .encounterStats = CreateEmptyStatBonuses(),
                .itemStats = CreateEmptyStatBonuses(),
                .temporaryStats = {},
                .lingeringEffects = {},
                .abilities = InitAbilities((ABILITY[]){AB_CULTIST_SPAWN_ENROOT, AB_CULTIST_SPAWN_SPORES,AB_CULTIST_SPAWN_GROW,AB_CULTIST_SPAWN_INVIGORATE,AB_WAIT}, 5),
                .abilityCount = 5,
            },
            TG_WEIGHTED_RANDOM,
            {},
            AB_WAIT,
            "\0",
            false,
        };
        break;
        
        case ENB_CHOIR_RIGHT:
        return (Enemy){
            id,
            (CreatureStats){
                .baseStats = (CreatureBaseStats){
                    .name = "Choir",
                    .tileset = TL_BIG_JTAD,
                    .tileLookupPosition = (Vector2){5,0},
                    .color = orange,

                    .ticksUntilNextTurn = 0,
                    .currentHealth = 900,
                    .health = 900,
                    .currentStamina = 1000,
                    .stamina = 1000,
                    .staminaRegen = 200,
                    .speed = 150,
                    .defense = 100,
                    .armor = 0,
                    .poise = 0,
                    .critBonus = 100,
                    .critRate = 10,
                    .critCounter = 0,
                    .mastery = 0,
                    .targetPriority = 500,
                },
                .statusEffects = {},
                .encounterStats = CreateEmptyStatBonuses(),
                .itemStats = CreateEmptyStatBonuses(),
                .temporaryStats = {},
                .lingeringEffects = {},
                .abilities = InitAbilities((ABILITY[]){AB_CULTIST_SPAWN_ENROOT, AB_CULTIST_SPAWN_SPORES,AB_CULTIST_SPAWN_GROW,AB_CULTIST_SPAWN_INVIGORATE,AB_WAIT}, 5),
                .abilityCount = 5,
            },
            TG_WEIGHTED_RANDOM,
            {},
            AB_WAIT,
            "\0",
            false,
        };
        break;
        
        case ENB_CHOIR_PREACHER:
        return (Enemy){
            id,
            (CreatureStats){
                .baseStats = (CreatureBaseStats){
                    .name = "Choir",
                    .tileset = TL_BIG_JTAD,
                    .tileLookupPosition = (Vector2){4,0},
                    .color = orange,

                    .ticksUntilNextTurn = 0,
                    .currentHealth = 1500,
                    .health = 1500,
                    .currentStamina = 1000,
                    .stamina = 1000,
                    .staminaRegen = 200,
                    .speed = 150,
                    .defense = 100,
                    .armor = 0,
                    .poise = 0,
                    .critBonus = 100,
                    .critRate = 10,
                    .critCounter = 0,
                    .mastery = 0,
                    .targetPriority = 500,
                },
                .statusEffects = {},
                .encounterStats = CreateEmptyStatBonuses(),
                .itemStats = CreateEmptyStatBonuses(),
                .temporaryStats = {},
                .lingeringEffects = {},
                .abilities = InitAbilities((ABILITY[]){AB_CULTIST_SPAWN_ENROOT, AB_CULTIST_SPAWN_SPORES,AB_CULTIST_SPAWN_GROW,AB_CULTIST_SPAWN_INVIGORATE,AB_WAIT}, 5),
                .abilityCount = 5,
            },
            TG_WEIGHTED_RANDOM,
            {},
            AB_WAIT,
            "\0",
            false,
        };
        break;

        case EN_CULTIST_SUMMON:
        return (Enemy){
            id,
            (CreatureStats){
                .baseStats = (CreatureBaseStats){
                    .name = "Mindless Spawn",
                    .tileset = TL_CREATURES,
                    .tileLookupPosition = (Vector2){10,14},
                    .color = darkpurple,

                    .ticksUntilNextTurn = 100,
                    .currentHealth = 150,
                    .health = 150,
                    .currentStamina = 1000,
                    .stamina = 1000,
                    .staminaRegen = 200,
                    .speed = 150,
                    .defense = 50,
                    .armor = 0,
                    .poise = 100,
                    .critBonus = 100,
                    .critRate = 10,
                    .critCounter = 0,
                    .mastery = 0,
                    .targetPriority = 500,
                },
                .statusEffects = {},
                .encounterStats = CreateEmptyStatBonuses(),
                .itemStats = CreateEmptyStatBonuses(),
                .temporaryStats = {},
                .lingeringEffects = {},
                .abilities = InitAbilities((ABILITY[]){AB_CULTIST_SPAWN_ENROOT, AB_CULTIST_SPAWN_SPORES,AB_CULTIST_SPAWN_GROW,AB_CULTIST_SPAWN_INVIGORATE,AB_CULTIST_SPAWN_MIRACLE,AB_WAIT}, 6),
                .abilityCount = 6,
            },
            TG_WEIGHTED_RANDOM,
            {},
            AB_WAIT,
            "\0",
            true,
        };
        break;
        
        case EN_MIMIC:
        return (Enemy){
            id,
            (CreatureStats){
                .baseStats = (CreatureBaseStats){
                    .name = "Mimic",
                    .tileset = TL_CREATURES,
                    .tileLookupPosition = (Vector2){5,14},
                    .color = brown,

                    .ticksUntilNextTurn = 0,
                    .currentHealth = 1000,
                    .health = 1000,
                    .currentStamina = 1000,
                    .stamina = 1000,
                    .staminaRegen = 200,
                    .speed = 350,
                    .defense = 150,
                    .armor = 5,
                    .poise = 800,
                    .critBonus = 100,
                    .critRate = 5,
                    .critCounter = 0,
                    .mastery = 0,
                    .targetPriority = 600,
                },
                .statusEffects = {},
                .encounterStats = CreateEmptyStatBonuses(),
                .itemStats = CreateEmptyStatBonuses(),
                .temporaryStats = {},
                .lingeringEffects = {},
                .abilities = InitAbilities((ABILITY[]){AB_MIMIC_CHOMP,AB_MIMIC_IMPALE,AB_MIMIC_PETRIFY,AB_WAIT}, 4),
                .abilityCount = 4,
            },
            TG_WEIGHTED_RANDOM,
            {.mastery = 10, .armor = 1, .defense = 10},
            AB_WAIT,
            "\0",
            false,
        };
        break;
        
        case EN_BLOOD_FAE_WARRIOR:
        return (Enemy){
            id,
            (CreatureStats){
                .baseStats = (CreatureBaseStats){
                    .name = "Blood Fae Warrior",
                    .tileset = TL_CREATURES,
                    .tileLookupPosition = (Vector2){12,3},
                    .color = red,

                    .ticksUntilNextTurn = 0,
                    .currentHealth = 200,
                    .health = 200,
                    .currentStamina = 1000,
                    .stamina = 1000,
                    .staminaRegen = 150,
                    .speed = 350,
                    .defense = 130,
                    .armor = 1,
                    .poise = 100,
                    .critBonus = 100,
                    .critRate = 5,
                    .critCounter = 0,
                    .mastery = 0,
                    .targetPriority = 500,
                },
                .statusEffects = {},
                .encounterStats = CreateEmptyStatBonuses(),
                .itemStats = CreateEmptyStatBonuses(),
                .temporaryStats = {},
                .lingeringEffects = {},
                .abilities = InitAbilities((ABILITY[]){AB_BLOFAEWAR_CUT,AB_WAIT}, 2),
                .abilityCount = 2,
            },
            TG_WEIGHTED_RANDOM,
            {.mastery = 10,.speed=40},
            AB_WAIT,
            "\0",
            false,
        };
        break;
        
        case EN_BLOOD_FAE_MYSTIC:
        return (Enemy){
            id,
            (CreatureStats){
                .baseStats = (CreatureBaseStats){
                    .name = "Blood Fae Mystic",
                    .tileset = TL_CREATURES,
                    .tileLookupPosition = (Vector2){13,3},
                    .color = red,

                    .ticksUntilNextTurn = 0,
                    .currentHealth = 140,
                    .health = 140,
                    .currentStamina = 1000,
                    .stamina = 1000,
                    .staminaRegen = 150,
                    .speed = 550,
                    .defense = 110,
                    .armor = 3,
                    .poise = 100,
                    .critBonus = 100,
                    .critRate = 5,
                    .critCounter = 0,
                    .mastery = 0,
                    .targetPriority = 500,
                },
                .statusEffects = {},
                .encounterStats = CreateEmptyStatBonuses(),
                .itemStats = CreateEmptyStatBonuses(),
                .temporaryStats = {},
                .lingeringEffects = {},
                .abilities = InitAbilities((ABILITY[]){AB_BLOFAEMYS_INSPIRE,AB_BLOFAEMYS_HASTE,AB_BLOFAEMYS_MOCK,AB_BLOFAEMYS_HARVEST,AB_WAIT}, 5),
                .abilityCount = 5,
            },
            TG_WEIGHTED_RANDOM,
            {.mastery = 10,.speed=50},
            AB_BLOFAEMYS_HARVEST,
            "\0",
            false,
        };
        break;
        
        case EN_CAUSTIC_CUBE:
        return (Enemy){
            id,
            (CreatureStats){
                .baseStats = (CreatureBaseStats){
                    .name = "Caustic Cube",
                    .tileset = TL_CREATURES,
                    .tileLookupPosition = (Vector2){6,14},
                    .color = lime,

                    .ticksUntilNextTurn = 0,
                    .currentHealth = 600,
                    .health = 600,
                    .currentStamina = 1000,
                    .stamina = 1000,
                    .staminaRegen = 150,
                    .speed = 150,
                    .defense = 80,
                    .armor = 0,
                    .poise = 0,
                    .critBonus = 100,
                    .critRate = 5,
                    .critCounter = 0,
                    .mastery = 0,
                    .targetPriority = 600,
                },
                .statusEffects = {},
                .encounterStats = CreateEmptyStatBonuses(),
                .itemStats = CreateEmptyStatBonuses(),
                .temporaryStats = {},
                .lingeringEffects = {},
                .abilities = InitAbilities((ABILITY[]){AB_CAUCUBE_NIBBLE,AB_CAUCUBE_SPLIT,AB_CAUCUBE_METABOLIZE,AB_WAIT}, 4),
                .abilityCount = 4,
            },
            TG_WEIGHTED_RANDOM,
            {.mastery = 10,.defense=20,},
            AB_WAIT,
            "\0",
            false,
        };
        break;
        
        case EN_CAUSTIC_CUBE_CLONE:
        return (Enemy){
            id,
            (CreatureStats){
                .baseStats = (CreatureBaseStats){
                    .name = "Caustic Cubeling",
                    .tileset = TL_CREATURES,
                    .tileLookupPosition = (Vector2){6,14},
                    .color = green,

                    .ticksUntilNextTurn = 300,
                    .currentHealth = 50,
                    .health = 50,
                    .currentStamina = 1000,
                    .stamina = 1000,
                    .staminaRegen = 150,
                    .speed = 120,
                    .defense = 20,
                    .armor = 0,
                    .poise = 0,
                    .critBonus = 100,
                    .critRate = 5,
                    .critCounter = 0,
                    .mastery = 50,
                    .targetPriority = 300,
                },
                .statusEffects = {},
                .encounterStats = CreateEmptyStatBonuses(),
                .itemStats = CreateEmptyStatBonuses(),
                .temporaryStats = {},
                .lingeringEffects = {},
                .abilities = InitAbilities((ABILITY[]){AB_CAUCUBE_NIBBLE,AB_WAIT}, 2),
                .abilityCount = 2,
            },
            TG_FRONT,
            {.mastery = 10,},
            AB_WAIT,
            "\0",
            false,
        };
        break;
        
        case EN_TOOTH_FAIRY:
        return (Enemy){
            id,
            (CreatureStats){
                .baseStats = (CreatureBaseStats){
                    .name = "Tooth Fairy",
                    .tileset = TL_QUIEK,
                    .tileLookupPosition = (Vector2){2, 0},
                    .color = raywhite,

                    .ticksUntilNextTurn = 0,
                    .currentHealth = 300,
                    .health = 300,
                    .currentStamina = 1000,
                    .stamina = 1000,
                    .staminaRegen = 150,
                    .speed = 100,
                    .defense = 100,
                    .armor = 2,
                    .poise = 200,
                    .critBonus = 100,
                    .critRate = 5,
                    .critCounter = 0,
                    .mastery = 0,
                    .targetPriority = 500,
                },
                .statusEffects = {},
                .encounterStats = CreateEmptyStatBonuses(),
                .itemStats = CreateEmptyStatBonuses(),
                .temporaryStats = {},
                .lingeringEffects = {},
                .abilities = InitAbilities((ABILITY[]){AB_TOOFAIRY_SUMMON,AB_TOOFAIRY_CALCINIZE,AB_TOOFAIRY_BONEDUST,AB_WAIT}, 4),
                .abilityCount = 4,
            },
            TG_WEIGHTED_RANDOM,
            {.mastery = 10,.speed = 20,},
            AB_WAIT,
            "\0",
            false,
        };
        break;
        
        case EN_TOOTH_GOLEM:
        return (Enemy){
            id,
            (CreatureStats){
                .baseStats = (CreatureBaseStats){
                    .name = "Tooth Golem",
                    .tileset = TL_QUIEK,
                    .tileLookupPosition = (Vector2){3, 0},
                    .color = raywhite,

                    .ticksUntilNextTurn = 400,
                    .currentHealth = 120,
                    .health = 120,
                    .currentStamina = 1000,
                    .stamina = 1000,
                    .staminaRegen = 150,
                    .speed = 150,
                    .defense = 50,
                    .armor = 2,
                    .poise = 200,
                    .critBonus = 100,
                    .critRate = 5,
                    .critCounter = 0,
                    .mastery = 0,
                    .targetPriority = 800,
                },
                .statusEffects = {},
                .encounterStats = CreateEmptyStatBonuses(),
                .itemStats = CreateEmptyStatBonuses(),
                .temporaryStats = {},
                .lingeringEffects = {},
                .abilities = InitAbilities((ABILITY[]){AB_TOOTHOLEM_STRIKE,AB_TOOTHOLEM_HARDEN,AB_TOOTHOLEM_PROTECT,AB_WAIT}, 4),
                .abilityCount = 4,
            },
            TG_FRONT,
            {.mastery = 10,},
            AB_WAIT,
            "\0",
            false,
        };
        break;
        
        case EN_STARVING_REVENANT:
        return (Enemy){
            id,
            (CreatureStats){
                .baseStats = (CreatureBaseStats){
                    .name = "Starving Revenant",
                    .tileset = TL_CREATURES,
                    .tileLookupPosition = (Vector2){4,6},
                    .color = skyblue,

                    .ticksUntilNextTurn = 0,
                    .currentHealth = 200,
                    .health = 200,
                    .currentStamina = 1000,
                    .stamina = 1000,
                    .staminaRegen = 150,
                    .speed = 200,
                    .defense = 200,
                    .armor = 0,
                    .poise = 400,
                    .critBonus = 100,
                    .critRate = 1,
                    .critCounter = 0,
                    .mastery = 0,
                    .targetPriority = 500,
                },
                .statusEffects = {},
                .encounterStats = CreateEmptyStatBonuses(),
                .itemStats = CreateEmptyStatBonuses(),
                .temporaryStats = {},
                .lingeringEffects = {},
                .abilities = InitAbilities((ABILITY[]){AB_STEVENANT_SIPHON, AB_STEVENANT_PHASING_STRIKE,AB_STEVENANT_ECTOPLASMIC_MANIFESTATION,AB_WAIT}, 4),
                .abilityCount = 4,
            },
            TG_TRUE_RANDOM,
            {.mastery = 10,.defense=20,},
            AB_WAIT,
            "\0",
            false,
        };
        break;
        
        case EN_BANDIT_STRONGMAN:
        return (Enemy){
            id,
            (CreatureStats){
                .baseStats = (CreatureBaseStats){
                    .name = "Strongman",
                    .tileset = TL_CREATURES,
                    .tileLookupPosition = (Vector2){0,4},
                    .color = orange,

                    .ticksUntilNextTurn = 0,
                    .currentHealth = 500,
                    .health = 500,
                    .currentStamina = 1000,
                    .stamina = 1000,
                    .staminaRegen = 150,
                    .speed = 80,
                    .defense = 100,
                    .armor = 1,
                    .poise = 300,
                    .critBonus = 100,
                    .critRate = 1,
                    .critCounter = 0,
                    .mastery = 0,
                    .targetPriority = 500,
                },
                .statusEffects = {},
                .encounterStats = CreateEmptyStatBonuses(),
                .itemStats = CreateEmptyStatBonuses(),
                .temporaryStats = {},
                .lingeringEffects = {},
                .abilities = InitAbilities((ABILITY[]){AB_BANDIT_STRONGMAN_SLAM,AB_WAIT}, 2),
                .abilityCount = 2,
            },
            TG_TRUE_RANDOM,
            {.mastery = 20,},
            AB_WAIT,
            "\0",
            false,
        };
        break;
        
        case EN_BANDIT_CUTTHROAT:
        return (Enemy){
            id,
            (CreatureStats){
                .baseStats = (CreatureBaseStats){
                    .name = "Cutpurse",
                    .tileset = TL_CREATURES,
                    .tileLookupPosition = (Vector2){0,1},
                    .color = lightgray,

                    .ticksUntilNextTurn = 0,
                    .currentHealth = 200,
                    .health = 200,
                    .currentStamina = 1000,
                    .stamina = 1000,
                    .staminaRegen = 150,
                    .speed = 150,
                    .defense = 50,
                    .armor = 0,
                    .poise = 50,
                    .critBonus = 100,
                    .critRate = 1,
                    .critCounter = 0,
                    .mastery = 0,
                    .targetPriority = 500,
                },
                .statusEffects = {},
                .encounterStats = CreateEmptyStatBonuses(),
                .itemStats = CreateEmptyStatBonuses(),
                .temporaryStats = {},
                .lingeringEffects = {},
                .abilities = InitAbilities((ABILITY[]){AB_BANDIT_CUTPURSE_SHIV, AB_BANDIT_CUTPURSE_DISCOMBOBULATE,AB_BANDIT_CUTPURSE_INVIGORATING_SMOKE,AB_WAIT}, 4),
                .abilityCount = 4,
            },
            TG_BACK,
            {.mastery = 10, .speed=10,},
            AB_WAIT,
            "\0",
            false,
        };
        break;
        
        case EN_BANDIT_JESTER:
        return (Enemy){
            id,
            (CreatureStats){
                .baseStats = (CreatureBaseStats){
                    .name = "Jester",
                    .tileset = TL_CREATURES,
                    .tileLookupPosition = (Vector2){5,0},
                    .color = maroon,

                    .ticksUntilNextTurn = 0,
                    .currentHealth = 100,
                    .health = 100,
                    .currentStamina = 1000,
                    .stamina = 1000,
                    .staminaRegen = 150,
                    .speed = 260,
                    .defense = 300,
                    .armor = 0,
                    .poise = 0,
                    .critBonus = 100,
                    .critRate = 1,
                    .critCounter = 0,
                    .mastery = 0,
                    .targetPriority = 500,
                },
                .statusEffects = {},
                .encounterStats = CreateEmptyStatBonuses(),
                .itemStats = CreateEmptyStatBonuses(),
                .temporaryStats = {},
                .lingeringEffects = {},
                .abilities = InitAbilities((ABILITY[]){AB_BANDIT_JESTER_MOCK, AB_BANDIT_JESTER_BACKFLIP,AB_BANDIT_JESTER_PRANK,AB_WAIT}, 4),
                .abilityCount = 4,
            },
            TG_WEIGHTED_RANDOM,
            {.mastery = 10,.defense = 40},
            AB_WAIT,
            "\0",
            false,
        };
        break;
        
        case EN_GORLAK:
        return (Enemy){
            id,
            (CreatureStats){
                .baseStats = (CreatureBaseStats){
                    .name = "Gorlak",
                    .tileset = TL_CREATURES,
                    .tileLookupPosition = (Vector2){8,15},
                    .color = magenta,

                    .ticksUntilNextTurn = 0,
                    .currentHealth = 800,
                    .health = 800,
                    .currentStamina = 1000,
                    .stamina = 1000,
                    .staminaRegen = 150,
                    .speed = 300,
                    .defense = 100,
                    .armor = 2,
                    .poise = 100,
                    .critBonus = 100,
                    .critRate = 1,
                    .critCounter = 0,
                    .mastery = 0,
                    .targetPriority = 500,
                },
                .statusEffects = {},
                .encounterStats = CreateEmptyStatBonuses(),
                .itemStats = CreateEmptyStatBonuses(),
                .temporaryStats = {},
                .lingeringEffects = {},
                .abilities = InitAbilities((ABILITY[]){AB_GORLAK_FLURRY,AB_GORLAK_CLAP,AB_GORLAK_EQUIP,AB_GORLAK_POSE,AB_WAIT}, 5),
                .abilityCount = 5,
            },
            TG_WEIGHTED_RANDOM,
            {.mastery = 10, .armor = 10, .defense = 10, .speed = 10, .poise = 30,},
            AB_GORLAK_EQUIP,
            "The Gorlak nods approvingly and disappears in a puff of magic.",
            false,
        };
        break;

        case EN_ICE_ELEMENTAL:
        return (Enemy){
            id,
            (CreatureStats){
                .baseStats = (CreatureBaseStats){
                    .name = "Ice Elemental",
                    .tileset = TL_CREATURES,
                    .tileLookupPosition = (Vector2){11,6},
                    .color = skyblue,

                    .ticksUntilNextTurn = 0,
                    .currentHealth = 400,
                    .health = 400,
                    .currentStamina = 1000,
                    .stamina = 1000,
                    .staminaRegen = 150,
                    .speed = 120,
                    .defense = 100,
                    .armor = 2,
                    .poise = 120,
                    .critBonus = 100,
                    .critRate = 1,
                    .critCounter = 0,
                    .mastery = 0,
                    .targetPriority = 500,
                },
                .statusEffects = {},
                .encounterStats = CreateEmptyStatBonuses(),
                .itemStats = CreateEmptyStatBonuses(),
                .temporaryStats = {},
                .lingeringEffects = {},
                .abilities = InitAbilities((ABILITY[]){AB_ICE_ELEMENTAL_FREEZE,AB_ICE_ELEMENTAL_SHARDS,AB_ICE_ELEMENTAL_AURA,AB_WAIT}, 4),
                .abilityCount = 4,
            },
            TG_WEIGHTED_RANDOM,
            {.mastery = 10, .armor = 1, .defense = 10,},
            AB_WAIT,
            "\0",
            false,
        };
        break;
        case EN_FIRE_ELEMENTAL:
        return (Enemy){
            id,
            (CreatureStats){
                .baseStats = (CreatureBaseStats){
                    .name = "Fire Elemental",
                    .tileset = TL_CREATURES,
                    .tileLookupPosition = (Vector2){12,6},
                    .color = orange,

                    .ticksUntilNextTurn = 0,
                    .currentHealth = 300,
                    .health = 300,
                    .currentStamina = 1000,
                    .stamina = 1000,
                    .staminaRegen = 175,
                    .speed = 200,
                    .defense = 90,
                    .armor = 1,
                    .poise = 60,
                    .critBonus = 100,
                    .critRate = 5,
                    .critCounter = 0,
                    .mastery = 0,
                    .targetPriority = 500,
                },
                .statusEffects = {},
                .encounterStats = CreateEmptyStatBonuses(),
                .itemStats = CreateEmptyStatBonuses(),
                .temporaryStats = {},
                .lingeringEffects = {},
                .abilities = InitAbilities((ABILITY[]){AB_FIRE_ELEMENTAL_FIREBALL,AB_FIRE_ELEMENTAL_FLARE,AB_FIRE_ELEMENTAL_INFERNO,AB_WAIT}, 4),
                .abilityCount = 4,
            },
            TG_WEIGHTED_RANDOM,
            {.mastery = 15, .speed = 10,},
            AB_WAIT,
            "\0",
            false,
        };
        break;
        case EN_MANRAT:
        return (Enemy){
            id,
            (CreatureStats){
                .baseStats = (CreatureBaseStats){
                    .name = "Manrat",
                    .tileset = TL_CREATURES,
                    .tileLookupPosition = (Vector2){14,3},
                    .color = lightgray,

                    .ticksUntilNextTurn = 0,
                    .currentHealth = 180,
                    .health = 180,
                    .currentStamina = 1000,
                    .stamina = 1000,
                    .staminaRegen = 150,
                    .speed = 150,
                    .defense = 120,
                    .armor = 1,
                    .poise = 100,
                    .critBonus = 100,
                    .critRate = 5,
                    .critCounter = 0,
                    .mastery = 0,
                    .targetPriority = 600,
                },
                .statusEffects = {},
                .encounterStats = CreateEmptyStatBonuses(),
                .itemStats = CreateEmptyStatBonuses(),
                .temporaryStats = {},
                .lingeringEffects = {},
                .abilities = InitAbilities((ABILITY[]){AB_MANRAT_RALLYING_ASSAULT,AB_MANRAT_STRUGGLE,AB_MANRAT_PINPOINT,AB_WAIT}, 4),
                .abilityCount = 4,
                .creatureEffect = LE_ONDTH_MANRAT,
            },
            TG_WEIGHTED_RANDOM,
            {.mastery = 10,},
            AB_WAIT,
            "\0",
            false,
        };
        break;
        case EN_GIANT_FROG:
        return (Enemy){
            id,
            (CreatureStats){
                .baseStats = (CreatureBaseStats){
                    .name = "Giant Frog",
                    .tileset = TL_JTAD,
                    .tileLookupPosition = (Vector2){4, 2},
                    .color = darkblue,

                    .ticksUntilNextTurn = 0,
                    .currentHealth = 1000,
                    .health = 1000,
                    .currentStamina = 1000,
                    .stamina = 1000,
                    .staminaRegen = 255,
                    .speed = 200,
                    .defense = 200,
                    .armor = 3,
                    .poise = 50,
                    .critBonus = 100,
                    .critRate = 35,
                    .critCounter = 0,
                    .mastery = 30,
                    .targetPriority = 500,
                },
                .statusEffects = {},
                .encounterStats = CreateEmptyStatBonuses(),
                .itemStats = CreateEmptyStatBonuses(),
                .temporaryStats = {},
                .lingeringEffects = {},
                .abilities = InitAbilities((ABILITY[]){AB_FROG_DEVOUR, AB_FROG_STOMP, AB_FROG_SING, AB_WAIT}, 4),
                .abilityCount = 4,
            },
            TG_WEIGHTED_RANDOM,
            {.mastery = 10,},
            AB_WAIT,
            "\0",
            false,
        };
        break;
        case EN_FROG_STINKFLY:
        return (Enemy){
            id,
            (CreatureStats){
                .baseStats = (CreatureBaseStats){
                    .name = "Stinkfly",
                    .tileset = TL_JTAD,
                    .tileLookupPosition = (Vector2){5, 2},
                    .color = brown,

                    .ticksUntilNextTurn = 0,
                    .currentHealth = 400,
                    .health = 400,
                    .currentStamina = 1000,
                    .stamina = 500,
                    .staminaRegen = 1000,
                    .speed = 300,
                    .defense = 110,
                    .armor = 0,
                    .poise = 200,
                    .critBonus = 0,
                    .critRate = 25,
                    .critCounter = 0,
                    .mastery = 0,
                    .targetPriority = 100,
                },
                .statusEffects = {},
                .encounterStats = CreateEmptyStatBonuses(),
                .itemStats = CreateEmptyStatBonuses(),
                .temporaryStats = {},
                .lingeringEffects = {},
                .abilities = InitAbilities((ABILITY[]){AB_FROG_FLY_BUZZ, AB_FROG_FLY_STINK, AB_WAIT}, 3),
                .abilityCount = 3,
            },
            TG_WEIGHTED_RANDOM,
            {.mastery = 10,},
            AB_WAIT,
            "\0",
            false,
        };
        break;
        break;
        case EN_QUICKPIG:
        return (Enemy){
            id,
            (CreatureStats){
                .baseStats = (CreatureBaseStats){
                    .name = "Quickpig",
                    .tileset = TL_JTAD,
                    .tileLookupPosition = (Vector2){1,0},
                    .color = brown,

                    .ticksUntilNextTurn = 0,
                    .currentHealth = 800,
                    .health = 800,
                    .currentStamina = 200,
                    .stamina = 200,
                    .staminaRegen = 1000,
                    .speed = 240,
                    .defense = 240,
                    .armor = 20,
                    .poise = 0,
                    .critBonus = 40,
                    .critRate = 40,
                    .critCounter = 0,
                    .mastery = 100,
                    .targetPriority = 50,
                },
                .statusEffects = {},
                .encounterStats = CreateEmptyStatBonuses(),
                .itemStats = CreateEmptyStatBonuses(),
                .temporaryStats = {},
                .lingeringEffects = {},
                .abilities = InitAbilities((ABILITY[]){AB_QPIG_ROB, AB_QPIG_SPRINT, AB_QPIG_TACKLE, AB_WAIT}, 4),
                .abilityCount = 4,
            },
            TG_WEIGHTED_RANDOM,
            {.mastery = 10,},
            AB_QPIG_ROB,
            "\0",
            false,
        };
        break;
        case EN_PIGJAR:
        Color* pickedcolor[16] = {beige, beige, beige, beige, brown, brown, brown, brown, orange, red, skyblue, raywhite, gold, lightgray, lime, purple};
        return (Enemy){
            id,
            (CreatureStats){
                .baseStats = (CreatureBaseStats){
                    .name = "Jar",
                    .tileset = TL_JTAD,
                    .tileLookupPosition = (rand() % 8 == 0)? (Vector2){2,0} : (Vector2){3,0},
                    .color = pickedcolor[(rand() % 16)],

                    .ticksUntilNextTurn = 0,
                    .currentHealth = 4,
                    .health = 4,
                    .currentStamina = 0,
                    .stamina = 0,
                    .staminaRegen = 0,
                    .speed = 0,
                    .defense = 250,
                    .armor = 15,
                    .poise =1000,
                    .critBonus = 500,
                    .critRate = 0,
                    .critCounter = 0,
                    .mastery = 0,
                    .targetPriority = 100,
                },
                .statusEffects = {},
                .encounterStats = CreateEmptyStatBonuses(),
                .itemStats = CreateEmptyStatBonuses(),
                .temporaryStats = {},
                .lingeringEffects = {},
                .abilities = InitAbilities((ABILITY[]){AB_WAIT}, 1),
                .abilityCount = 1,
                .creatureEffect = LE_ONDTH_JAR_BREAK_GOODIES,
            },
            TG_WEIGHTED_RANDOM,
            {},
            AB_WAIT,
            "The jar shatters into pieces.",
            true,
        };
        break;
        case EN_TUNNEL_WYRM:
        return (Enemy){
            id,
            (CreatureStats){
                .baseStats = (CreatureBaseStats){
                    .name = "Tunnel Wyrm",
                    .tileset = TL_PHOLIDIA,
                    .tileLookupPosition = (Vector2){8,0},
                    .color = maroon,

                    .ticksUntilNextTurn = 0,
                    .currentHealth = 750,
                    .health = 750,
                    .currentStamina = 1200,
                    .stamina = 1200,
                    .staminaRegen = 150,
                    .speed = 120,
                    .defense = 180,
                    .armor = 8,
                    .poise = 0,
                    .critBonus = 500,
                    .critRate = 0,
                    .critCounter = 0,
                    .mastery = 0,
                    .targetPriority = 100,
                },
                .statusEffects = {},
                .encounterStats = CreateEmptyStatBonuses(),
                .itemStats = CreateEmptyStatBonuses(),
                .temporaryStats = {},
                .lingeringEffects = {},
                .abilities = InitAbilities((ABILITY[]){AB_TWYRM_VENOM_SPIT, AB_TWYRM_IMPEDE, AB_TWYRM_CLAMP_DOWN, AB_WAIT}, 4),
                .abilityCount = 4,
                .creatureEffect = LE_ONHIT_TUNNEL_WYRM,
            },
            TG_WEIGHTED_RANDOM,
            {.mastery = 10,},
            AB_WAIT,
            "\0",
        };
        break;
        case EN_SNAPTRAP:
        return (Enemy){
            id,
            (CreatureStats){
                .baseStats = (CreatureBaseStats){
                    .name = "Snaptrap",
                    .tileset = TL_ITEMS,
                    .tileLookupPosition = (Vector2){23,3},
                    .color = gray,

                    .ticksUntilNextTurn = 0,
                    .currentHealth = 1,
                    .health = 1,
                    .currentStamina = 1200,
                    .stamina = 1200,
                    .staminaRegen = 0,
                    .speed = 50,
                    .defense = 0,
                    .armor = 0,
                    .poise = 500,
                    .critBonus = 500,
                    .critRate = 99,
                    .critCounter = 0,
                    .mastery = 100,
                    .targetPriority = 100,
                },
                .statusEffects = {},
                .encounterStats = CreateEmptyStatBonuses(),
                .itemStats = CreateEmptyStatBonuses(),
                .temporaryStats = {},
                .lingeringEffects = {},
                .abilities = InitAbilities((ABILITY[]){AB_WAIT}, 1),
                .abilityCount = 1,
                .creatureEffect = LE_ONHIT_SNAPTRAP,
            },
            TG_WEIGHTED_RANDOM,
            {},
            AB_WAIT,
            "The Snaptrap breaks.",
            true,
        };
        break;
        case EN_TRAPPER:
        return (Enemy){
            id,
            (CreatureStats){
                .baseStats = (CreatureBaseStats){
                    .name = "Trapper",
                    .tileset = TL_JTAD,
                    .tileLookupPosition = (Vector2){1, 5},
                    .color = darkgreen,

                    .ticksUntilNextTurn = 0,
                    .currentHealth = 800,
                    .health = 800,
                    .currentStamina = 800,
                    .stamina = 800,
                    .staminaRegen = 150,
                    .speed = 210,
                    .defense = 280,
                    .armor = 5,
                    .poise = 200,
                    .critBonus = 200,
                    .critRate = 30,
                    .critCounter = 0,
                    .mastery = 50,
                    .targetPriority = 100,
                },
                .statusEffects = {},
                .encounterStats = CreateEmptyStatBonuses(),
                .itemStats = CreateEmptyStatBonuses(),
                .temporaryStats = {},
                .lingeringEffects = {},
                .abilities = InitAbilities((ABILITY[]){AB_TRAPPER_SET_TRAP, AB_TRAPPER_HAZE, AB_TRAPPER_CBOLT, AB_TRAPPER_DBOLT, AB_WAIT}, 5),
                .abilityCount = 5,
                .creatureEffect = LE_NONE,
            },
            TG_WEIGHTED_RANDOM,
            {.mastery = 10,},
            AB_WAIT,
            "\0",
            false,
        };
        break;
        case EN_MANRAT_SAGE:
        return (Enemy){
            id,
            (CreatureStats){
                .baseStats = (CreatureBaseStats){
                    .name = "Manrat Sage",
                    .tileset = TL_PHOLIDIA,
                    .tileLookupPosition = (Vector2){0, 2},
                    .color = gray,
                    .ticksUntilNextTurn = 0,
                    .currentHealth = 1500,
                    .health = 1500,
                    .currentStamina = 700,
                    .stamina = 700,
                    .staminaRegen = 120,
                    .speed = 180,
                    .defense = 260,
                    .armor = 20,
                    .poise = 300,
                    .critBonus = 150,
                    .critRate = 20,
                    .critCounter = 0,
                    .mastery = 0,
                    .targetPriority = 800,
                },
                .statusEffects = {},
                .encounterStats = CreateEmptyStatBonuses(),
                .itemStats = CreateEmptyStatBonuses(),
                .temporaryStats = {},
                .lingeringEffects = {},
                .abilities = InitAbilities((ABILITY[]){AB_MSAGE_STALWART, AB_MSAGE_PUNISH, AB_MSAGE_REINFORCEMENTS, AB_WAIT}, 4),
                .abilityCount = 4,
                .creatureEffect = LE_ONENC_MSAGE_BLOOD_TASTER,
            },
            TG_WEIGHTED_RANDOM,
            {.mastery = 10, .defense = 15,},
            AB_MSAGE_REINFORCEMENTS,
            "The sage gathers all who can still run and disappears into the darkness.",
            false,
        };
        break;
    }
}

void ApplyPerFloorStatBonuses(Enemy* e, char floor)
{
    e->stats.encounterStats.armor += floor * e->statBonusPerFloor.armor;
    e->stats.encounterStats.critBonus += floor * e->statBonusPerFloor.critBonus;
    e->stats.encounterStats.critRate += floor * e->statBonusPerFloor.critRate;
    e->stats.encounterStats.damageMultiplier += floor * e->statBonusPerFloor.damageMultiplier;
    e->stats.encounterStats.defense += floor * e->statBonusPerFloor.defense;
    e->stats.encounterStats.health += floor * e->statBonusPerFloor.health;
    e->stats.encounterStats.mastery += floor * e->statBonusPerFloor.mastery;
    e->stats.encounterStats.poise += floor * e->statBonusPerFloor.poise;
    e->stats.encounterStats.shield += floor * e->statBonusPerFloor.shield;
    e->stats.encounterStats.speed += floor * e->statBonusPerFloor.speed;
    e->stats.encounterStats.stamina += floor * e->statBonusPerFloor.stamina;
    e->stats.encounterStats.staminaRegen += floor * e->statBonusPerFloor.staminaRegen;
    e->stats.encounterStats.targetPriority += floor * e->statBonusPerFloor.targetPriority;
}
