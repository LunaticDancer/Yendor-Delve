#include <stdlib.h>
#include "ability.h"

Ability InitAbility(ABILITY id)
{
    switch(id)
    {
        case AB_WAIT:
        return (Ability)
        {
            id,
            "Wait",
            0,
            AF_TARGETS_SELF,
        };
        case AB_BERSERKER_SWING:
        return (Ability)
        {
            id,
            "Wild Swing",
            100,
            AF_TARGETS_ENEMIES,
        };
        case AB_BERSERKER_BASH:
        return (Ability)
        {
            id,
            "Shield Bash",
            200,
            AF_TARGETS_ENEMIES,
        };
        case AB_BERSERKER_BATTLECRY:
        return (Ability)
        {
            id,
            "Battlecry",
            1,
            AF_TARGETS_SELF,
        };
        case AB_BERSERKER_BRACE:
        return (Ability)
        {
            id,
            "Brace",
            250,
            AF_TARGETS_SELF,
        };
        case AB_ASSASSIN_SLASH:
        return (Ability)
        {
            id,
            "Shiv",
            50,
            AF_TARGETS_ENEMIES,
        };
        case AB_ASSASSIN_PREPARE:
        return (Ability)
        {
            id,
            "Prepare",
            200,
            AF_TARGETS_SELF,
        };
        case AB_ASSASSIN_CONCEAL:
        return (Ability)
        {
            id,
            "Conceal",
            150,
            AF_TARGETS_ALLIES,
        };
        case AB_ASSASSIN_REND:
        return (Ability)
        {
            id,
            "Rend",
            100,
            AF_TARGETS_ENEMIES,
        };
        case AB_DUELIST_LUNGE:
        return (Ability)
        {
            id,
            "Lunge",
            70,
            AF_TARGETS_ENEMIES,
        };
        case AB_DUELIST_OPPORTUNITY:
        return (Ability)
        {
            id,
            "Opportunity",
            100,
            AF_TARGETS_ENEMIES,
        };
        case AB_DUELIST_PARRY:
        return (Ability)
        {
            id,
            "Parry",
            200,
            AF_TARGETS_SELF,
        };
        case AB_DUELIST_BREATH:
        return (Ability)
        {
            id,
            "Steady Breath",
            0,
            AF_TARGETS_SELF,
        };
        case AB_MONK_MEDITATE:
        return (Ability)
        {
            id,
            "Meditate",
            0,
            AF_TARGETS_SELF,
        };
        case AB_MONK_TRUE_STRIKE:
        return (Ability)
        {
            id,
            "True Strike",
            400,
            AF_TARGETS_ENEMIES,
        };
        case AB_MONK_ATTUNEMENT:
        return (Ability)
        {
            id,
            "Attunement",
            400,
            AF_TARGETS_ALLIES,
        };
        case AB_MONK_CLEANSE:
        return (Ability)
        {
            id,
            "Cleanse",
            150,
            AF_TARGETS_ALLIES + AF_TARGETS_ENEMIES,
        };
        case AB_FOLEM_STRIKE:
        return (Ability)
        {
            id,
            "Slam",
            100,
            AF_TARGETS_ENEMIES,
        };
        case AB_FOLEM_EXPUNGE:
        return (Ability)
        {
            id,
            "Expunge",
            0,
            AF_TARGETS_ENEMIES,
        };
        case AB_FOLEM_EPIDERMIZE:
        return (Ability)
        {
            id,
            "Epidermize",
            200,
            AF_TARGETS_ALLIES,
        };
        case AB_FOLEM_CRIPPLE:
        return (Ability)
        {
            id,
            "Cripple",
            300,
            AF_TARGETS_ENEMIES,
        };
        case AB_FOLEM_MEND:
        return (Ability)
        {
            id,
            "Mend",
            200,
            AF_TARGETS_ALLIES,
        };
        case AB_SHAPESHIFTER_SCRATCH:
        return (Ability)
        {
            id,
            "Scratch",
            10,
            AF_TARGETS_ENEMIES,
        };
        case AB_SHAPESHIFTER_TRANSFORM:
        return (Ability)
        {
            id,
            "Transform",
            10,
            AF_TARGETS_ENEMIES,
        };
        case AB_MAGUS_DISINTEGRATE:
        return (Ability)
        {
            id,
            "Disintegrate",
            MAGUS_DISINTEGRATE_COST,
            AF_TARGETS_ENEMIES,
        };
        case AB_MAGUS_ARCANE_BLAST:
        return (Ability)
        {
            id,
            "Arcane Blast",
            MAGUS_ARCANE_BLAST_COST,
            AF_TARGETS_ENEMIES+AF_AOE,
        };
        case AB_MAGUS_TUTOR:
        return (Ability)
        {
            id,
            "Tutor",
            MAGUS_TUTOR_COST,
            AF_TARGETS_ALLIES,
        };
        case AB_MAGUS_SARCOPHAGUS:
        return (Ability)
        {
            id,
            "Sarcophagus",
            MAGUS_SARCOPHAGUS_COST,
            AF_TARGETS_ALLIES,
        };
        case AB_RIPPER_EVISCERATE:
        return (Ability)
        {
            id,
            "Eviscerate",
            200,
            AF_TARGETS_ENEMIES,
        };
        case AB_RIPPER_REND:
        return (Ability)
        {
            id,
            "Rend",
            100,
            AF_TARGETS_ENEMIES,
        };
        case AB_RIPPER_STALK:
        return (Ability)
        {
            id,
            "Stalk",
            150,
            AF_TARGETS_ALLIES,
        };
        case AB_RIPPER_CHASE:
        return (Ability)
        {
            id,
            "Chase",
            100,
            AF_TARGETS_ENEMIES,
        };
        case AB_CULTIST_MADDENING_TOUCH:
        return (Ability)
        {
            id,
            "Maddening Touch",
            150,
            AF_TARGETS_ENEMIES,
        };
        case AB_CULTIST_MANIA:
        return (Ability)
        {
            id,
            "Mania",
            100,
            AF_TARGETS_ALLIES,
        };
        case AB_CULTIST_SUMMON:
        return (Ability)
        {
            id,
            "Summon",
            250,
            AF_TARGETS_ENEMIES,
        };
        case AB_CULTIST_PRAY:
        return (Ability)
        {
            id,
            "Pray",
            50,
            AF_TARGETS_SELF,
        };
        case AB_WOLF_BITE:
        return (Ability)
        {
            id,
            "Bite",
            100,
            AF_TARGETS_ENEMIES,
        };
        case AB_WOLF_HUNT:
        return (Ability)
        {
            id,
            "Hunt",
            150,
            AF_TARGETS_ENEMIES,
        };
        case AB_WOLF_FERAL_AURA:
        return (Ability)
        {
            id,
            "Feral Aura",
            150,
            AF_TARGETS_ENEMIES + AF_TARGETS_ALLIES + AF_AOE,
        };
        case AB_WOLF_PURSUE:
        return (Ability)
        {
            id,
            "Pursue",
            300,
            AF_TARGETS_ENEMIES,
        };
        case AB_GUIDE_RESONANT_STRIKE:
        return (Ability)
        {
            id,
            "Resonant Strike",
            100,
            AF_TARGETS_ENEMIES,
        };
        case AB_GUIDE_HARMONIZE:
        return (Ability)
        {
            id,
            "Harmonize",
            200,
            AF_TARGETS_ALLIES + AF_AOE,
        };
        case AB_GUIDE_DISTRACT:
        return (Ability)
        {
            id,
            "Distract",
            100,
            AF_TARGETS_ALLIES,
        };
        case AB_GUIDE_DANCE_OF_THE_DESPERATE:
        return (Ability)
        {
            id,
            "Dance of the Desperate",
            0,
            AF_TARGETS_ALLIES + AF_AOE,
        };
        case AB_CULTIST_SPAWN_ENROOT:
        return (Ability)
        {
            id,
            "Enroot",
            150,
            AF_TARGETS_ALLIES + AF_AOE,
        };
        case AB_CULTIST_SPAWN_SPORES:
        return (Ability)
        {
            id,
            "Spores",
            150,
            AF_TARGETS_ALLIES + AF_AOE,
        };
        case AB_CULTIST_SPAWN_GROW:
        return (Ability)
        {
            id,
            "Grow",
            50,
            AF_TARGETS_SELF,
        };
        case AB_CULTIST_SPAWN_INVIGORATE:
        return (Ability)
        {
            id,
            "Invigorate",
            100,
            AF_TARGETS_ENEMIES,
        };
        case AB_CULTIST_SPAWN_MIRACLE:
        return (Ability)
        {
            id,
            "Miracle",
            150,
            AF_TARGETS_ENEMIES,
        };
                case AB_BLACK_DRAGON_VITALITY_SAP:
        return (Ability)
        {
            id,
            "Vitality Sap",
            200,
            AF_TARGETS_ENEMIES + AF_AOE,
        };
        case AB_BLACK_DRAGON_VISAGE_OF_DEATH:
        return (Ability)
        {
            id,
            "Visage of Death",
            250,
            AF_TARGETS_ENEMIES,
        };
        case AB_BLACK_DRAGON_DISINTEGRATION_BREATH:
        return (Ability)
        {
            id,
            "Disintegration Breath",
            200,
            AF_TARGETS_ENEMIES,
        };
        case AB_BLACK_DRAGON_CURSE_OF_WITHERING:
        return (Ability)
        {
            id,
            "Withering Curse",
            300,
            AF_TARGETS_ENEMIES + AF_AOE,
        };
        case AB_CAT_WIZARD_ARCANE_BLAST:
        return (Ability)
        {
            id,
            "Arcane Blast",
            100,
            AF_TARGETS_ENEMIES+AF_AOE,
        };
        case AB_CAT_WIZARD_CURSE_OF_MEEK:
        return (Ability)
        {
            id,
            "Curse of Meek",
            100,
            AF_TARGETS_ENEMIES,
        };
        case AB_CAT_WIZARD_HEX_OF_AMBITION:
        return (Ability)
        {
            id,
            "Hex of Ambition",
            100,
            AF_TARGETS_ENEMIES,
        };
        case AB_CAT_WIZARD_THOUSAND_SCRATCHES:
        return (Ability)
        {
            id,
            "A Thousand Scratches",
            100,
            AF_TARGETS_ENEMIES,
        };
        case AB_CAT_WIZARD_CRUSH:
        return (Ability)
        {
            id,
            "Crush",
            100,
            AF_TARGETS_ENEMIES,
        };
        case AB_CAT_WIZARD_ERECT_PILLAR:
        return (Ability)
        {
            id,
            "Build the Resonator",
            100,
            AF_TARGETS_SELF,
        };
        case AB_CAT_WIZARD_PILLAR_ZAP:
        return (Ability)
        {
            id,
            "Zap",
            100,
            AF_TARGETS_ENEMIES,
        };
        case AB_CAT_WIZARD_PILLAR_AMPLIFY:
        return (Ability)
        {
            id,
            "Amplify",
            100,
            AF_TARGETS_ALLIES + AF_AOE,
        };
        case AB_CAT_WIZARD_PILLAR_OVERCLOCK:
        return (Ability)
        {
            id,
            "Turn the Gears",
            100,
            AF_TARGETS_ALLIES + AF_AOE,
        };
        case AB_GREEN_DRAGON_THRUM:
        return (Ability)
        { 
            id, 
            "Thrum", 
            200, 
            AF_TARGETS_ENEMIES + AF_AOE 
        };
        case AB_GREEN_DRAGON_TAIL_SWEEP:
        return (Ability)
        { 
            id, 
            "Tail Sweep", 
            300, 
            AF_TARGETS_ENEMIES + AF_AOE 
        };
        case AB_GREEN_DRAGON_FIRE_BREATH:
        return (Ability)
        { 
            id, 
            "Fire Breath", 
            250, 
            AF_TARGETS_ENEMIES 
        };
        case AB_GREEN_DRAGON_STALK:
        return (Ability)
        { 
            id, 
            "Stalk", 
            150, 
            AF_TARGETS_ENEMIES 
        };
        case AB_MIMIC_CHOMP:
        return (Ability)
        {
            id,
            "Chomp",
            100,
            AF_TARGETS_ENEMIES,
        };
        case AB_MIMIC_IMPALE:
        return (Ability)
        {
            id,
            "Impale",
            120,
            AF_TARGETS_ENEMIES+AF_AOE,
        };
        case AB_MIMIC_PETRIFY:
        return (Ability)
        {
            id,
            "Petrify",
            80,
            AF_TARGETS_ENEMIES,
        };
        case AB_BLOFAEWAR_CUT:
        return (Ability)
        {
            id,
            "Cut",
            40,
            AF_TARGETS_ENEMIES,
        };
        case AB_BLOFAEMYS_INSPIRE:
        return (Ability)
        {
            id,
            "Inspire",
            10,
            AF_TARGETS_ALLIES + AF_AOE,
        };
        case AB_BLOFAEMYS_HASTE:
        return (Ability)
        {
            id,
            "Hasten",
            20,
            AF_TARGETS_ALLIES,
        };
        case AB_BLOFAEMYS_MOCK:
        return (Ability)
        {
            id,
            "Mock",
            5,
            AF_TARGETS_ENEMIES,
        };
        case AB_BLOFAEMYS_HARVEST:
        return (Ability)
        {
            id,
            "Harvest",
            25,
            AF_TARGETS_ENEMIES + AF_AOE + AF_TARGETS_ALLIES,
        };
        case AB_CAUCUBE_NIBBLE:
        return (Ability)
        {
            id,
            "Nibble",
            100,
            AF_TARGETS_ENEMIES,
        };
        case AB_CAUCUBE_SPLIT:
        return (Ability)
        {
            id,
            "Split",
            200,
            AF_TARGETS_SELF,
        };
        case AB_CAUCUBE_METABOLIZE:
        return (Ability)
        {
            id,
            "Metabolize",
            50,
            AF_TARGETS_SELF,
        };
        case AB_TOOFAIRY_SUMMON:
        return (Ability)
        {
            id,
            "Summon",
            80,
            AF_TARGETS_SELF,
        };
        case AB_TOOFAIRY_CALCINIZE:
        return (Ability)
        {
            id,
            "Calcinize",
            250,
            AF_TARGETS_ENEMIES,
        };
        case AB_TOOFAIRY_BONEDUST:
        return (Ability)
        {
            id,
            "Bonedust",
            50,
            AF_TARGETS_ALLIES+AF_AOE,
        };
        case AB_TOOTHOLEM_STRIKE:
        return (Ability)
        {
            id,
            "Strike",
            50,
            AF_TARGETS_ENEMIES,
        };
        case AB_TOOTHOLEM_HARDEN:
        return (Ability)
        {
            id,
            "Harden",
            50,
            AF_TARGETS_SELF,
        };
        case AB_TOOTHOLEM_PROTECT:
        return (Ability)
        {
            id,
            "Protect",
            200,
            AF_TARGETS_ALLIES+AF_AOE,
        };
        case AB_STEVENANT_SIPHON:
        return (Ability)
        {
            id,
            "Siphon",
            100,
            AF_TARGETS_ENEMIES,
        };
        case AB_STEVENANT_PHASING_STRIKE:
        return (Ability)
        {
            id,
            "Phasing Strike",
            80,
            AF_TARGETS_ENEMIES,
        };
        case AB_STEVENANT_ECTOPLASMIC_MANIFESTATION:
        return (Ability)
        {
            id,
            "Ectoplasmic Manifestation",
            100,
            AF_TARGETS_SELF,
        };
        case AB_BANDIT_STRONGMAN_SLAM:
        return (Ability)
        {
            id,
            "Crushing Slam",
            100,
            AF_TARGETS_ENEMIES,
        };
        case AB_BANDIT_JESTER_MOCK:
        return (Ability)
        {
            id,
            "Mock",
            100,
            AF_TARGETS_ENEMIES,
        };
        case AB_BANDIT_JESTER_BACKFLIP:
        return (Ability)
        {
            id,
            "Backflip",
            100,
            AF_TARGETS_SELF,
        };
        case AB_BANDIT_JESTER_PRANK:
        return (Ability)
        {
            id,
            "Prank",
            100,
            AF_TARGETS_ENEMIES,
        };
        case AB_BANDIT_CUTPURSE_SHIV:
        return (Ability)
        {
            id,
            "Shiv",
            100,
            AF_TARGETS_ENEMIES,
        };
        case AB_BANDIT_CUTPURSE_DISCOMBOBULATE:
        return (Ability)
        {
            id,
            "Discombobulate",
            100,
            AF_TARGETS_ENEMIES,
        };
        case AB_BANDIT_CUTPURSE_INVIGORATING_SMOKE:
        return (Ability)
        {
            id,
            "Invigorating Smoke",
            100,
            AF_AOE + AF_TARGETS_ALLIES,
        };
        case AB_GORLAK_FLURRY:
        return (Ability)
        {
            id,
            "Majestic Flurry",
            70,
            AF_TARGETS_ENEMIES,
        };
        case AB_GORLAK_CLAP:
        return (Ability)
        {
            id,
            "Thunderous Clap",
            80,
            AF_TARGETS_ENEMIES + AF_AOE,
        };
        case AB_GORLAK_EQUIP:
        return (Ability)
        {
            id,
            "Equip",
            200,
            AF_TARGETS_SELF,
        };
        case AB_GORLAK_POSE:
        return (Ability)
        {
            id,
            "Heroic Pose",
            150,
            AF_TARGETS_SELF,
        };
        case AB_ICE_ELEMENTAL_FREEZE:
        return (Ability)
        {
            id,
            "Freeze",
            150,
            AF_TARGETS_ENEMIES,
        };
        case AB_ICE_ELEMENTAL_SHARDS:
        return (Ability)
        {
            id,
            "Ice Shards",
            150,
            AF_TARGETS_ENEMIES,
        };
        case AB_ICE_ELEMENTAL_AURA:
        return (Ability)
        {
            id,
            "Chilling Aura",
            200,
            AF_TARGETS_ENEMIES + AF_AOE,
        };
        case AB_FIRE_ELEMENTAL_FIREBALL:
        return (Ability)
        {
            id,
            "Fireball",
            200,
            AF_TARGETS_ENEMIES,
        };
        case AB_FIRE_ELEMENTAL_FLARE:
        return (Ability)
        {
            id,
            "Flare Up",
            150,
            AF_TARGETS_SELF,
        };
        case AB_FIRE_ELEMENTAL_INFERNO:
        return (Ability)
        {
            id,
            "Inferno",
            250,
            AF_TARGETS_ENEMIES + AF_AOE
        };
	    case AB_MANRAT_RALLYING_ASSAULT:
        return (Ability)
        {
            id,
            "Rallying Assault",
            70,
            AF_TARGETS_ENEMIES
        };
	    case AB_MANRAT_STRUGGLE:
        return (Ability)
        {
            id,
            "Struggle",
            100,
            AF_TARGETS_ENEMIES + AF_AOE
        };
	    case AB_MANRAT_PINPOINT:
        return (Ability)
        {
            id,
            "Pinpoint",
            180,
            AF_TARGETS_ENEMIES
        };
        case AB_FROG_DEVOUR:
        return (Ability)
        {
            id,
            "Devour",
            600,
            AF_TARGETS_ENEMIES,
        };
        case AB_FROG_STOMP:
        return (Ability)
        {
            id,
            "Stomp",
            150,
            AF_TARGETS_ENEMIES
        };
        case AB_FROG_SING:
        return (Ability)
        {
            id,
            "Frogsong",
            350,
            AF_TARGETS_ALLIES + AF_AOE
        };
        case AB_FROG_FLY_BUZZ:
        return (Ability)
        {
            id,
            "Buzz",
            50,
            AF_TARGETS_ENEMIES
        };
        case AB_FROG_FLY_STINK:
        return (Ability)
        {
            id,
            "Stink",
            50,
            AF_TARGETS_ENEMIES
        };
        case AB_QPIG_ROB:
        return (Ability)
        {
            id,
            "Rob",
            50,
            AF_TARGETS_ENEMIES
        };
        case AB_QPIG_TACKLE:
        return (Ability)
        {
            id,
            "Tackle",
            50,
            AF_TARGETS_ENEMIES
        };
        case AB_QPIG_SPRINT:
        return (Ability)
        {
            id,
            "Sprint",
            70,
            AF_TARGETS_SELF
        };
		case AB_TWYRM_VENOM_SPIT:
        return (Ability)
        {
            id,
            "Venom Spit",
            60,
            AF_TARGETS_ENEMIES
        };
		case AB_TWYRM_IMPEDE:
        return (Ability)
        {
            id,
            "Impede",
            80,
            AF_TARGETS_ENEMIES
        };
		case AB_TWYRM_CLAMP_DOWN:
        return (Ability)
        {
            id,
            "Clamp Down",
            50,
            AF_TARGETS_ENEMIES
        };
        case AB_TRAPPER_SET_TRAP:
        return (Ability)
        {
            id,
            "Set Trap",
            20,
            AF_TARGETS_SELF
        };
        case AB_TRAPPER_HAZE:
        return (Ability)
        {
            id,
            "Dazzling Haze",
            60,
            AF_AOE + AF_TARGETS_ENEMIES
        };
        case AB_TRAPPER_CBOLT:
        return (Ability)
        {
            id,
            "Chaos Bolt",
            60,
            AF_TARGETS_ENEMIES
        };
        case AB_TRAPPER_DBOLT:
        return (Ability)
        {
            id,
            "Devastating Bolt",
            70,
            AF_TARGETS_ENEMIES
        };
        case AB_MSAGE_STALWART:
        return (Ability)
        {
            id,
            "Stalwart",
            80,
            AF_AOE + AF_TARGETS_ALLIES
        };
        case AB_MSAGE_PUNISH:
        return (Ability)
        {
            id,
            "Punish",
            50,
            AF_TARGETS_ENEMIES
        };
        case AB_MSAGE_REINFORCEMENTS:
        return (Ability)
        {
            id,
            "Reinforcements",
            100,
            AF_TARGETS_SELF
        };
    }
}

bool DoesAbilityHaveFlag(Ability ab, enum ABILITY_FLAGS flag)
{
	return (ab.abilityFlags & (char)flag) != 0;
}
