#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "creature.h"
#include "state.h"
#include "colors.h"
#include "drawing.h"
#include "audio.h"

extern struct AppState appState;
extern ITEM_ID itemPoolTier1[];
extern ITEM_ID itemPoolTier2[];

StatBonuses CreateEmptyStatBonuses()
{
    return (StatBonuses){
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
    };
}

void EmptyStatDebuffs(CreatureStats *_creature)
{
    for (int i = 0; i < STAT_DEBUFFS; i++)
    {
        _creature->temporaryStats[i] = (StatDebuff){
            0,
            CreateEmptyStatBonuses(),
        };
    }
}

void ApplyStatDebuff(CreatureStats *c, StatDebuff d)
{
    char index = -1;
    short lowestDuration = d.tickDuration;
    for (int i = 0; i < STAT_DEBUFFS; i++)
    {
        if (c->temporaryStats[i].tickDuration > lowestDuration)
            continue;
        index = i;
        lowestDuration = c->temporaryStats[i].tickDuration;
    }
    if (index == -1)
        return;
    c->temporaryStats[index] = d;
    c->encounterStats.armor += d.debuff.armor;
    c->encounterStats.critBonus += d.debuff.critBonus;
    c->encounterStats.critRate += d.debuff.critRate;
    c->encounterStats.damageMultiplier += d.debuff.damageMultiplier;
    c->encounterStats.defense += d.debuff.defense;
    c->encounterStats.health += d.debuff.health;
    c->encounterStats.mastery += d.debuff.mastery;
    c->encounterStats.shield += d.debuff.shield;
    c->encounterStats.speed += d.debuff.speed;
    c->encounterStats.stamina += d.debuff.stamina;
    c->encounterStats.staminaRegen += d.debuff.staminaRegen;
    c->encounterStats.targetPriority += d.debuff.targetPriority;
}

void EmptyLingeringEffects(CreatureStats *c)
{
    for (int i = 0; i < LINGERING_EFFECTS; i++)
    {
        c->lingeringEffects[i].effectId = LE_NONE;
        c->lingeringEffects[i].triggerLimit = 0;
        c->lingeringEffects[i].tickDuration = 0;
    }
}

void ApplyLingeringEffect(CreatureStats *c, LingeringEffect l)
{
    short shortestTicks = 9999;
    char shortestIndex = 0;
    char matchingIndex = -1;

    for (int i = 0; i < LINGERING_EFFECTS; i++)
    {
        if(c->lingeringEffects[i].isPermanent) continue;
        if (c->lingeringEffects[i].effectId == l.effectId)
        {
            matchingIndex = i;
        }
        if (c->lingeringEffects[i].tickDuration < shortestTicks)
        {
            shortestTicks = c->lingeringEffects[i].tickDuration;
            shortestIndex = i;
        }
    }

    if (matchingIndex != -1)
    {
        c->lingeringEffects[matchingIndex] = l;
    }
    else
    {
        c->lingeringEffects[shortestIndex] = l;
    }
}

void ProgressLingeringEffects(CreatureStats *c, short t)
{
    for (int i = 0; i < LINGERING_EFFECTS; i++)
    {
        if (c->lingeringEffects[i].effectId == LE_NONE)
            continue;

        c->lingeringEffects[i].tickDuration -= t;
        if (c->lingeringEffects[i].tickDuration < 1 && c->lingeringEffects[i].triggerLimit < 1 && c->lingeringEffects[i].isPermanent == false)
        {
            ShowLingeringEffectPassedMessage(c, c->lingeringEffects[i].effectId);
            c->lingeringEffects[i].effectId = LE_NONE;
        }
    }
}

void ShowLingeringEffectPassedMessage(CreatureStats* c, LINGERING_EFFECT e)
{
    if((*c).baseStats.currentHealth <= 0) return;

    char *message;
    switch(e)
    {
        case LE_ONHIT_WOLF_BITE:
        message = CombineStrings((*c).baseStats.name, "'s bite mark stops itching.");
        AddMessageToFeed(message);
        case LE_ONABIL_BLACK_DRAGON_CURSE:
        message = CombineStrings((*c).baseStats.name, " is finally free of the Withering Curse.");
        AddMessageToFeed(message);
        break;
    }
}

char* GetLingeringEffectDescription(LINGERING_EFFECT e)
{
    switch(e)
    {
        case LE_AMULET_OF_YENDOR: return "Whoever holds it is an equal to Gods.";
        case LE_ONABIL_COMFORTABLE_SHOES: return "When using an ability, regain 50 stamina.";
        case LE_ONABIL_WANDERER_HAT: return "When using an ability, gain half of the Stamina spent as Shield.";
        case LE_ONABIL_LIVING_CHAINMAIL: return "When using an ability, gain 30 Defense.";
        case LE_ONABIL_ASSASSIN_SHOES: return "When using Wait, gain 100 Crit Progress.";
        case LE_ONABIL_SCRYER_BALL: return "The sole target of your ability gains 241 Untargetable.";
        case LE_ONABIL_ANTLER_HELMET: return "When using an ability which targets only allies, gain 30 Mastery.";
        case LE_ONABIL_MASTER_ROBE: return "When targetting allies, transfer your Crit Progress to them.";
        case LE_ONABIL_TRUMPET: return "When using an ability, gain 50 Target Priority.";
        case LE_ONABIL_BLACK_DRAGON_CURSE: return "When using an ability, take Pain and Exhaustion equal to its Stamina cost.";
        case LE_ONATT_HAMMER_OF_GLORY: return "When attacking, apply 20 Pain and Exhaust.";
        case LE_ONATT_BALL_ON_CHAIN: return "When attacking, delay the target's turn by 100 moments.";
        case LE_ONATT_MORNINGSTAR: return "When attacking, apply 20 Bleed.";
        case LE_ONATT_WARPICK: return "When attacking, reduce the target's Defense by 15.";
        case LE_ONATT_MALEVOLENCE: return "When attacking, apply all the negative status you carry.";
        case LE_ONATT_KNIFE_OF_EVIL: return "When attacking, force the target to attack one of its allies.";
        case LE_ONDTH_VENGEFUL_SPIRIT: return "On death, deal 1000 unavoidable damage to opposite enemy.";
        case LE_ONDTH_ANCIENT_ROOTS: return "On death, return with 55\% of your health, then permanently destroy this item.";
        case LE_ONENC_COIN: return "At the start of combat, you move first.";
        case LE_ONENC_ILLUSION_PROTECT: return "At the start of combat, you gain 1 Protection.";
        case LE_ONENC_BELT_HOLSTER: return "At the start of combat, copy your weapon's properties.";
        case LE_RPLDMG_ROSE_SIGNET: return "Instead of dealing damage, apply half that much unavoidable Bleed.";
        case LE_ONHIT_PENITENT_MAIL: return "When hit, gain 2 Bleed and 10 Speed.";
        case LE_ONHIT_CRYSTAL_MAIL: return "When hit, this item loses 1 Armour permanently.";
        case LE_ONHIT_FOOT_FUNGUS: return "When hit, Pray.";
        case LE_ONHIT_IRON_KISS: return "When hit, return damage equal to your Mastery.";
        case LE_ONHIT_PILLORY: return "When hit, give all allies +25 Mastery.";        
        case LE_ONHIT_BLACK_DRAGON: return "Damage accumulates between turns. At 1000, explode for damage equal to Mastery to all others and heal for 1500.";
        case LE_ONTURN_AMBROSIA: return "You're always confused.";
        default: return NULL;
    }
}

void HandleOnHitEffects(CreatureStats *c, short damage, CreatureStats *caster)
{
    char strnum[8];
    char *message;
    short primaryValue;
    for (int i = 0; i < LINGERING_EFFECTS; i++)
    {
        if (c->lingeringEffects[i].effectId == LE_NONE)
            continue;
        switch (c->lingeringEffects[i].effectId)
        {
        case LE_ONHIT_DUELIST_PARRY:
            primaryValue = ((40 + (c->baseStats.mastery + c->encounterStats.mastery + c->itemStats.mastery) * 0.5)) * CalculateEffectAmplification(c, true);
            sprintf(strnum, "%d", primaryValue);
            message = CombineStrings((*c).baseStats.name, " parries the attack, gaining ");
            message = CombineStrings(message, strnum);
            message = CombineStrings(message, " Speed and applying ");
            message = CombineStrings(message, strnum);
            message = CombineStrings(message, " Pain to the assailant.");
            AddMessageToFeed(message);
            c->encounterStats.speed = MIN(10000, c->encounterStats.speed + primaryValue);
            if(caster != NULL)
                ApplyStatusEffect(caster, SE_PAIN, primaryValue,true);
            break;
        case LE_ONHIT_WOLF_BITE:
            primaryValue = c->lingeringEffects[i].storedValue;
            sprintf(strnum, "%d", CalculateStatusEffectValue(c, primaryValue, false));
            message = CombineStrings((*c).baseStats.name, "'s bite mark itches, causing ");
            message = CombineStrings(message, strnum);
            message = CombineStrings(message, " Berserk.");
            AddMessageToFeed(message);
                ApplyStatusEffect(c, SE_BERSERK, primaryValue,false);
            break;
        case LE_ONHIT_PENITENT_MAIL:
            if(caster == NULL) break;
            message = CombineStrings("The impact of the blow causes the thorns inside ", (*c).baseStats.name);
            message = CombineStrings(message, "'s armor to puncture them, applying 2 Bleed and sobering them with 10 additional Speed.");
            AddMessageToFeed(message);
            c->encounterStats.speed += 10;
            ApplyStatusEffect(c, SE_BLEED, 2,true);
            break;
        case LE_ONHIT_CRYSTAL_MAIL:
            AddMessageToFeed("The Crystal Mail chips and shatters, losing 1 Armour.");
            c->itemStats.armor -= 1;
            for(int j = 0; j < 3; j++)
            {
                if(&appState.stateData.gameState.playerTeam[j].stats == c)
                appState.stateData.gameState.playerTeam[j].items[1].statBonuses.armor -= 1;
            }
            break;
        case LE_ONHIT_FOOT_FUNGUS:
            CreatureStats footFungusDummy;
            footFungusDummy.baseStats.name = "The fungal colony, distressed by its host's hurt,";
            footFungusDummy.baseStats.mastery = c->baseStats.mastery + c->encounterStats.mastery + c->itemStats.mastery - 50;
            CastAbility(AB_CULTIST_PRAY,0,&footFungusDummy,(CreatureStats *[0]){}, 0);
            break;
        case LE_ONHIT_IRON_KISS:
            if (caster && caster != c && c->baseStats.currentHealth > 0){
                int totaldamage = (GET_SCALING(c, mastery) * GetDamageMult(c) * CalculateEffectAmplification(caster, true));
                message = CombineStrings((*c).baseStats.name, " retaliates with the Iron Kiss, dealing ");
                sprintf(strnum, "%d", CalculateDamage(totaldamage, caster));
                message = CombineStrings(message, strnum);
                message = CombineStrings(message, " damage back to ");
                message = CombineStrings(message, caster->baseStats.name);
                message = CombineStrings(message, ".");
                AddMessageToFeed(message);

                AddCreatureToFlicker(caster);
                DealDamage(totaldamage, caster, false, c);
            }
            break;
        case LE_ONHIT_PILLORY:
            message = CombineStrings((*c).baseStats.name, "'s allies gain 25 Mastery.");
            AddMessageToFeed(message);
            for(int j = 0; j < 3; j++)
            {
                if(&appState.stateData.gameState.playerTeam[j].stats != c)
                appState.stateData.gameState.playerTeam[j].stats.encounterStats.mastery += 25;
            }
            break;
        case LE_ONHIT_TUNNEL_WYRM:
            if(damage < 100) break;
                message = CombineStrings("Startled by the powerful attack, ", (*c).baseStats.name);
                message = CombineStrings(message, " retreats into its hole. Its next turn is delayed by 200 moments and it is applied 1 Protection and 30 Berserk.");
                AddMessageToFeed(message);
                c->baseStats.ticksUntilNextTurn += 200;
                ApplyStatusEffect(c, SE_PROTECTION, 1,true);
                ApplyStatusEffect(c, SE_BERSERK, 30,true);
            break;
        case LE_ONHIT_SNAPTRAP:
            if (caster && caster != c && c->baseStats.currentHealth <= 0){
                int totaldamage = (GET_SCALING(c, mastery) * 2 * GetDamageMult(c) * CalculateEffectAmplification(caster, true));
                
                message = CombineStrings((*c).baseStats.name, " snaps shut, dealing ");
                sprintf(strnum, "%d", CalculateDamage(totaldamage, caster));
                message = CombineStrings(message, strnum);
                message = CombineStrings(message, " damage to ");
                message = CombineStrings(message, caster->baseStats.name);
                message = CombineStrings(message, ".");
                AddMessageToFeed(message);

                AddCreatureToFlicker(caster);
                DealDamage(totaldamage, caster, false, c);
            }
            break;
        case LE_ONHIT_GREEN_DRAGON:
            c->baseStats.ticksUntilNextTurn -= damage;
            c->encounterStats.defense += 10;
            AddMessageToFeed(CombineStrings(c->baseStats.name, " becomes irritated, gaining 10 Defense and shortening the wait until its next turn."));
            break;
        case LE_ONHIT_BLACK_DRAGON:
            c->lingeringEffects[i].storedValue += damage;
            if (c->lingeringEffects[i].storedValue >= 1000)
            {
                c->lingeringEffects[i].storedValue = 0;
                sprintf(strnum, "%d", GET_SCALING(c, mastery));
                message = CombineStrings(c->baseStats.name, "'s black heart goes into overdrive, exploding with a life-perverting force! It heals for 1500 Health and deals ");
                message = CombineStrings(message, strnum);
                message = CombineStrings(message, " damage to everything else.");
                AddMessageToFeed(message);
                for (int j = 0; j < 3; j++)
                {
                    if (&appState.stateData.gameState.playerTeam[j].stats != c && appState.stateData.gameState.playerTeam[j].stats.baseStats.currentHealth > 0)
                        DealDamage(GET_SCALING(c, mastery), &appState.stateData.gameState.playerTeam[j].stats, false, c);
                    if (appState.stateData.gameState.stateData.battleState.enemies[j].stats.baseStats.currentHealth > 0 && &appState.stateData.gameState.stateData.battleState.enemies[j].stats != c)
                        DealDamage(GET_SCALING(c, mastery), &appState.stateData.gameState.stateData.battleState.enemies[j].stats, false, c);
                }
                c->baseStats.currentHealth += 1500;
                if (c->baseStats.currentHealth > GET_SCALING(c, health))
                    c->baseStats.currentHealth = GET_SCALING(c, health);
            }
            else
            {
                sprintf(strnum, "%d", 1000 - c->lingeringEffects[i].storedValue - 1);
                message = CombineStrings("The Dragon's monstrous heart begins to beat faster. It can take at most ", strnum);
                message = CombineStrings(message, " more damage before something calamitous happens.");
                AddMessageToFeed(message);
            }
            break;
        }
    }
}

void HandleOnAttackEffects(CreatureStats *c, short damage, CreatureStats *caster)
{
    if(caster == NULL) return;
    char strnum[8];
    char *message;
    short primaryValue;
    for (int i = 0; i < LINGERING_EFFECTS; i++)
    {
        if (caster->lingeringEffects[i].effectId == LE_NONE)
            continue;
        switch (caster->lingeringEffects[i].effectId)
        {
            case LE_ONATT_HAMMER_OF_GLORY:
                sprintf(strnum, "%d", CalculateStatusEffectValue(c, 20, false));
                message = CombineStrings("The magical hammer applies ", strnum);
                message = CombineStrings(message, " Pain through the power of flame and ");
                message = CombineStrings(message, strnum);
                message = CombineStrings(message, " Exhaust through the power of frost.");
                AddMessageToFeed(message);
                ApplyStatusEffect(c, SE_PAIN, 20,false);
                ApplyStatusEffect(c, SE_EXHAUSTION, 20,false);
                break;
            case LE_ONATT_BALL_ON_CHAIN:
                AddMessageToFeed("The Ball on Chain swings with the attack, hitting the target, stunning them for 100 moments and delaying their turn.");
                c->baseStats.ticksUntilNextTurn += 100;
                break;
            case LE_ONATT_MORNINGSTAR:
                sprintf(strnum, "%d", CalculateStatusEffectValue(c, 20, false));
                message = CombineStrings("The spike-covered ball of the Morningstar mauls its target, applying ", strnum);
                message = CombineStrings(message, " Bleed.");
                AddMessageToFeed(message);
                ApplyStatusEffect(c, SE_BLEED, 20,false);
                break;
            case LE_ONATT_WARPICK:
                AddMessageToFeed("The warpick chips away at the target, reducing their Defense by 15.");
                c->encounterStats.defense -= 15;
                break;
            case LE_ONATT_MALEVOLENCE:
                message = CombineStrings("As ", (*caster).baseStats.name);
                message = CombineStrings(message, " puts all their hatred into the swing, it carries with it all the afflictions they carry.");
                AddMessageToFeed(message);
                ApplyStatusEffect(c, SE_BLEED, caster->statusEffects[SE_BLEED],false);
                ApplyStatusEffect(c, SE_EXHAUSTION, caster->statusEffects[SE_EXHAUSTION],false);
                ApplyStatusEffect(c, SE_BERSERK, caster->statusEffects[SE_BERSERK],false);
                ApplyStatusEffect(c, SE_PAIN, caster->statusEffects[SE_PAIN],false);
                break;
            case LE_ONATT_KNIFE_OF_EVIL:
            {
                appState.stateData.gameState.karmicBalance -= 1;
                char allyCandidates[3];
                char allyCount = 0;
                for (int j = 0; j < 3; j++)
                {
                    if (appState.stateData.gameState.stateData.battleState.enemies[j].stats.baseStats.currentHealth <= 0) continue;
                    allyCandidates[allyCount++] = j;
                }
                if (allyCount == 0)
                {
                    message = CombineStrings("The Knife of Evil twists ", c->baseStats.name);
                    message = CombineStrings(message, "'s mind, but there is no ally left standing.");
                    AddMessageToFeed(message);
                    break;
                }
                int chosenAlly = allyCandidates[rand() % allyCount];

                Ability chosenAbility = {0};
                bool foundAbility = false;
                int matchingCount = 0;
                for (int k = 0; k < (*c).abilityCount; k++)
                {
                    if (!DoesAbilityHaveFlag((*c).abilities[k], AF_TARGETS_ENEMIES)) continue;
                    matchingCount++;
                    if (rand() % matchingCount == 0)
                    {
                        chosenAbility = (*c).abilities[k];
                        foundAbility = true;
                    }
                }
                if (!foundAbility)
                {
                    message = CombineStrings("The Knife of Evil twists ", c->baseStats.name);
                    message = CombineStrings(message, "'s mind, but they are incapable of harm.");
                    AddMessageToFeed(message);
                    break;
                }

                message = CombineStrings("The Knife of Evil twists the mind of ", c->baseStats.name);
                message = CombineStrings(message, ", forcing them to use ");
                message = CombineStrings(message, chosenAbility.name);
                message = CombineStrings(message, " against their own ally!");
                AddMessageToFeed(message);

                CreatureStats *forcedTargets[1];
                forcedTargets[0] = &appState.stateData.gameState.stateData.battleState.enemies[chosenAlly].stats;
                AddCreatureToFlicker(forcedTargets[0]);
                CastAbility(chosenAbility.abilityId, 0, c, forcedTargets, 1);
                break;
            }
        }
    }
}

void HandleStartOfTurnEffects(CreatureStats* c)
{
    char strnum[8];
    char *message;
    short primaryValue;
    for (int i = 0; i < LINGERING_EFFECTS; i++)
    {
        if (c->lingeringEffects[i].effectId == LE_NONE)
            continue;
        switch (c->lingeringEffects[i].effectId)
        {
            case LE_ONTURN_AMBROSIA:
                ApplyStatusEffect(c, SE_CONFUSION, 1,true);
                break;
            case LE_ONABIL_CAT_WIZARD_PILLAR:
                if(rand()%10 != 0) break;
                switch(rand()%3)
                {
                    case 0: AddMessageToFeed("The enchanted pillar emits speech from its crystal: \"You're not welcome in our oasis.\""); break;
                    case 1: AddMessageToFeed("The enchanted pillar emits speech from its crystal: \"Turn back or I will kill you.\""); break;
                    case 2: AddMessageToFeed("The enchanted pillar emits speech from its crystal: \"You tresspass where you don't belong, typical for your kind.\""); break;
                }
                break;
            case LE_ONHIT_BLACK_DRAGON:
                c->lingeringEffects[i].storedValue = 0;
                AddMessageToFeed("The dragon's heartbeat calms down.");
                break;
            case LE_ONABIL_BLACK_DRAGON_CURSE:
                AddMessageToFeed("The Withering Curse lingers...");
                break;
        }
    }
}

void HandleStartOfCombatEffects(CreatureStats* c)
{
    char strnum[8];
    char *message;
    short primaryValue;
    for (int i = 0; i < LINGERING_EFFECTS; i++)
    {
        if (c->lingeringEffects[i].effectId == LE_NONE)
            continue;
        switch (c->lingeringEffects[i].effectId)
        {
            case LE_ONENC_COIN:
            message = CombineStrings("The coin's charm of luck allows ",c->baseStats.name);
            message = CombineStrings(message, " to act first.");
            AddMessageToFeed(message);
            c->baseStats.ticksUntilNextTurn = 0;
            break;

            case LE_ONENC_ILLUSION_PROTECT:
            message = CombineStrings(c->baseStats.name, "'s armor swirls in a strange pattern, granting 1 Protection.");
            AddMessageToFeed(message);
                ApplyStatusEffect(c, SE_PROTECTION, 1,false);
            break;

            case LE_ONENC_BELT_HOLSTER:
            int dual_wielder_index = -1;
                // find the bearer's index
                for (int ii = 0; ii < 3; ii++) {
                    if (&appState.stateData.gameState.playerTeam[ii].stats == c) {
                        dual_wielder_index = ii;
                        break;
                    }
                }
            Item copied_weapon = appState.stateData.gameState.playerTeam[dual_wielder_index].items[3];
            
            appState.stateData.gameState.playerTeam[dual_wielder_index].stats.encounterStats.armor += copied_weapon.statBonuses.armor;
            appState.stateData.gameState.playerTeam[dual_wielder_index].stats.encounterStats.critBonus += copied_weapon.statBonuses.critBonus;
            appState.stateData.gameState.playerTeam[dual_wielder_index].stats.encounterStats.critRate += copied_weapon.statBonuses.critRate;
            appState.stateData.gameState.playerTeam[dual_wielder_index].stats.encounterStats.damageMultiplier += copied_weapon.statBonuses.damageMultiplier;
            appState.stateData.gameState.playerTeam[dual_wielder_index].stats.encounterStats.defense += copied_weapon.statBonuses.defense;
            appState.stateData.gameState.playerTeam[dual_wielder_index].stats.encounterStats.health += copied_weapon.statBonuses.health;
            appState.stateData.gameState.playerTeam[dual_wielder_index].stats.encounterStats.mastery += copied_weapon.statBonuses.mastery;
            appState.stateData.gameState.playerTeam[dual_wielder_index].stats.encounterStats.poise += copied_weapon.statBonuses.poise;
            appState.stateData.gameState.playerTeam[dual_wielder_index].stats.encounterStats.speed += copied_weapon.statBonuses.speed;
            appState.stateData.gameState.playerTeam[dual_wielder_index].stats.encounterStats.stamina += copied_weapon.statBonuses.stamina;
            appState.stateData.gameState.playerTeam[dual_wielder_index].stats.encounterStats.staminaRegen += copied_weapon.statBonuses.staminaRegen;
            appState.stateData.gameState.playerTeam[dual_wielder_index].stats.encounterStats.targetPriority += copied_weapon.statBonuses.targetPriority;
            
            // Copy triggered abilities
            LingeringEffect le;
            le.effectId = copied_weapon.triggerAbility;
            le.isPermanent = true;
            ApplyLingeringEffect(&(*c), le);

            if (copied_weapon.itemId != ITEM_NONE) {
                message = CombineStrings(c->baseStats.name, " pulls out a second ");
                message = CombineStrings(message, copied_weapon.name);
                message = CombineStrings(message, ".");
                AddMessageToFeed(message);
            }
            break;

            case LE_ONENC_SOFUS_ITEM:
            appState.stateData.gameState.karmicBalance -= 1;
            break;

            case LE_ONENC_MSAGE_BLOOD_TASTER:
            bool has_blood = false;
            for (int j = 0; j < INVENTORY_SIZE; j++)
            {
		        if (appState.stateData.gameState.inventory[j].itemId != ITEM_MANRAT_BLOOD)
			        continue;
                has_blood = true;
		        return;
	        }
            if (has_blood == true)
            {
                message = CombineStrings(c->baseStats.name, " smells blood on the party's weapons.");
                AddMessageToFeed(message);
                ApplyStatusEffect(c, SE_BERSERK, 50, false);
            }
            break;
        }
    }
}

void HandleOnDeathEffects(CreatureStats *c)
{
    // Death sound
    PlaySFX(SFX_DEATH);

    char strnum[8];
    char *message;
    short primaryValue;
    for (int i = 0; i < LINGERING_EFFECTS; i++)
    {
        if (c->lingeringEffects[i].effectId == LE_NONE)
            continue;
        switch (c->lingeringEffects[i].effectId)
        {
            case LE_ONDTH_VENGEFUL_SPIRIT:
            for(int j = 0; j < 3; j++)
            {
                if(&appState.stateData.gameState.playerTeam[j].stats != c) continue;
                message = CombineStrings("The Vengeful Spirit rushes at ", appState.stateData.gameState.stateData.battleState.enemies[2-j].stats.baseStats.name);
                message = CombineStrings(message, " furiously, dealing 1000 unavoidable damage.");
                AddMessageToFeed(message);
                DealDamage(1000, &appState.stateData.gameState.stateData.battleState.enemies[2-j].stats, true, NULL);
            }
            break;
            case LE_ONDTH_JAR_BREAK_GOODIES:
                Item jarBreakItem = InitItem(itemPoolTier1[rand() % ITEM_POOL_TIER_ONE_SIZE]);
                message = CombineStrings("Out of the jar drops ", jarBreakItem.name);
                message = CombineStrings(message, "! You swiftly pick it up and add it to your shared inventory.");
                AddItemToInventory(jarBreakItem);
                AddMessageToFeed(message);
            break;
            case LE_ONDTH_ANCIENT_ROOTS:
                // heal to 55%
                c->baseStats.currentHealth = GET_SCALING(c, health) * .55;
                if (c->baseStats.currentHealth <= 0) {c->baseStats.currentHealth = 1;} // Magus deserves better than this
                
                // destroy the root
                int root_bearer_index = -1;
                // find the bearer's index
                for (int ii = 0; ii < 3; ii++) {
                    if (&appState.stateData.gameState.playerTeam[ii].stats == c) {
                        root_bearer_index = ii;
                        break;
                    }
                }
                // remove item for real starting with its abilities. Yes this is all just copied from the Quickpig's rob ability
                int broken_item_slot = 2;
                Item removedItemExample = InitItem(appState.stateData.gameState.playerTeam[root_bearer_index].items[broken_item_slot].itemId);
                for (int ii = 0; ii < LINGERING_EFFECTS; ii++)
                { 
                    if (removedItemExample.triggerAbility == c->lingeringEffects[ii].effectId) {
                        c->lingeringEffects[ii].effectId = LE_NONE;
                        c->lingeringEffects[ii].triggerLimit = 0;
                        c->lingeringEffects[ii].tickDuration = 0;
                        break;
                    }
                }
                // remove stats and the actual item
                appState.stateData.gameState.playerTeam[root_bearer_index].items[broken_item_slot].itemId = ITEM_NONE;
                UnequipItem(&appState.stateData.gameState.playerTeam[root_bearer_index], broken_item_slot);


                message = CombineStrings("The ancient root revives ", c->baseStats.name);
                message = CombineStrings(message, ", breaking in the process.");
                AddMessageToFeed(message);
            break;
            case LE_ONDTH_MANRAT:
            Item blood = InitItem(ITEM_MANRAT_BLOOD);
            bool hasAllies = false;
            AddItemToInventory(blood);
            for(int j = 0; j < 3; j++)
            {
                if(appState.stateData.gameState.stateData.battleState.enemies[j].stats.baseStats.currentHealth < 1) continue;
                appState.stateData.gameState.stateData.battleState.enemies[j].stats.statusEffects[SE_BERSERK]+=100;
                appState.stateData.gameState.stateData.battleState.enemies[j].stats.baseStats.ticksUntilNextTurn = 0;
                hasAllies = true;
            }
            if(hasAllies == false) continue;
            message = CombineStrings((*c).baseStats.name, "'s death is avenged by its remaining allies, who gain 100 Berserk and immediately take a turn.");
            AddMessageToFeed(message);
            break;
        }
    }
    
    // Ripper reset
    for(int i = 0; i<3;i++)
    {
        if(appState.stateData.gameState.playerTeam[i].characterId != CHAR_RIPPER) continue;
        if(appState.stateData.gameState.playerTeam[i].stats.baseStats.currentHealth < 1) continue;
        if(appState.stateData.gameState.stateData.battleState.currentActingEntity==i)
            appState.stateData.gameState.stateData.battleState.takeAnotherTurn = true;
        appState.stateData.gameState.playerTeam[i].stats.baseStats.ticksUntilNextTurn = 0;
        appState.stateData.gameState.playerTeam[i].stats.baseStats.critCounter += 100;
        AddMessageToFeed("The Ripper gets excited and acts out of turn.");
    }
}

void HandleOnAbilityEffects(CreatureStats *c, ABILITY a, CreatureStats **targets, short numberOfTargets)
{
    char strnum[8];
    char *message;
    short primaryValue;
    for (int i = 0; i < LINGERING_EFFECTS; i++)
    {
        if (c->lingeringEffects[i].effectId == LE_NONE)
            continue;
        switch (c->lingeringEffects[i].effectId)
        {
            case LE_ONABIL_COMFORTABLE_SHOES:
            message = CombineStrings("The comfort of the shoes helps ", (*c).baseStats.name);
            message = CombineStrings(message, " regain their strength, granting them 50 Stamina.");
            AddMessageToFeed(message);
            c->baseStats.currentStamina += 50;
            break;
            case LE_ONABIL_WANDERER_HAT:
            primaryValue = InitAbility(a).staminaCost / 2;
            if(primaryValue == 0) break;
            c->encounterStats.shield += primaryValue;
            message = CombineStrings("As ", (*c).baseStats.name);
            message = CombineStrings(message, " uses the ability, their hat conjures ");
            sprintf(strnum, "%d", primaryValue);
            message = CombineStrings(message, strnum);
            message = CombineStrings(message, " Shield.");
            AddMessageToFeed(message);
            break;
            case LE_ONABIL_LIVING_CHAINMAIL:
            message = CombineStrings("The chainmail shifts and adapts, granting ", (*c).baseStats.name);
            message = CombineStrings(message, " 30 additional Defense.");
            AddMessageToFeed(message);
            c->encounterStats.defense += 30;
            break;
            case LE_ONABIL_ASSASSIN_SHOES:
            if(a != AB_WAIT) break;
            message = CombineStrings("Through patience and focus ", (*c).baseStats.name);
            message = CombineStrings(message, " empowers their next move to be critical.");
            AddMessageToFeed(message);
            c->baseStats.critCounter += 100;
            break;
            case LE_ONABIL_SCRYER_BALL:
            if (numberOfTargets == 1) {
                ApplyStatusEffect(targets[0], SE_UNTARGETABLE, 241,true);
                message = CombineStrings((*c).baseStats.name, " uses the ball to predict the future, helping ");
                message = CombineStrings(message, targets[0]->baseStats.name);
                message = CombineStrings(message, " avoid attacks.");
                AddMessageToFeed(message);
            }
            break;
            case LE_ONABIL_ANTLER_HELMET:
            if (numberOfTargets > 0) {
                bool only_allies = true;
                for (int j = 0; j < numberOfTargets; j++) {
                    bool is_ally = false;
                    for (int k = 0; k < 3; k++) {
                        if (targets[j] == &appState.stateData.gameState.playerTeam[k].stats) {
                            is_ally = true;
                            break;
                        }
                    }
                    if (!is_ally) {
                        only_allies = false;
                        break;
                    }
                }

                if (only_allies) {
                    c->encounterStats.mastery += 30;
                    message = CombineStrings("The enchanted helmet approves of ", (*c).baseStats.name);
                    message = CombineStrings(message, "'s comradery, granting 30 additional Mastery.");
                    AddMessageToFeed(message);
                }
            }
            break;
            case LE_ONABIL_MASTER_ROBE:
                if (numberOfTargets < 1)
                    return;
                bool masterRobeGave = false;
                for (int j = 0; j < numberOfTargets; j++)
                {
                    for (int k = 0; k < 3; k++)
                    {
                        if (targets[j] == &appState.stateData.gameState.playerTeam[k].stats)
                        {
                            if (targets[j] == c)
                                continue;
                            masterRobeGave = true;
                            targets[j]->baseStats.critCounter += c->baseStats.critCounter;
                        }
                    }
                }
                if(!masterRobeGave) break;
                sprintf(strnum, "%d", c->baseStats.critCounter);
                message = CombineStrings((*c).baseStats.name, " distributes ");
                message = CombineStrings(message, strnum);
                message = CombineStrings(message, " Crit Progress among affected allies.");
                c->baseStats.critCounter = 0;
                AddMessageToFeed(message);
                break;
            case LE_ONABIL_TRUMPET:
                message = CombineStrings("The loud trumpet brings more attention to ", (*c).baseStats.name);
                message = CombineStrings(message, ", granting 50 Target Priority.");
                AddMessageToFeed(message);
                c->baseStats.targetPriority += 50;
                break;
            case LE_ONABIL_CAT_WIZARD_PILLAR:
                char pillarCount = (appState.stateData.gameState.stateData.battleState.enemies[0].enemyId == ENB_CAT_WIZARD_PILLAR)
                    + (appState.stateData.gameState.stateData.battleState.enemies[2].enemyId == ENB_CAT_WIZARD_PILLAR);
                if(appState.stateData.gameState.stateData.battleState.enemies[1].stats.statusEffects[SE_PROTECTION] >= pillarCount) break;
                appState.stateData.gameState.stateData.battleState.enemies[1].stats.statusEffects[SE_PROTECTION]++;
                AddMessageToFeed("The Arcane Resonator recalibrates itself, forming a protective barrier around its master.");
                break;
            case LE_ONABIL_BLACK_DRAGON_CURSE:
            {
                short stamCost = InitAbility(a).staminaCost;
                if (stamCost > 0)
                {
                    ApplyStatusEffect(c, SE_PAIN, stamCost, false);
                    ApplyStatusEffect(c, SE_EXHAUSTION, stamCost, false);
                    sprintf(strnum, "%d", stamCost);
                    message = CombineStrings("The effort withers ", (*c).baseStats.name);
                    message = CombineStrings(message, "'s feeble body, applying ");
                    message = CombineStrings(message, strnum);
                    message = CombineStrings(message, " Pain and Exhaustion.");
                    AddMessageToFeed(message);
                }
            }
            break;
        }
    }
}

void EmptyStatusEffects(CreatureStats *_creature)
{
    for (int i = 0; i < SE_LENGTH; i++)
    {
        _creature->statusEffects[i] = 0;
    }
}

void ApplyStatusEffect(CreatureStats* c, STATUS_EFFECT se, short amt, bool ignoreGrit)
{
    if(c->statusEffects[se] < 0) c->statusEffects[se] = 0;
    c->statusEffects[se] = MIN(9999.0, c->statusEffects[se] + CalculateStatusEffectValue(c, amt, ignoreGrit));
}

short CalculateStatusEffectValue(CreatureStats* c, short amt, bool ignoreGrit)
{
    return (short)(amt * (ignoreGrit ? 1.0 : 100.0/(100+GET_SCALING(c,poise))));
}

void ResetTurnClock(CreatureStats *_creature)
{
    (*_creature).baseStats.ticksUntilNextTurn = CalculateNextTurnTicks(_creature);
}

short CalculateNextTurnTicks(CreatureStats *_creature)
{
    short speed = (*_creature).baseStats.speed + (*_creature).encounterStats.speed + (*_creature).itemStats.speed - (*_creature).statusEffects[SE_EXHAUSTION];
    if (speed > 0)
    {
        float value = 100.0 / (100 + speed);
        return MAX(1,(short)(value * 1000));
    }
    else
    {
        return 1000 - speed;
    }
}

short CalculateDamage(int baseDamage, CreatureStats *target)
{
    short result = 0;

    short effectiveDef = (*target).baseStats.defense + (*target).encounterStats.defense + (*target).itemStats.defense - (*target).statusEffects[SE_BERSERK];
    short effectiveArmor = (*target).baseStats.armor + (*target).encounterStats.armor + (*target).itemStats.armor;

    if (effectiveDef > 0)
    {
        result = MIN((float)baseDamage * (100.0 / (100 + effectiveDef)),9999);
    }
    else
    {
        double logScale = 36.7879441234;
        result = MIN((float)baseDamage * log((100-effectiveDef)/logScale),9999);
    }
    if(effectiveArmor>0) result -= effectiveArmor;

    return result;
}

void DealDamage(int damage, CreatureStats *target, bool trueDamage, CreatureStats *dealer)
{
    bool wasAlreadyDead = (*target).baseStats.currentHealth <= 0;
    short finalValue = 0;
    finalValue = (trueDamage ? MIN(damage,9999) : CalculateDamage(damage, target));
    if(finalValue <= 0)
    {
        finalValue = 0;
        AddMessageToFeed("The attack was too weak to deal any damage.");
    } else if (dealer) {
        // Damage replacement effects
        for (int i = 0; i < LINGERING_EFFECTS; i++)
            {
                if (dealer->lingeringEffects[i].effectId == LE_NONE)
                    continue;
                switch (dealer->lingeringEffects[i].effectId)
                {
                    case LE_RPLDMG_ROSE_SIGNET:
                        if (finalValue > 0 && dealer!= target) {
                            AddMessageToFeed("The Rose Signet dictates the damage is replaced with half that much Bleed.");
                            target->statusEffects[SE_BLEED] += (short)(finalValue * 0.5);
                            finalValue = 0;
                        }
                        break;
                }
            }
    }

    (*target).encounterStats.shield -= finalValue;
    if ((*target).encounterStats.shield < 0)
    {
        if(strcmp((*target).baseStats.name, "Magus") == 0)
        {
            (*target).baseStats.currentStamina += (*target).encounterStats.shield;
            if ((*target).baseStats.currentStamina < 0) 
            {
                (*target).baseStats.currentHealth += (*target).baseStats.currentStamina;
                (*target).baseStats.currentStamina = 0;
            }
        }
        else
        {
            (*target).baseStats.currentHealth += (*target).encounterStats.shield;
        }
        (*target).encounterStats.shield = 0;
    }
    HandleOnHitEffects(target, finalValue, dealer);
    HandleOnAttackEffects(target, finalValue, dealer);

    if ((*target).baseStats.currentHealth <= 0)
    {
        (*target).baseStats.currentHealth = 0;
        if(strcmp(target->baseStats.name, "Empty Space") == 0)
        {
            AddMessageToFeed("The empty space has been truly killed dead.");
        }
        else if(wasAlreadyDead)
        {
            char *message = CombineStrings((*target).baseStats.name, " isn't getting any deader.");
            AddMessageToFeed(message);
        }
        else
        {
            char *message;
            bool shownAltMessage = false;
            for (int i = 0; i < 3; i++)
            {
                if(&appState.stateData.gameState.stateData.battleState.enemies[i].stats != target) continue;
                if(strlen(appState.stateData.gameState.stateData.battleState.enemies[i].customDeathMessage)<2) continue;

                shownAltMessage = true;
                message = appState.stateData.gameState.stateData.battleState.enemies[i].customDeathMessage;
            }
            (*target).baseStats.currentHealth = 0;
            if((appState.stateData.gameState.stateData.battleState.currentActingEntity < 3) ? 
                &appState.stateData.gameState.playerTeam[appState.stateData.gameState.stateData.battleState.currentActingEntity].stats == target :
                &appState.stateData.gameState.stateData.battleState.enemies[appState.stateData.gameState.stateData.battleState.currentActingEntity-3].stats == target)
                    PassTurn();
            if(!shownAltMessage) message = CombineStrings((*target).baseStats.name, " was slain!");
            AddMessageToFeed(message);
            HandleOnDeathEffects(target);
        }
    } else {PlaySFX(SFX_HIT);}
}

float GetDamageMult(CreatureStats* c)
{
    return 1 + ((*c).itemStats.damageMultiplier + (*c).encounterStats.damageMultiplier);
}

void HandlePain(CreatureStats* c, short multihit)
{
    if(c->statusEffects[SE_PAIN] <= 0) return;
    if(c->baseStats.currentHealth <= 0) return;

    if(CalculateDamage(c->statusEffects[SE_PAIN] * multihit, c) > 0)
    {
    char* message = CombineStrings(c->baseStats.name, " winces in pain, receiving ");
    char strnum[8];
    sprintf(strnum, "%d", CalculateDamage(c->statusEffects[SE_PAIN] * multihit, c));
    message = CombineStrings(message, strnum);
    message = CombineStrings(message, " damage from their wounds.");
    AddMessageToFeed(message);
    DealDamage(c->statusEffects[SE_PAIN] * multihit, c, false, NULL);
    }
    else
    {
    char* message = CombineStrings(c->baseStats.name, " ignores the pain, receiving no damage.");
    AddMessageToFeed(message);
    }
}

float CalculateEffectAmplification(CreatureStats *caster, bool affectedByBerserk)
{
    return 1 + ((caster->baseStats.critCounter / CRIT_PROGRESS_MAX) * (((*caster).baseStats.critBonus + (*caster).itemStats.critBonus + (*caster).encounterStats.critBonus) * 0.01)) 
        + (affectedByBerserk ? caster->statusEffects[SE_BERSERK] * 0.01 : 0)
        + ((appState.stateData.gameState.stateData.battleState.opportunitySkillCountdown == 0) ? appState.stateData.gameState.stateData.battleState.opportunityMult : 0);
}

Ability *InitAbilities(ABILITY abilities[], short count)
{
    Ability *result = malloc(count * sizeof(Ability));

    for (int i = 0; i < count; i++)
    {
        result[i] = InitAbility(abilities[i]);
    }

    return result;
}

char *GetAbilityDescription(ABILITY id, CreatureStats *caster)
{
    char strnum[8];
    char *result;
    short damage = 0;
    switch (id)
    {
    case AB_WAIT:
        return "Inaction. Let the opportunity pass.";
    case AB_BERSERKER_SWING:
        sprintf(strnum, "%.0f", ((10 + GET_SCALING(caster, mastery) * 0.1)) * CalculateEffectAmplification(caster, false));
        result = CombineStrings("Gain ", strnum);
        sprintf(strnum, "%.0f", ((10 + GET_SCALING(caster, mastery) * 0.2)) * CalculateEffectAmplification(caster, true));
        result = CombineStrings(result, " (10 + 10% Mastery) Berserk, then remove ");
        result = CombineStrings(result, strnum);
        result = CombineStrings(result, " (10 + 20% Mastery) Defense from target enemy and deal ");
        damage = ((40 + GET_SCALING(caster, mastery) * 0.8)) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true);
        ShowEnemyDamageOverlays(damage, false);
        sprintf(strnum, "%.0f", ((40 + GET_SCALING(caster, mastery) * 0.8)) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true));
        result = CombineStrings(result, strnum);
        result = CombineStrings(result, " (40 + 80% Mastery) damage to it.");
        return result;
    case AB_BERSERKER_BASH:
        sprintf(strnum, "%.0f", MIN(9999,(100+ GET_SCALING(caster, armor) * GET_SCALING(caster, mastery)) * CalculateEffectAmplification(caster, false)));
        result = CombineStrings("Delay an enemy's next turn by ", strnum);
        result = CombineStrings(result, " (100 + Armour x Mastery) moments of time.");
        return result;
    case AB_BERSERKER_BATTLECRY:
        sprintf(strnum, "%.0f", (((caster->baseStats.currentStamina) * 0.25)) * CalculateEffectAmplification(caster, false));
        result = CombineStrings("Expend half of your current Stamina to gain ", strnum);
        result = CombineStrings(result, " (50% of expended Stamina) Berserk and ");
        sprintf(strnum, "%.0f", (((caster->baseStats.currentStamina) * 0.5)) * CalculateEffectAmplification(caster, false));
        result = CombineStrings(result, strnum);
        result = CombineStrings(result, " (100% of expended Stamina) Target Priority. Gain Speed equal to your Berserk until your next turn.");
        return result;
    case AB_BERSERKER_BRACE:
        sprintf(strnum, "%.0f", ((1 + GET_SCALING(caster, mastery) * 0.05)) * CalculateEffectAmplification(caster, false));
        result = CombineStrings("Gaining ", strnum);
        result = CombineStrings(result, " (1 + 5% Mastery) Armour and ");
        sprintf(strnum, "%.0f", ((50 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 0.8)) * CalculateEffectAmplification(caster, false));
        result = CombineStrings(result, strnum);
        result = CombineStrings(result, " (50 + 80% Mastery) Defense. Gain Speed equal to your Berserk until your next turn.");
        return result;
    case AB_ASSASSIN_SLASH:
        sprintf(strnum, "%.0f", ((30 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 0.6)) * CalculateEffectAmplification(caster, true));
        result = CombineStrings("Wound the enemy, dealing ", strnum);
        sprintf(strnum, "%.0f", ((15 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 0.2)) * CalculateEffectAmplification(caster, true));
        result = CombineStrings(result, " (20 + 20% Mastery) damage and applying ");
        result = CombineStrings(result, strnum);
        result = CombineStrings(result, " (10 + 10% Mastery) Bleed.");
        return result;
    case AB_ASSASSIN_PREPARE:
        sprintf(strnum, "%.0f", (((caster->baseStats.critRate + caster->encounterStats.critRate + caster->itemStats.critRate) * (1 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 0.01))));
        result = CombineStrings("Prepare for the next action, gaining ", strnum);
        sprintf(strnum, "%.0f", ((10 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 0.3)));
        result = CombineStrings(result, " (improved by Crit Rate and Mastery) Crit Progress and ");
        result = CombineStrings(result, strnum);
        result = CombineStrings(result, "% (10 + 30% Mastery) Crit Bonus. This ability cannot crit.");
        return result;
    case AB_ASSASSIN_CONCEAL:
        sprintf(strnum, "%.0f", ((300 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 1)) * CalculateEffectAmplification(caster, false));
        result = CombineStrings("Target ally becomes Untargetable for ", strnum);
        result = CombineStrings(result, " (300 + 100% Mastery) moments of time.");
        return result;
    case AB_ASSASSIN_REND:
        result = "Performs a brutal finisher, dealing four times the amount of Bleed points the target enemy has as unavoidable damage.";
        return result;
    case AB_DUELIST_LUNGE:
        damage = ((60 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 0.5)) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true);
        ShowEnemyDamageOverlays(damage, false);
        sprintf(strnum, "%d", damage);
        result = CombineStrings("Deal ", strnum);
        sprintf(strnum, "%.0f", ((40 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 0.8)) * CalculateEffectAmplification(caster, false));
        result = CombineStrings(result, " (60 + 50% Mastery) damage and gain ");
        result = CombineStrings(result, strnum);
        result = CombineStrings(result, " (40 + 80% Mastery) Speed.");
        return result;
    case AB_DUELIST_OPPORTUNITY:
        sprintf(strnum, "%.0f", ((100 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 0.8
            + (caster->baseStats.speed + caster->encounterStats.speed + caster->itemStats.speed) * 0.1)) * CalculateEffectAmplification(caster, false));
        result = CombineStrings("Amplify the effectiveness of abilities by ", strnum);
        result = CombineStrings(result, "% (100 + 80% Mastery + 10% Speed) a select number of turns from now (can also benefit enemies).");
        return result;
    case AB_DUELIST_PARRY:
        sprintf(strnum, "%.0f", ((5 + (caster->baseStats.speed + caster->encounterStats.speed + caster->itemStats.speed) * 0.05)) * CalculateEffectAmplification(caster, false));
        result = CombineStrings("Gain ", strnum);
        sprintf(strnum, "%.0f", ((40 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 0.5)) * CalculateEffectAmplification(caster, true));
        result = CombineStrings(result, " (5 + 5% Speed) Armour until next turn. Each time you get hit within that time, gain ");
        result = CombineStrings(result, strnum);
        result = CombineStrings(result, " (40 + 50% Mastery) Speed and apply as much Pain to the attacker.");
        return result;
    case AB_DUELIST_BREATH:
        sprintf(strnum, "%.0f", ((50 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 1.0)) * CalculateEffectAmplification(caster, false));
        result = CombineStrings("Regain ", strnum);
        result = CombineStrings(result, " (50 + 100% Mastery) stamina and gain double the Crit Progress. Halve all of your status effects.");
        return result;
    case AB_MONK_MEDITATE:
        sprintf(strnum, "%.0f", (20 + ((caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 0.2)) * CalculateEffectAmplification(caster, false));
        result = CombineStrings("Gain ", strnum);
        result = CombineStrings(result, " (20 + 20% Mastery) Mastery and double the Crit Progress this turn.");
        return result;
    case AB_MONK_TRUE_STRIKE:
        damage = ((80 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 1.0)) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true);
        ShowEnemyDamageOverlays(damage, true);
        sprintf(strnum, "%.0f", ((80 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 1.0)) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true));
        result = CombineStrings("Deal ", strnum);
        result = CombineStrings(result, (caster->baseStats.critCounter >= CRIT_PROGRESS_MAX) ? " (80 + 100% Mastery) unavoidable damage to all enemies." : " (80 + 100% Mastery) unavoidable damage to target enemy. Becomes an area ability upon crit.");
        return result;
    case AB_MONK_ATTUNEMENT:
        sprintf(strnum, "%.0f", ((150 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 2.0)) * CalculateEffectAmplification(caster, false));
        result = CombineStrings((caster->baseStats.critCounter >= CRIT_PROGRESS_MAX) ? "Shield all allies for " : " Shield a target ally for ", strnum);
        result = CombineStrings(result, " (150 + 200% Mastery) health points.");
        result = CombineStrings(result, (caster->baseStats.critCounter >= CRIT_PROGRESS_MAX) ? " " : " Becomes an area ability upon crit. ");
        return result;
    case AB_MONK_CLEANSE:
        result = (caster->baseStats.critCounter >= CRIT_PROGRESS_MAX) ? "Cleanse all status effects from all creatures and entities." : "Cleanse all status effects from target creature. Becomes an area ability upon crit.";
        return result;
    case AB_FOLEM_STRIKE:
        damage = ((GET_SCALING(caster, health) * 0.05 + 
        GET_SCALING(caster, mastery) * 0.3)) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true);
        ShowEnemyDamageOverlays(damage, false);
        sprintf(strnum, "%d", damage);
        result = CombineStrings("Deal ", strnum);
        result = CombineStrings(result, " (5% Health + 30% Mastery) damage and apply ");
        sprintf(strnum, "%.0f", ((GET_SCALING(caster, health) - caster->baseStats.currentHealth) * 0.02 + GET_SCALING(caster, armor)) * CalculateEffectAmplification(caster, true));
        result = CombineStrings(result, strnum);
        result = CombineStrings(result, " (100% Armour + 2% missing Health) Pain.");
        return result;
    case AB_FOLEM_EXPUNGE:
        damage = ((GET_SCALING(caster, health) * 0.5)) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true);
        ShowEnemyDamageOverlays(damage, false);
        sprintf(strnum, "%d", damage);
        result = CombineStrings("Deal ", strnum);
        sprintf(strnum, "%.0f", ((GET_SCALING(caster, health) * 0.3)) * CalculateEffectAmplification(caster, true));
        result = CombineStrings(result, " (50% Health) damage to an enemy and ");
        result = CombineStrings(result, strnum);
        result = CombineStrings(result, " (30% Health) damage to self.");
        return result;
    case AB_FOLEM_EPIDERMIZE:
        sprintf(strnum, "%.0f", ((30 + GET_SCALING(caster, mastery) * 1.6)) * CalculateEffectAmplification(caster, false));
        result = CombineStrings("Gain ", strnum);
        sprintf(strnum, "%.0f", ((GET_SCALING(caster, health) * 0.1) +
            ((GET_SCALING(caster, health) - caster->baseStats.currentHealth) * 0.2) + 
        GET_SCALING(caster, mastery) * 1.0) * CalculateEffectAmplification(caster, false));
        result = CombineStrings(result, " (10 + 90% Mastery) Defense and ");
        result = CombineStrings(result, strnum);
        result = CombineStrings(result, " (100% Mastery + 10% Health + 20% missing Health) Shield points OR give an ally half as much Shield and 1 Protection.");
        return result;
    case AB_FOLEM_CRIPPLE:
        sprintf(strnum, "%.0f", (((GET_SCALING(caster, health) - caster->baseStats.currentHealth) * 0.1)) * CalculateEffectAmplification(caster, true));
        result = CombineStrings("Apply ", strnum);
        result = CombineStrings(result, " (10% missing Health) Bleed to an enemy.");
        return result;
    case AB_FOLEM_MEND:
        sprintf(strnum, "%.0f", (((caster->baseStats.currentHealth) * 0.3)));
        result = CombineStrings("Sacrifice ", strnum);
        result = CombineStrings(result, " (30% current Health) Health. Heal an ally by 60% of the Health lost and cleanse their status effects.");
        return result;
    case AB_SHAPESHIFTER_SCRATCH:
        damage = ((10 + GET_SCALING(caster, mastery) * 2.0)) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true);
        ShowEnemyDamageOverlays(damage, false);
        sprintf(strnum, "%d", damage);
        result = CombineStrings("Scratch an enemy for ", strnum);
        result = CombineStrings(result, " (10 + 200% Mastery) damage.");
        return result;
    case AB_SHAPESHIFTER_TRANSFORM:
        return "Become an exact copy of target enemy, retaining your ability to change shapes.";
    case AB_MAGUS_DISINTEGRATE:
        damage = ((20 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 1.5) + 
            (caster->baseStats.stamina + caster->encounterStats.stamina + caster->itemStats.stamina-caster->baseStats.currentStamina
            +MAGUS_DISINTEGRATE_COST + caster->statusEffects[SE_EXHAUSTION]) * 0.4) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true);
        ShowEnemyDamageOverlays(damage, false);
        sprintf(strnum, "%.0f", ((20 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 1.5) + 
            (caster->baseStats.stamina + caster->encounterStats.stamina + caster->itemStats.stamina-caster->baseStats.currentStamina
            +MAGUS_DISINTEGRATE_COST + caster->statusEffects[SE_EXHAUSTION]) * 0.4) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true));
        result = CombineStrings("Deal ", strnum);
        result = CombineStrings(result, " (20 + 150% Mastery + 40% missing Stamina) damage to an enemy.");
        return result;
    case AB_MAGUS_ARCANE_BLAST:
        damage = ((50 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 0.8) + 
            (caster->baseStats.stamina + caster->encounterStats.stamina + caster->itemStats.stamina-caster->baseStats.currentStamina
            +MAGUS_ARCANE_BLAST_COST + caster->statusEffects[SE_EXHAUSTION]) * 0.2) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true);
        ShowEnemyDamageOverlays(damage, false);
        sprintf(strnum, "%.0f", ((50 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 0.8) + 
            (caster->baseStats.stamina + caster->encounterStats.stamina + caster->itemStats.stamina-caster->baseStats.currentStamina
            +MAGUS_ARCANE_BLAST_COST + caster->statusEffects[SE_EXHAUSTION]) * 0.2) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true));
        result = CombineStrings("Deal ", strnum);
        result = CombineStrings(result, " (50 + 80% Mastery + 20% missing Stamina) damage to all enemies.");
        return result;
    case AB_MAGUS_TUTOR:
        sprintf(strnum, "%.0f", (40+(caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 0.4) * CalculateEffectAmplification(caster, false));
        result = CombineStrings("Give an ally ", strnum);
        sprintf(strnum, "%.0f", ((10+(caster->baseStats.stamina + caster->encounterStats.stamina + caster->itemStats.stamina-caster->baseStats.currentStamina
        +MAGUS_TUTOR_COST + caster->statusEffects[SE_EXHAUSTION]) * 0.01)) * CalculateEffectAmplification(caster, false));
        result = CombineStrings(result, " (40 + 40% Mastery) Mastery and ");
        result = CombineStrings(result, strnum);
        result = CombineStrings(result, " (10 + 1% missing Stamina) Crit Bonus.");
        return result;
    case AB_MAGUS_SARCOPHAGUS:
        sprintf(strnum, "%.0f", (((caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 1.0) + 
            (caster->baseStats.stamina + caster->encounterStats.stamina + caster->itemStats.stamina-caster->baseStats.currentStamina
            +MAGUS_SARCOPHAGUS_COST)) * CalculateEffectAmplification(caster, true));
        result = CombineStrings("Give an ally ", strnum);
        sprintf(strnum, "%.0f", (((caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 0.05) + 
            (caster->baseStats.stamina + caster->encounterStats.stamina + caster->itemStats.stamina-caster->baseStats.currentStamina
            +MAGUS_SARCOPHAGUS_COST) * 0.1) * CalculateEffectAmplification(caster, false));
        result = CombineStrings(result, " (100% Mastery + 100% missing Stamina) Defense and ");
        result = CombineStrings(result, strnum);
        result = CombineStrings(result, " (5% Mastery + 10% missing Stamina) Armor until their next turn, while delaying it by another turn.");
        return result;
    case AB_RIPPER_REND:
        sprintf(strnum, "%.0f", ((20 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 0.3)) * CalculateEffectAmplification(caster, true));
        result = CombineStrings("Apply ", strnum);
        result = CombineStrings(result, " (20 + 30% Mastery) Bleed and Pain to an enemy.");
        return result;
    case AB_RIPPER_EVISCERATE:
        for(int i=0;i<3;i++)
        {
            DrawEnemyDamageOverlay(i, CalculateDamage( (appState.stateData.gameState.stateData.battleState.enemies[i].stats.statusEffects[SE_BERSERK] + appState.stateData.gameState.stateData.battleState.enemies[i].stats.statusEffects[SE_BLEED]
                + appState.stateData.gameState.stateData.battleState.enemies[i].stats.statusEffects[SE_EXHAUSTION] + appState.stateData.gameState.stateData.battleState.enemies[i].stats.statusEffects[SE_PAIN]  
                +MAX(0,appState.stateData.gameState.stateData.battleState.enemies[i].stats.statusEffects[SE_CONFUSION]))
                * 2 * GetDamageMult(caster) * CalculateEffectAmplification(caster, true), &appState.stateData.gameState.stateData.battleState.enemies[i].stats));
        }
        result = "Deal damage to an enemy equal to twice the sum of negative effects they carry.";
        return result;
    case AB_RIPPER_STALK:
        sprintf(strnum, "%.0f", ((20 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 0.3)));
        result = CombineStrings("Make an ally Untargetable for 500 moments and give them ", strnum);
        result = CombineStrings(result, " (20 + 30% Mastery) Crit Bonus. This ability doesn't Crit.");
        return result;
    case AB_RIPPER_CHASE:
        sprintf(strnum, "%.0f", (200 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 1.0) * CalculateEffectAmplification(caster, true));
        result = CombineStrings("Apply ", strnum);
        result = CombineStrings(result, " (200 + 100% Mastery) Exhaustion to an enemy and gain Mastery equal to 20% of their missing Health.");
        return result;
    case AB_CULTIST_MADDENING_TOUCH:
        damage = ((60 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 1.0)) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true);
        ShowEnemyDamageOverlays(damage, false);
        sprintf(strnum, "%.0f", ((60 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 1.0)) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true));
        result = CombineStrings("Deal ", strnum);
        sprintf(strnum, "%.0f", ((400 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 4.0)) * CalculateEffectAmplification(caster, true));
        result = CombineStrings(result, " (60 + 100% Mastery) Damage and apply Confusion for ");
        result = CombineStrings(result, strnum);
        result = CombineStrings(result, " (400 + 400% Mastery) moments to an enemy.");
        return result;
    case AB_CULTIST_MANIA:
        sprintf(strnum, "%.0f", ((400 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 3.0)) * CalculateEffectAmplification(caster, true));
        result = CombineStrings("Give an ally ", strnum);
        sprintf(strnum, "%.0f", ((100 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 1.5)) * CalculateEffectAmplification(caster, true));
        result = CombineStrings(result, " (400 + 300% Mastery) Stamina Regen, ");
        result = CombineStrings(result, strnum);
        result = CombineStrings(result, " (100 + 150% Mastery) Mastery and apply Confusion for 400 moments.");
        return result;
    case AB_CULTIST_SUMMON:
        return "Create a helpful monster in an empty enemy spot.";
    case AB_CULTIST_PRAY:
        return "Re-randomize enemy intent. Sometimes might result in an additional boon (likeliness diminished by Mastery).";
    case AB_WOLF_BITE:
        damage = ((50 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 0.8)) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true);
        ShowEnemyDamageOverlays(damage, false);
        sprintf(strnum, "%.0f", ((40 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 0.8)) * CalculateEffectAmplification(caster, true));
        result = CombineStrings("Target enemy gains ", strnum);
        sprintf(strnum, "%.0f", ((50 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 0.8)) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true));
        result = CombineStrings(result, " (40 + 80% Mastery) Berserk each time they get hit for the next 400 moments. Deal ");
        result = CombineStrings(result, strnum);
        result = CombineStrings(result, " (50 + 80% Mastery) damage to that enemy.");
        return result;
    case AB_WOLF_HUNT:
        damage = ((200 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 3.0)) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true);
        ShowEnemyDamageOverlays(damage, false);
        sprintf(strnum, "%.0f", ((200 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 3.0)) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true));
        result = CombineStrings("Deal ", strnum);
        result = CombineStrings(result, " (200 + 300% Mastery) damage to an enemy, lose 50 Speed.");
        return result;
    case AB_WOLF_FERAL_AURA:
        sprintf(strnum, "%.0f", ((40 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 0.4)) * CalculateEffectAmplification(caster, true));
        result = CombineStrings("Give everyone else ", strnum);
        result = CombineStrings(result, " (40 + 40% Mastery) Berserk. If you have none, gain 1 Protection.");
        return result;
    case AB_WOLF_PURSUE:
        return "Target enemy loses Speed equal to their Berserk.";
    case AB_GUIDE_RESONANT_STRIKE:
        for(int i=0;i<3;i++)
        {
            DrawEnemyDamageOverlay(i,  CalculateDamage( (10 + GET_SCALING(caster, mastery) * 0.2
                + MAX(0, GET_SCALING(caster, defense) - 
                GET_SCALING(&appState.stateData.gameState.stateData.battleState.enemies[i].stats, defense))) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true), 
                &appState.stateData.gameState.stateData.battleState.enemies[i].stats));
        }
        sprintf(strnum, "%.0f", ((50+ (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 0.8)) * CalculateEffectAmplification(caster, true));
        result = CombineStrings("Gain ", strnum);
        sprintf(strnum, "%.0f", ((20 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 0.2)) * CalculateEffectAmplification(caster, true));
        result = CombineStrings(result, " (50 + 80% Mastery) Shield. Deal ");
        result = CombineStrings(result, strnum);
        result = CombineStrings(result, " (20 + 30% Mastery) damage to an enemy. If your Defense is higher than the target's, the damage is further amplified by the difference.");
        return result;
    case AB_GUIDE_HARMONIZE:
        sprintf(strnum, "%.0f", ((40 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 1.0)) * CalculateEffectAmplification(caster, true));
        result = CombineStrings("Give every ally ", strnum);
        result = CombineStrings(result, " (40 + 100% Mastery) Defense and Poise.");
        return result;
    case AB_GUIDE_DISTRACT:
        sprintf(strnum, "%.0f", ((400 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 2.5)) * CalculateEffectAmplification(caster, true));
        result = CombineStrings("Target ally becomes a guaranteed target of every enemy ability for ", strnum);
        result = CombineStrings(result, " (400 + 250% Mastery) moments.");
        return result;
    case AB_GUIDE_DANCE_OF_THE_DESPERATE:
        sprintf(strnum, "%.0f", ((100 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 0.6)) * CalculateEffectAmplification(caster, true));
        result = CombineStrings("Give every ally ", strnum);
        sprintf(strnum, "%.0f", ((50 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 1.0)) * CalculateEffectAmplification(caster, true));
        result = CombineStrings(result, " (100 + 60% Mastery) Stamina and Max Stamina, apply ");
        result = CombineStrings(result, strnum);
        result = CombineStrings(result, " (50 + 100% Mastery) Pain to self.");
        return result;
    case AB_CULTIST_SPAWN_ENROOT:
        damage = ((60 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 0.8)) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true);
        ShowEnemyDamageOverlays(damage, false);
        sprintf(strnum, "%.0f", ((60 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 0.8)) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true));
        result = CombineStrings("Deal ", strnum);
        result = CombineStrings(result, " (60 + 80% Mastery) damage to all allies.");
        return result;
    case AB_CULTIST_SPAWN_SPORES:
        sprintf(strnum, "%.0f", ((400 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 3.0)) * CalculateEffectAmplification(caster, true));
        result = CombineStrings("Confuse all allies for ", strnum);
        result = CombineStrings(result, " (400 + 300% Mastery) moments.");
        return result;
    case AB_CULTIST_SPAWN_GROW:
        sprintf(strnum, "%.0f", ((80 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 0.8)) * CalculateEffectAmplification(caster, true));
        result = CombineStrings("Gain ", strnum);
        result = CombineStrings(result, " (80 + 80% Mastery) Speed.");
        return result;
    case AB_CULTIST_SPAWN_INVIGORATE:
        sprintf(strnum, "%.0f", ((60 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 1.0)) * CalculateEffectAmplification(caster, true));
        result = CombineStrings("Give ", strnum);
        result = CombineStrings(result, " (60 + 100% Mastery) Stamina to an enemy.");
        return result;
    case AB_CULTIST_SPAWN_MIRACLE:
        sprintf(strnum, "%.0f", ((50 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 1.0)) * CalculateEffectAmplification(caster, true));
        result = CombineStrings("Give ", strnum);
        result = CombineStrings(result, " (50 + 100% Mastery) Shield to an enemy and cure all ailments they have.");
        return result;
    case AB_BLACK_DRAGON_VITALITY_SAP:
        result = "Remove half of the current Stamina from all enemies. Gain that much Mastery.";
        return result;
    case AB_BLACK_DRAGON_VISAGE_OF_DEATH:
        return "Create a copy of target enemy. The copy's current Health equals the target's missing Health.";
    case AB_BLACK_DRAGON_DISINTEGRATION_BREATH:
        sprintf(strnum, "%.0f", (200 + GET_SCALING(caster, mastery) * 0.3));
        result = CombineStrings("Deal ", strnum);
        result = CombineStrings(result, " (200 + 30% Mastery) unavoidable damage to an enemy.");
        return result;
    case AB_BLACK_DRAGON_CURSE_OF_WITHERING:
        sprintf(strnum, "%.0f", (100 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 0.8) * CalculateEffectAmplification(caster, true));
        result = CombineStrings("Curse all enemies for ", strnum);
        result = CombineStrings(result, " (100 + 80% Mastery) moments. While cursed, each time they use an ability they gain Pain and Exhaustion equal to its Stamina cost.");
        return result;
    case AB_CAT_WIZARD_ARCANE_BLAST:
            sprintf(strnum, "%.0f", ((50 + GET_SCALING(caster, mastery) * 1.0)) 
            * GetDamageMult(caster) * CalculateEffectAmplification(caster, true));
            result = CombineStrings("Deal ", strnum);
            result = CombineStrings(result, " (50 + 100% Mastery) damage to all enemies.");
            return result;
    case AB_CAT_WIZARD_CURSE_OF_MEEK:
        return "Reduce an enemy's Mastery by 80%.";
    case AB_CAT_WIZARD_HEX_OF_AMBITION:
        return "Deal damage to an enemy equal to their Crit Progress times Crit Bonus above 100, then empty their Crit Progress.";
    case AB_CAT_WIZARD_THOUSAND_SCRATCHES:
            sprintf(strnum, "%.0f", ((GET_SCALING(caster, mastery) * 0.8)) 
            * GetDamageMult(caster) * CalculateEffectAmplification(caster, true));
            result = CombineStrings("Apply ", strnum);
            result = CombineStrings(result, " (80% Mastery) Bleed and Pain to an enemy.");
            return result;
    case AB_CAT_WIZARD_CRUSH:
        return "Deal damage to an enemy equal to their Defense combined with their missing Health.";
    case AB_CAT_WIZARD_ERECT_PILLAR:
        return "Create an allied Arcane Resonator.";
    case AB_CAT_WIZARD_PILLAR_ZAP:
        return "Deal 50 unavoidable damage.";
    case AB_CAT_WIZARD_PILLAR_OVERCLOCK:
        return "Give all Arcane Resonators 100 Speed.";
    case AB_CAT_WIZARD_PILLAR_AMPLIFY:
        return "Give all allies 20 Mastery.";
    case AB_GREEN_DRAGON_THRUM:
        sprintf(strnum, "%.0f", ((100 + GET_SCALING(caster, mastery) * 0.3)) * CalculateEffectAmplification(caster, true));
        result = CombineStrings("Apply ", strnum);
        result = CombineStrings(result, " (100 + 30% Mastery) Exhaustion to all enemies and remove their Untargetability.");
        return result;
    case AB_GREEN_DRAGON_TAIL_SWEEP:
        ShowEnemyDamageOverlays((100 + (GET_SCALING(caster, health) - caster->baseStats.currentHealth) * 0.10) * CalculateEffectAmplification(caster, true), false);
        sprintf(strnum, "%.0f", (100 + (GET_SCALING(caster, health) - caster->baseStats.currentHealth) * 0.10) * CalculateEffectAmplification(caster, true));
        result = CombineStrings("Deal ", strnum);
        result = CombineStrings(result, " (100 + 10% missing Health) damage to all enemies. Apply ");
        sprintf(strnum, "%.0f", (50 + (GET_SCALING(caster, health) - caster->baseStats.currentHealth) * 0.05) * CalculateEffectAmplification(caster, true));
        result = CombineStrings(result, strnum);
        result = CombineStrings(result, " (50 + 5% missing Health) Pain, and delay their turns by ");
        sprintf(strnum, "%.0f", (GET_SCALING(caster, health) - caster->baseStats.currentHealth) * 0.20);
        result = CombineStrings(result, strnum);
        result = CombineStrings(result, " (60% missing Health) moments.");
        return result;
    case AB_GREEN_DRAGON_FIRE_BREATH:
        damage = (150 + GET_SCALING(caster, mastery) * 1.0
            + (GET_SCALING(caster, health) - caster->baseStats.currentHealth) * 0.15) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true);
        ShowEnemyDamageOverlays(damage, false);
        sprintf(strnum, "%d", damage);
        result = CombineStrings("Halve an enemy's Defense and deal ", strnum);
        result = CombineStrings(result, " (150 + 100% Mastery + 15% missing Health) damage.");
        return result;
    case AB_GREEN_DRAGON_STALK:
        result = "Gain Shield equal to the target's missing Health and Mastery equal to half of the target's missing Stamina.";
        return result;
    case AB_MIMIC_CHOMP:
        damage = ((50 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 0.2)) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true);
        ShowEnemyDamageOverlays(damage, false);
        sprintf(strnum, "%.0f", ((50 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 0.2)) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true));
        result = CombineStrings("Attack an enemy for ", strnum);
        result = CombineStrings(result, " (50 + 20% Mastery) unavoidable damage, and remove ");
        sprintf(strnum, "%.0f", ((150 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 0.8)) * CalculateEffectAmplification(caster, true));
        result = CombineStrings(result, strnum);
        result = CombineStrings(result, " (150 + 80% Mastery) of their Stamina.");
        return result;
    case AB_MIMIC_IMPALE:
        damage = ((150 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 0.8)) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true);
        ShowEnemyDamageOverlays(damage, false);
        sprintf(strnum, "%.0f", ((150 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 0.8)) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true));
        result = CombineStrings("Deal ", strnum);
        result = CombineStrings(result, " (150 + 80% Mastery) damage to all enemies.");
        return result;
    case AB_MIMIC_PETRIFY:
        sprintf(strnum, "%.0f", ((50 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 1.0)) * CalculateEffectAmplification(caster, true));
        result = CombineStrings("Give an enemy ", strnum);
        result = CombineStrings(result, " (50 + 100% Mastery) Defense, and remove the same amount of Speed.");
        return result;
    case AB_BLOFAEWAR_CUT:
        sprintf(strnum, "%.0f", ((5 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 0.5)) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true));
        result = CombineStrings("Attack an enemy for ", strnum);
        result = CombineStrings(result, " (5 + 50% Mastery) damage, then apply the unmitigated damage as Bleed points.");
        return result;
    case AB_BLOFAEMYS_INSPIRE:
        return "Give 10 Mastery to every ally.";
    case AB_BLOFAEMYS_HASTE:
        sprintf(strnum, "%.0f", ((40 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 0.4)) * CalculateEffectAmplification(caster, false));
        result = CombineStrings("Give an entity ", strnum);
        result = CombineStrings(result, " (40 + 40% Mastery) Speed.");
        return result;
    case AB_BLOFAEMYS_MOCK:
        sprintf(strnum, "%.0f", ((100 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 5.0)) * CalculateEffectAmplification(caster, true));
        result = CombineStrings("Mock an enemy, delaying their turn by ", strnum);
        result = CombineStrings(result, " (100 + 500% Mastery) moments.");
        return result;
    case AB_BLOFAEMYS_HARVEST:
        return "Deal unavoidable damage to all things equal to their Bleed.";
    case AB_CAUCUBE_NIBBLE:
        damage = ((30 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 0.6)) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true);
        ShowEnemyDamageOverlays(damage, false);
        sprintf(strnum, "%.0f", ((30 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 0.6)) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true));
        result = CombineStrings("Deal ", strnum);
        result = CombineStrings(result, " (30 + 60% Mastery) damage to an enemy and remove ");
        sprintf(strnum, "%.0f", ((2 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 0.2)) * CalculateEffectAmplification(caster, true));
        result = CombineStrings(result, strnum);
        result = CombineStrings(result, " (2 + 20% Mastery) of their Mastery and Defense.");
        return result;
    case AB_CAUCUBE_SPLIT:
        return "Create a Cubeling.";
    case AB_CAUCUBE_METABOLIZE:
        sprintf(strnum, "%.0f", ((40 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 0.2)) * CalculateEffectAmplification(caster, true));
        result = CombineStrings("Gain 10 Mastery and gain ", strnum);
        result = CombineStrings(result, " (40 + 20% Mastery) Shield.");
        return result;
    case AB_TOOFAIRY_SUMMON:
        sprintf(strnum, "%.0f", ((40 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 0.5)) * CalculateEffectAmplification(caster, true));
        result = CombineStrings("Summon a Tooth Golem. If it already exists, expand its Health by ", strnum);
        result = CombineStrings(result, " (40 + 50% Mastery) points instead. If a different creature occupies that spot, deal that much unavoidable damage instead.");
        return result;
    case AB_TOOFAIRY_CALCINIZE:
        damage = ((10 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 0.2)) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true);
        ShowEnemyDamageOverlays(damage, false);
        sprintf(strnum, "%.0f", ((10 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 0.2)) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true));
        result = CombineStrings("Deal ", strnum);
        result = CombineStrings(result, " (10 + 20% Mastery) damage to an enemy, and delay their turn by ");
        sprintf(strnum, "%.0f", ((100 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 1.4)) * CalculateEffectAmplification(caster, true));
        result = CombineStrings(result, strnum);
        result = CombineStrings(result, " (100 + 140% Mastery) moments.");
        return result;
    case AB_TOOFAIRY_BONEDUST:
        return "Give your allies 10 Mastery and 1 Armour.";
    case AB_TOOTHOLEM_STRIKE:
        damage = ((100 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 0.5)) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true);
        ShowEnemyDamageOverlays(damage, false);
        sprintf(strnum, "%.0f", ((100 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 0.5)) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true));
        result = CombineStrings("Deal ", strnum);
        result = CombineStrings(result, " (100 + 50% Mastery) damage and apply ");
        sprintf(strnum, "%.0f", (((caster->baseStats.defense + caster->encounterStats.defense + caster->itemStats.defense) * 0.3)) * CalculateEffectAmplification(caster, true));
        result = CombineStrings(result, strnum);
        result = CombineStrings(result, " (30% Defense) Pain.");
        return result;
    case AB_TOOTHOLEM_PROTECT:
        sprintf(strnum, "%.0f", ((40 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 1.0)) * CalculateEffectAmplification(caster, true));
        result = CombineStrings("Give all allies 10 Defense and ", strnum);
        result = CombineStrings(result, " (40 + 100% Mastery) Shield.");
        return result;
    case AB_TOOTHOLEM_HARDEN:
        return "Gain 100 Defense and 3 Armour.";
    case AB_STEVENANT_SIPHON:
        sprintf(strnum, "%.0f", ((10 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 0.2)) * CalculateEffectAmplification(caster, true));
        result = CombineStrings("Apply ", strnum);
        result = CombineStrings(result, " (10 + 20% Mastery) Exhaustion to an enemy and gain that much Speed.");
        return result;
    case AB_STEVENANT_PHASING_STRIKE:
        damage = ((30 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 1.0)) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true);
        ShowEnemyDamageOverlays(damage, false);
        sprintf(strnum, "%.0f", ((30 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 1.0)) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true));
        result = CombineStrings("Deal ", strnum);
        result = CombineStrings(result, " (30 + 100% Mastery) damage to an enemy and become Untargetable for 200 moments.");
        return result;
    case AB_STEVENANT_ECTOPLASMIC_MANIFESTATION:
        result = "Gain 20 Mastery and Defense.";
        return result;
    case AB_BANDIT_STRONGMAN_SLAM:
        damage = ((100 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 0.5)) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true);
        ShowEnemyDamageOverlays(damage, false);
        sprintf(strnum, "%.0f", ((100 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 0.5)) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true));
        result = CombineStrings("Deal ", strnum);
        result = CombineStrings(result, " (100 + 50% Mastery) damage.");
        return result;
    case AB_BANDIT_JESTER_MOCK:
        sprintf(strnum, "%.0f", ((30 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 0.6)) * CalculateEffectAmplification(caster, true));
        result = CombineStrings("Apply ", strnum);
        result = CombineStrings(result, " (30 + 60% Mastery) Berserk to an enemy.");
        return result;
    case AB_BANDIT_JESTER_BACKFLIP:
        return "Gain Untargetable for 300 moments.";
    case AB_BANDIT_JESTER_PRANK:
        sprintf(strnum, "%.0f", ((40 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 0.6)) * CalculateEffectAmplification(caster, true));
        result = CombineStrings("Apply ", strnum);
        result = CombineStrings(result, " (40 + 60% Mastery) Pain to an enemy.");
        return result;
    case AB_BANDIT_CUTPURSE_SHIV:
        sprintf(strnum, "%.0f", ((20 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 0.5)) * CalculateEffectAmplification(caster, true));
        result = CombineStrings("Apply ", strnum);
        result = CombineStrings(result, " (20 + 50% Mastery) Bleed to an enemy.");
        return result;
    case AB_BANDIT_CUTPURSE_DISCOMBOBULATE:
        damage = ((30 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 0.6)) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true);
        ShowEnemyDamageOverlays(damage, false);
        sprintf(strnum, "%.0f", ((30 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 0.6)) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true));
        result = CombineStrings("Deal ", strnum);
        result = CombineStrings(result, " (30 + 60% Mastery) damage to an enemy and apply Confusion for 300 moments.");
        return result;
    case AB_BANDIT_CUTPURSE_INVIGORATING_SMOKE:
        sprintf(strnum, "%.0f", ((20 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 0.3)) * CalculateEffectAmplification(caster, true));
        result = CombineStrings("Give all allies ", strnum);
        result = CombineStrings(result, " (20 + 40% Mastery) Shield and 20 Speed.");
        return result;
    case AB_GORLAK_FLURRY:
        sprintf(strnum, "%.0f", (1+((caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 0.5)) * CalculateEffectAmplification(caster, true));
        result = CombineStrings("Deal ", strnum);
        result = CombineStrings(result, " (1 + 50% Mastery) damage ");
        sprintf(strnum, "%d", (short)appState.stateData.gameState.floor+1);
        result = CombineStrings(result, strnum);
        result = CombineStrings(result, " (current dungeon level + 1) times.");
        return result;
    case AB_GORLAK_CLAP:
        sprintf(strnum, "%.0f", ((20 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 0.8)) * CalculateEffectAmplification(caster, true));
        result = CombineStrings("Apply ", strnum);
        result = CombineStrings(result, " (20 + 80% Mastery) Pain and ");
        sprintf(strnum, "%.0f", ((250 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 2.8)) * CalculateEffectAmplification(caster, true));
        result = CombineStrings(result, strnum);
        result = CombineStrings(result, " (250 + 280% Mastery) Confusion to all enemies.");
        return result;
    case AB_GORLAK_EQUIP:
        return "Find a random piece of equipment and gain its bonuses.";
    case AB_GORLAK_POSE:
        sprintf(strnum, "%.0f", ((70 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 1.0)) * CalculateEffectAmplification(caster, true));
        result = CombineStrings("Gain ", strnum);
        result = CombineStrings(result, " (70 + 100% Mastery) Shield and 80 Speed.");
        return result;
    case AB_ICE_ELEMENTAL_FREEZE:
        sprintf(strnum, "%.0f", ((400 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 1.0)) * CalculateEffectAmplification(caster, true));
        result = CombineStrings("Delay an enemy's turn by ", strnum);
        result = CombineStrings(result, " (400 + 100% Mastery) moments.");
        return result;
    case AB_ICE_ELEMENTAL_SHARDS:
        damage = ((50 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 0.5)) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true);
        ShowEnemyDamageOverlays(damage, false);
        sprintf(strnum, "%.0f", ((50 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 0.5)) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true));
        result = CombineStrings("Deal ", strnum);
        result = CombineStrings(result, " (50 + 50% Mastery) damage and apply ");
        sprintf(strnum, "%.0f", ((200 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 0.5)) * CalculateEffectAmplification(caster, true));
        result = CombineStrings(result, strnum);
        result = CombineStrings(result, " (200 + 50% Mastery) Exhaustion.");
        return result;
    case AB_ICE_ELEMENTAL_AURA:
        sprintf(strnum, "%.0f", ((60 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 0.8)) * CalculateEffectAmplification(caster, true));

        result = CombineStrings("All enemies lose ", strnum);
        result = CombineStrings(result, " (60 + 80% Mastery) Speed.");
        return result;
    case AB_FIRE_ELEMENTAL_FIREBALL:
        damage = ((80 + GET_SCALING(caster, mastery) * 1.0)) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true);
        ShowEnemyDamageOverlays(damage, false);
        sprintf(strnum, "%.0f", ((80 + GET_SCALING(caster, mastery) * 1.0)) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true));
        result = CombineStrings("Deal ", strnum);
        result = CombineStrings(result, " (80 + 100% Mastery) damage to an enemy.");
        return result;
    case AB_FIRE_ELEMENTAL_FLARE:
        sprintf(strnum, "%.0f", ((20 + GET_SCALING(caster, mastery) * 0.3)) * CalculateEffectAmplification(caster, true));
        result = CombineStrings("Gain ", strnum);
        result = CombineStrings(result, " (20 + 30% Mastery) Speed and Mastery.");
        return result;
    case AB_FIRE_ELEMENTAL_INFERNO:
        damage = ((30 + GET_SCALING(caster, mastery) * 0.5)) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true);
        ShowEnemyDamageOverlays(damage, false);
        sprintf(strnum, "%.0f", ((30 + GET_SCALING(caster, mastery) * 0.5)) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true));
        result = CombineStrings("Deal ", strnum);
        result = CombineStrings(result, " (30 + 50% Mastery) damage to all enemies.");
        return result;
    case AB_MANRAT_RALLYING_ASSAULT:
        damage = ((50 + GET_SCALING(caster, mastery) * 0.5)) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true);
        ShowEnemyDamageOverlays(damage, false);
        sprintf(strnum, "%.0f", ((50 + GET_SCALING(caster, mastery) * 0.5)) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true));
        result = CombineStrings("Deal ", strnum);
        result = CombineStrings(result, " (50 + 50% Mastery) damage to an enemy and give all allies ");
        sprintf(strnum, "%.0f", ((20 + GET_SCALING(caster, mastery) * 0.3)) * CalculateEffectAmplification(caster, true));
        result = CombineStrings(result, strnum);
        result = CombineStrings(result, " (20 + 30% Mastery) Speed.");
        return result;
    case AB_MANRAT_STRUGGLE:
        damage = ((30 + GET_SCALING(caster, mastery) * 0.3)) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true);
        ShowEnemyDamageOverlays(damage, false);
        sprintf(strnum, "%.0f", ((30 + GET_SCALING(caster, mastery) * 0.3)) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true));
        result = CombineStrings("Deal ", strnum);
        result = CombineStrings(result, " (30 + 30% Mastery) damage to all enemies.");
        return result;
    case AB_MANRAT_PINPOINT:
        result = "Apply Pain to an enemy equal to 5 + 5% of their Defense.";
        return result;
    case AB_FROG_FLY_STINK:
        sprintf(strnum, "%.0f", ((50 + GET_SCALING(caster, mastery) * 0.3)));
        result = CombineStrings("Apply ", strnum);
        result = CombineStrings(result, " (50 + 30\% Mastery) Exhaustion to an enemy and give them half that much Target Priority.");
        return result;
    case AB_FROG_FLY_BUZZ:
        ShowEnemyDamageOverlays(((20 + GET_SCALING(caster, speed) * 0.1)) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true), false);
        sprintf(strnum, "%.0f", ((20 + GET_SCALING(caster, speed) * 0.1)) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true));
        result = CombineStrings("Deal ", strnum);
        result = CombineStrings(result, " (20 + 10\% Speed) damage to an enemy and become Untargetable for 200 moments.");
        return result;
    case AB_FROG_DEVOUR:
        ShowEnemyDamageOverlays(((50 + GET_SCALING(caster, mastery) * 0.5)) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true), false);
        sprintf(strnum, "%.0f", ((50 + GET_SCALING(caster, mastery) * 0.5)) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true));
        result = CombineStrings("Deal ", strnum);
        result = CombineStrings(result, " (50 + 50\% Mastery) damage to an enemy. ");
        result = CombineStrings(result, "Then, if the sum of its health and stamina are less than 500, swallow it whole.");
        return result;
    case AB_FROG_STOMP:
        ShowEnemyDamageOverlays(((25 + 
            (GET_SCALING(caster, mastery) * 0.25)+
            (GET_SCALING(caster, defense) * 0.10)
            )* GetDamageMult(caster) * CalculateEffectAmplification(caster, true)), false);
        sprintf(strnum, "%.0f", ((25 + 
            (GET_SCALING(caster, mastery) * 0.25)+
            (GET_SCALING(caster, defense) * 0.10)
            )* GetDamageMult(caster) * CalculateEffectAmplification(caster, true)));
        result = CombineStrings("Deal ", strnum);
        result = CombineStrings(result, " (25 + 25\% Mastery + 10\% Defense) damage to an enemy.");
        return result;
    case AB_FROG_SING:
        sprintf(strnum, "%.0f",(20 + GET_SCALING(caster, defense) * 0.1));
        result = CombineStrings("Give every ally ", strnum);
        result = CombineStrings(result, " (20 + 10% Defense) Mastery.");
        return result;
    case AB_QPIG_ROB:
        ShowEnemyDamageOverlays((100 + (GET_SCALING(caster, mastery) * 0.30) + (GET_SCALING(caster, speed) * 0.1))* GetDamageMult(caster) * CalculateEffectAmplification(caster, true), false);
        sprintf(strnum, "%.0f",(100 + (GET_SCALING(caster, mastery) * 0.30) + (GET_SCALING(caster, speed) * 0.1))* GetDamageMult(caster) * CalculateEffectAmplification(caster, true));
        result = CombineStrings("Deal ", strnum);
        result = CombineStrings(result, " (100 + 30% Mastery + 10% Speed) Damage, then permanently steal an item from their person if you haven't done so already.");
        return result;
    case AB_QPIG_TACKLE:
        ShowEnemyDamageOverlays((150 + (GET_SCALING(caster, mastery) * 0.40))* GetDamageMult(caster) * CalculateEffectAmplification(caster, true), false);
        sprintf(strnum, "%.0f",(150 + (GET_SCALING(caster, mastery) * 0.40))* GetDamageMult(caster) * CalculateEffectAmplification(caster, true));
        result = CombineStrings("Deal ", strnum);
        result = CombineStrings(result, " (150 + 40% Mastery) Damage and delay the target's turn by ");
        sprintf(strnum, "%d", GET_SCALING(caster, speed));
        result = CombineStrings(result, strnum);
        result = CombineStrings(result, " (100% Speed) moments.");
        return result;
    case AB_QPIG_SPRINT:
        sprintf(strnum, "%.0f",(GET_SCALING(caster, mastery) * 0.4));
        result = CombineStrings("Gain ", strnum);
        result = CombineStrings(result, " (40% Mastery) Speed.");
        return result;
    case AB_TWYRM_VENOM_SPIT:
        ShowEnemyDamageOverlays((120 + (GET_SCALING(caster, mastery) * 0.50))* GetDamageMult(caster) * CalculateEffectAmplification(caster, true), false);
        sprintf(strnum, "%.0f",(120 + (GET_SCALING(caster, mastery) * 0.50))* GetDamageMult(caster) * CalculateEffectAmplification(caster, true));
        result = CombineStrings("Deal ", strnum);
        result = CombineStrings(result, " (120 + 50% Mastery) Damage and apply 40 Bleed to self.");
        return result;
    case AB_TWYRM_IMPEDE:
        result = "An enemy loses 30% of their Speed, Defense and Target Priotity.";
        return result;
    case AB_TWYRM_CLAMP_DOWN:
        ShowEnemyDamageOverlays((50 + (GET_SCALING(caster, mastery) * 0.60))* GetDamageMult(caster) * CalculateEffectAmplification(caster, true), false);
        sprintf(strnum, "%.0f",(50 + (GET_SCALING(caster, mastery) * 0.60))* GetDamageMult(caster) * CalculateEffectAmplification(caster, true));
        result = CombineStrings("Deal ", strnum);
        result = CombineStrings(result, " (50 + 60% Mastery) Damage and reduce the target's Mastery by ");
        sprintf(strnum, "%.0f",(60 + (GET_SCALING(caster, mastery) * 0.20))* CalculateEffectAmplification(caster, true));
        result = CombineStrings(result, strnum);
        result = CombineStrings(result, " (60 + 20% Mastery) for 500 moments.");
        return result;
    case AB_TRAPPER_SET_TRAP:
        result = "Set up Snaptraps.";
        return result;
    case AB_TRAPPER_CBOLT:
        damage = ((100 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 1.0)) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true);
        ShowEnemyDamageOverlays(damage, false);
        sprintf(strnum, "%.0f", ((100 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 1.0)) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true));
        result = CombineStrings("Deal ", strnum);
        sprintf(strnum, "%.0f", ((300 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 3.0)) * CalculateEffectAmplification(caster, true));
        result = CombineStrings(result, " (100 + 100% Mastery) Damage and apply Confusion for ");
        result = CombineStrings(result, strnum);
        result = CombineStrings(result, " (300 + 300% Mastery) moments to an enemy.");
        return result;
    case AB_TRAPPER_DBOLT:
        damage = ((100 + GET_SCALING(caster, mastery) * 1.5 + GET_SCALING(caster, speed) * .5)) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true);
        ShowEnemyDamageOverlays(damage, false);
        sprintf(strnum, "%.0f", ((100 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 1.0)) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true));
        result = CombineStrings("Deal ", strnum);
        sprintf(strnum, "%.0f", ((400 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 4.0)) * CalculateEffectAmplification(caster, true));
        result = CombineStrings(result, " (100 + 150% Mastery + 50% Speed) Damage to an enemy.");
        return result;
    case AB_TRAPPER_HAZE:
        int trapperHazeConfusion = ((100 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 1.5)) * CalculateEffectAmplification(caster, true);
        int trapperHazeSpeed = (((caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * .15));
        sprintf(strnum, "%d", trapperHazeSpeed);
        result = CombineStrings("Gain ", strnum);
        result = CombineStrings(result, " (15% Mastery) Speed and apply Confusion for ");
        sprintf(strnum, "%d", trapperHazeConfusion);
        result = CombineStrings(result, strnum);
        result = CombineStrings(result, " (100 + 150% Mastery) moments to all enemies.");
        return result;
    case AB_MSAGE_STALWART:
        sprintf(strnum, "%.0f", (60 + (GET_SCALING(caster, speed) * 0.2))* CalculateEffectAmplification(caster, true));
        result = CombineStrings("Give all other allies ", strnum);
        result = CombineStrings(result, strnum);
        result = CombineStrings(result, " (60 + 20% Speed) Armor until next turn.");
        return result;
    case AB_MSAGE_PUNISH:
        sprintf(strnum, "%.0f", ((30 + GET_SCALING(caster, mastery) * 0.5)) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true));
        damage = ((30 + GET_SCALING(caster, mastery) * 0.5)) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true);
        ShowEnemyDamageOverlays(damage, false); // this doesn't take into account the multihit but Gorlak flurry doesn't have damage previews so I'm not suuuure how that'd be handled
        result = CombineStrings("Double the target's Pain. Deal ", strnum);
        result = CombineStrings(result, " (30 + 50% Mastery) damage 2 times.");
        return result;
    case AB_MSAGE_REINFORCEMENTS:
        sprintf(strnum, "%.0f", (GET_SCALING(caster, mastery)) * CalculateEffectAmplification(caster, true));
        result = CombineStrings("Create a Manrat. Give it ", strnum);
        result = CombineStrings(result, " (100% Mastery) Mastery.");
        return result;
    default:
        return "Ability description missing, oopsie!";
    }
}

void CastAbility(ABILITY id, short cost, CreatureStats *caster, CreatureStats **targets, short numberOfTargets)
{
    appState.stateData.gameState.stateData.battleState.takeAnotherTurn = false;
    char *message;
    char strnum[8];
    short primaryEffectValue;
    short multihit = 1;
    bool isCrit = (*caster).baseStats.critCounter >= CRIT_PROGRESS_MAX;
    bool dontResetCritProgress = false;
    bool skipAbility = false;

    if(caster == &appState.stateData.gameState.playerTeam[0].stats || caster == &appState.stateData.gameState.playerTeam[1].stats || caster == &appState.stateData.gameState.playerTeam[2].stats)
        appState.stateData.gameState.stateData.battleState.newMessageCount = 0;

    caster->baseStats.currentStamina -= cost + ((id == AB_WAIT) ? 0 : caster->statusEffects[SE_EXHAUSTION]);

    if(numberOfTargets == 1)
    {
        if(targets[0]->statusEffects[SE_UNTARGETABLE]>0)
        {
            skipAbility = true;
            message = CombineStrings(caster->baseStats.name, "'s ");
            message = CombineStrings(message, InitAbility(id).name);
            message = CombineStrings(message, " has completely missed ");
            message = CombineStrings(message, targets[0]->baseStats.name);
            message = CombineStrings(message, ".");
            AddMessageToFeed(message);
        }
        else if(targets[0]->statusEffects[SE_PROTECTION]>0)
        {
            skipAbility = true;
            targets[0]->statusEffects[SE_PROTECTION] -= 1;
            message = CombineStrings(caster->baseStats.name, "'s ");
            message = CombineStrings(message, InitAbility(id).name);
            message = CombineStrings(message, " was entirely negated by ");
            message = CombineStrings(message, targets[0]->baseStats.name);
            message = CombineStrings(message, "'s Protection.");
            AddMessageToFeed(message);
        }
    }

    if(skipAbility == false)
    {
    switch (id)
    {
    case AB_WAIT:
        dontResetCritProgress = true;
        AddMessageToFeed(CombineStrings(caster->baseStats.name, " does nothing."));
        break;
    case AB_BERSERKER_SWING:
        short berserkerSwingRageGain = ((10 + GET_SCALING(caster, mastery) * 0.1)) * CalculateEffectAmplification(caster, false);
        ApplyStatusEffect(caster, SE_BERSERK, berserkerSwingRageGain,true);
        primaryEffectValue = ((10 + GET_SCALING(caster, mastery) * 0.2)) * CalculateEffectAmplification(caster, true);
        targets[0]->encounterStats.defense -= primaryEffectValue;
        short berserkerSwingDamage =  ((40 + GET_SCALING(caster, mastery) * 0.8)) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true);
        sprintf(strnum, "%d", primaryEffectValue);
        message = CombineStrings((*caster).baseStats.name, " hacks at ");
        message = CombineStrings(message, targets[0]->baseStats.name);
        message = CombineStrings(message, ", shredding ");
        message = CombineStrings(message, strnum);
        sprintf(strnum, "%d", CalculateDamage(berserkerSwingDamage, targets[0]));
        message = CombineStrings(message, " Defense, dealing ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " damage and gaining ");
        sprintf(strnum, "%d", berserkerSwingRageGain);
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " Berserk.");
        AddMessageToFeed(message);
        AddCreatureToFlicker(targets[0]);
        DealDamage(berserkerSwingDamage, targets[0], false, caster);
        break;
    case AB_BERSERKER_BASH:
        primaryEffectValue = MIN(9999, CalculateDamage(MIN(30000, MAX(0,100+(GET_SCALING(caster, armor) * GET_SCALING(caster, mastery))) 
        * CalculateEffectAmplification(caster, false)
            * (200.0/(200 + targets[0]->baseStats.ticksUntilNextTurn))), targets[0]));
        sprintf(strnum, "%d", primaryEffectValue);
        message = CombineStrings((*caster).baseStats.name, " slams ");
        message = CombineStrings(message, targets[0]->baseStats.name);
        message = CombineStrings(message, " with a shield, delaying their turn by ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " moments.");
        AddMessageToFeed(message);
        AddCreatureToFlicker(targets[0]);
        targets[0]->baseStats.ticksUntilNextTurn += primaryEffectValue;
        break;
    case AB_BERSERKER_BATTLECRY:
        primaryEffectValue = (((caster->baseStats.currentStamina) * 0.5)) * CalculateEffectAmplification(caster, false);
        sprintf(strnum, "%d", primaryEffectValue);
        message = CombineStrings((*caster).baseStats.name, " roars a mighty battlecry, gaining ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " Target Priority and ");
        sprintf(strnum, "%d", primaryEffectValue/2);
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " Berserk.");
        AddMessageToFeed(message);
        AddCreatureToFlicker(caster);
        ApplyStatusEffect(caster, SE_BERSERK, primaryEffectValue/2,true);
        caster->encounterStats.targetPriority += primaryEffectValue;
        caster->baseStats.currentStamina /= 2;
        ApplyStatDebuff(caster, (StatDebuff){2, (StatBonuses){.speed = caster->statusEffects[SE_BERSERK]}});
        break;
    case AB_BERSERKER_BRACE:
        short berserkerBraceArmorGain = ((1 + GET_SCALING(caster, mastery) * 0.05)) * CalculateEffectAmplification(caster, false);
        primaryEffectValue = ((50 + GET_SCALING(caster, mastery) * 0.8)) * CalculateEffectAmplification(caster, false);
        sprintf(strnum, "%d", primaryEffectValue);
        message = CombineStrings((*caster).baseStats.name, " raises his shield, gaining ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " Armor and ");
        sprintf(strnum, "%d", berserkerBraceArmorGain);
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " Defense.");
        AddMessageToFeed(message);
        caster->encounterStats.armor += berserkerBraceArmorGain;
        caster->encounterStats.defense += primaryEffectValue;
        ApplyStatDebuff(caster, (StatDebuff){2, (StatBonuses){.speed = caster->statusEffects[SE_BERSERK]}});
        break;
    case AB_ASSASSIN_SLASH:
        primaryEffectValue = (30 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 0.6) * CalculateEffectAmplification(caster, true);
        short assassinSlashBleed = (15 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 0.2) * CalculateEffectAmplification(caster, true);
        sprintf(strnum, "%d", CalculateDamage(primaryEffectValue, targets[0]));
        message = CombineStrings((*caster).baseStats.name, " slashes ");
        message = CombineStrings(message, targets[0]->baseStats.name);
        message = CombineStrings(message, ", dealing ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " damage and applying ");
        sprintf(strnum, "%d", assassinSlashBleed);
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " Bleed.");
        AddMessageToFeed(message);
        AddCreatureToFlicker(targets[0]);
        targets[0]->statusEffects[SE_BLEED] += assassinSlashBleed;
        DealDamage(primaryEffectValue, targets[0], false, caster);
        break;
    case AB_ASSASSIN_PREPARE:
        primaryEffectValue = (((caster->baseStats.critRate + caster->encounterStats.critRate + caster->itemStats.critRate) * (1 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 0.01)));
        short assassinPrepareCritMult = ((10 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 0.3));
        sprintf(strnum, "%d", primaryEffectValue);
        message = CombineStrings((*caster).baseStats.name, " prepares in the shadows, gaining ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " Crit Progress and  ");
        sprintf(strnum, "%d", assassinPrepareCritMult);
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, "% Crit Bonus.");
        caster->baseStats.critCounter += primaryEffectValue;
        caster->encounterStats.critBonus += assassinPrepareCritMult;
        dontResetCritProgress = true;
        AddMessageToFeed(message);
        break;
    case AB_ASSASSIN_CONCEAL:
        primaryEffectValue = (300 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 1) * CalculateEffectAmplification(caster, false);
        sprintf(strnum, "%d", primaryEffectValue);
        message = CombineStrings((*caster).baseStats.name, " applies a concealing hex to ");
        message = CombineStrings(message, targets[0]->baseStats.name);
        message = CombineStrings(message, " for ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " moments, making them Untargetable.");
        targets[0]->statusEffects[SE_UNTARGETABLE] = primaryEffectValue;
        AddCreatureToFlicker(targets[0]);
        AddMessageToFeed(message);
        break;
    case AB_ASSASSIN_REND:
        primaryEffectValue = (4 * targets[0]->statusEffects[SE_BLEED]) * CalculateEffectAmplification(caster, true);
        sprintf(strnum, "%d", primaryEffectValue);
        message = CombineStrings((*caster).baseStats.name, " rends ");
        message = CombineStrings(message, targets[0]->baseStats.name);
        message = CombineStrings(message, " apart from the inside, dealing ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " unavoidable damage.");
        AddMessageToFeed(message);
        AddCreatureToFlicker(targets[0]);
        DealDamage(primaryEffectValue, targets[0], true, caster);
        break;
    case AB_DUELIST_LUNGE:
        primaryEffectValue = ((60 + GET_SCALING(caster, mastery) * 0.5)) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true);
        sprintf(strnum, "%d", CalculateDamage(primaryEffectValue, targets[0]));
        short duelistLungeSpeed = MIN(10000,((40 + GET_SCALING(caster, mastery) * 0.8)) * CalculateEffectAmplification(caster, false));
        message = CombineStrings((*caster).baseStats.name, " lunges at ");
        message = CombineStrings(message, targets[0]->baseStats.name);
        message = CombineStrings(message, ", dealing ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " damage and gaining ");
        sprintf(strnum, "%d", duelistLungeSpeed);
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " Speed.");
        if(caster->encounterStats.speed + duelistLungeSpeed>10000)
            message = CombineStrings(message, "\nYou've reached the speed limit!");
        AddMessageToFeed(message);
        AddCreatureToFlicker(targets[0]);
        caster->encounterStats.speed = MIN(10000, caster->encounterStats.speed + duelistLungeSpeed);
        DealDamage(primaryEffectValue, targets[0], false, caster);
        break;
    case AB_DUELIST_OPPORTUNITY:
        primaryEffectValue = ((100 + GET_SCALING(caster, mastery) * 0.8
            + GET_SCALING(caster, speed) * 0.1)) * CalculateEffectAmplification(caster, false);
        sprintf(strnum, "%d", primaryEffectValue);
        message = CombineStrings((*caster).baseStats.name, " creates an opening, amplifying the potency of skills by ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, "%, ");
        sprintf(strnum, "%d", appState.stateData.gameState.stateData.battleState.opportunitySkillCountdown);
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " turns from now.");
        AddMessageToFeed(message);
        appState.stateData.gameState.stateData.battleState.opportunityMult = (float)primaryEffectValue / 100.0;
        break;
    case AB_DUELIST_PARRY:
        primaryEffectValue = ((5 + GET_SCALING(caster, speed) * 0.05)) * CalculateEffectAmplification(caster, false);
        sprintf(strnum, "%d", primaryEffectValue);
        message = CombineStrings((*caster).baseStats.name, " assumes a defensive stance, gaining ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " Armor until next turn.");
        AddMessageToFeed(message);
        StatBonuses duelistParryStatBonus = CreateEmptyStatBonuses();
        duelistParryStatBonus.armor = primaryEffectValue;
        StatDebuff duelistParryStatBuff = (StatDebuff){CalculateNextTurnTicks(caster), duelistParryStatBonus};
        LingeringEffect duelistParryEffect = (LingeringEffect){LE_ONHIT_DUELIST_PARRY, CalculateNextTurnTicks(caster), 0};
        ApplyLingeringEffect(caster, duelistParryEffect);
        ApplyStatDebuff(caster, duelistParryStatBuff);
        AddCreatureToFlicker(caster);
        break;
    case AB_DUELIST_BREATH:
        primaryEffectValue = ((50 + GET_SCALING(caster, mastery) * 1.0)) * CalculateEffectAmplification(caster, false);
        sprintf(strnum, "%d", primaryEffectValue);
        caster->baseStats.currentStamina += primaryEffectValue;
        (*caster).baseStats.critCounter += GET_SCALING(caster, critRate);
        message = CombineStrings((*caster).baseStats.name, " takes a steady breath, regaining ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " Stamina and greatly increasing Crit Progress. Their status ailments are partially cleansed.");
        for(int i = 0; i < SE_LENGTH; i++)
        {
            caster->statusEffects[i] /= 2;
        }
        AddMessageToFeed(message);
        break;
    case AB_MONK_MEDITATE:
        dontResetCritProgress = true;
        (*caster).baseStats.critCounter += GET_SCALING(caster, critRate);
        primaryEffectValue = (20 + GET_SCALING(caster, mastery) * 0.2) * CalculateEffectAmplification(caster, false);
        (*caster).encounterStats.mastery += primaryEffectValue;
        sprintf(strnum, "%d", primaryEffectValue);
        message = CombineStrings((*caster).baseStats.name, " meditates, gaining ");
        message = CombineStrings(message, strnum);
        sprintf(strnum, "%d", GET_SCALING(caster, mastery));
        message = CombineStrings(message, " Mastery, for a total of ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, ".");
        AddMessageToFeed(message);
        break;
    case AB_MONK_TRUE_STRIKE:
        primaryEffectValue = (80 + GET_SCALING(caster, mastery) * 1.0) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true);
        sprintf(strnum, "%d", primaryEffectValue);
        message = CombineStrings((*caster).baseStats.name, " uses True Strike, dealing ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " unavoidable damage to ");
        for (int i = 0; i < numberOfTargets; i++)
        {
            if (i == numberOfTargets - 1)
            {
                if (i != 0)
                {
                    message = CombineStrings(message, " and ");
                }
                message = CombineStrings(message, targets[i]->baseStats.name);
                message = CombineStrings(message, ".");
            }
            else
            {
                if (i != 0)
                {
                    message = CombineStrings(message, ", ");
                }
                message = CombineStrings(message, targets[i]->baseStats.name);
            }
        }
        AddMessageToFeed(message);
        for (int i = 0; i < numberOfTargets; i++)
        {
            AddCreatureToFlicker(targets[i]);
            DealDamage(primaryEffectValue, targets[i], true, caster);
        }
        break;
    case AB_MONK_ATTUNEMENT:
        primaryEffectValue = (150 + GET_SCALING(caster, mastery) * 2.0) * CalculateEffectAmplification(caster, false);
        for (int i = 0; i < numberOfTargets; i++)
        {
            targets[i]->encounterStats.shield += primaryEffectValue;
            AddCreatureToFlicker(targets[i]);
        }
        sprintf(strnum, "%d", primaryEffectValue);
        if (isCrit)
        {
            message = CombineStrings((*caster).baseStats.name, " shields their team for ");
            message = CombineStrings(message, strnum);
            message = CombineStrings(message, " hit points.");
        }
        else
        {
            message = CombineStrings((*caster).baseStats.name, " shields ");
            message = CombineStrings(message, targets[0]->baseStats.name);
            message = CombineStrings(message, " for ");
            message = CombineStrings(message, strnum);
            message = CombineStrings(message, " hit points.");
        }
        AddMessageToFeed(message);
        break;
    case AB_MONK_CLEANSE:
        for (int i = 0; i < numberOfTargets; i++)
        {
            AddCreatureToFlicker(targets[i]);
            EmptyStatusEffects(targets[i]);
        }
        if (isCrit)
        {
            message = CombineStrings((*caster).baseStats.name, " cleanses all ailments from every creature on the battlefield.");
        }
        else
        {
            message = CombineStrings((*caster).baseStats.name, " cleanses all ailments from ");
            message = CombineStrings(message, targets[0]->baseStats.name);
            message = CombineStrings(message, ".");
        }
        AddMessageToFeed(message);
        break;
    case AB_FOLEM_STRIKE:
        if ((appState.stateData.gameState.stateData.battleState.fleshGolemSkillMask & (1 << 0)) == false)
        {
            appState.stateData.gameState.stateData.battleState.fleshGolemSkillMask += 1;
        }
        primaryEffectValue = ((GET_SCALING(caster, health) * 0.05 
            + GET_SCALING(caster, mastery) * 0.3)) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true);
        short folemStrikePain = ((GET_SCALING(caster, health) - caster->baseStats.currentHealth) * 0.02 + GET_SCALING(caster, armor)) * CalculateEffectAmplification(caster, true);
        sprintf(strnum, "%d", CalculateDamage(primaryEffectValue, targets[0]));
        message = CombineStrings((*caster).baseStats.name, " slams ");
        message = CombineStrings(message, targets[0]->baseStats.name);
        message = CombineStrings(message, " with a mass of chaotic flesh, dealing ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " damage and applying ");
        sprintf(strnum, "%d",  CalculateStatusEffectValue(targets[0], folemStrikePain, false));
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " Pain.");
        AddCreatureToFlicker(targets[0]);
        AddMessageToFeed(message);
        // >:3
        ApplyStatusEffect(targets[0], SE_PAIN, folemStrikePain,false);
        DealDamage(primaryEffectValue, targets[0], false, caster);
        break;
    case AB_FOLEM_EXPUNGE:
        if ((appState.stateData.gameState.stateData.battleState.fleshGolemSkillMask & (1 << 1)) == false)
        {
            appState.stateData.gameState.stateData.battleState.fleshGolemSkillMask += 2;
        }
        primaryEffectValue = ((GET_SCALING(caster, health) * 0.5)) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true);
        sprintf(strnum, "%d", CalculateDamage(primaryEffectValue, targets[0]));
        short folemExpungeValue = ((GET_SCALING(caster, health) * 0.3)) * CalculateEffectAmplification(caster, true);
        message = CombineStrings((*caster).baseStats.name, " explodes violently with viscera, dealing ");
        message = CombineStrings(message, strnum);
        sprintf(strnum, "%d", CalculateDamage(folemExpungeValue, caster));
        message = CombineStrings(message, " damage to ");
        message = CombineStrings(message, targets[0]->baseStats.name);
        message = CombineStrings(message, " and ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " damage to self.");
        AddCreatureToFlicker(caster);
        AddCreatureToFlicker(targets[0]);
        AddMessageToFeed(message);
        DealDamage(primaryEffectValue, targets[0], false, caster);
        DealDamage(folemExpungeValue, caster, false, caster);
        break;
    case AB_FOLEM_EPIDERMIZE:
        if ((appState.stateData.gameState.stateData.battleState.fleshGolemSkillMask & (1 << 2)) == false)
        {
            appState.stateData.gameState.stateData.battleState.fleshGolemSkillMask += 4;
        }
        primaryEffectValue = ((10 + GET_SCALING(caster, mastery) * 0.9)) * GetDamageMult(caster) * CalculateEffectAmplification(caster, false);
        sprintf(strnum, "%d", primaryEffectValue);
        short folemEpidermizeShield = ((GET_SCALING(caster, health) * 0.1) +
            ((GET_SCALING(caster, health) - caster->baseStats.currentHealth) * 0.2) + 
        GET_SCALING(caster, mastery) * 1.0) * CalculateEffectAmplification(caster, false);
        if(targets[0] == caster)
        {
        message = CombineStrings((*caster).baseStats.name, " rapidly hardens its epidermis into a carapace, gaining ");
        message = CombineStrings(message, strnum);
        sprintf(strnum, "%d", folemEpidermizeShield);
        message = CombineStrings(message, " Defense and ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " Shield points.");
        AddCreatureToFlicker(caster);
        AddMessageToFeed(message);
        caster->encounterStats.defense += primaryEffectValue;
        caster->encounterStats.shield += folemEpidermizeShield;
        }
        else
        {
        message = CombineStrings((*caster).baseStats.name, " embraces ");
        message = CombineStrings(message, targets[0]->baseStats.name);
        sprintf(strnum, "%d", folemEpidermizeShield/2);
        message = CombineStrings(message, " in a flesh cocoon, granting them protection and  ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " Shield points.");
        AddCreatureToFlicker(targets[0]);
        AddMessageToFeed(message);
        targets[0]->encounterStats.shield += folemEpidermizeShield/2;
        ApplyStatusEffect(targets[0], SE_PROTECTION, 1, true);
        }
        break;
    case AB_FOLEM_CRIPPLE:
        if ((appState.stateData.gameState.stateData.battleState.fleshGolemSkillMask & (1 << 3)) == false)
        {
            appState.stateData.gameState.stateData.battleState.fleshGolemSkillMask += 8;
        }
        primaryEffectValue = (((GET_SCALING(caster, health) - caster->baseStats.currentHealth) * 0.1)) * CalculateEffectAmplification(caster, true);
        sprintf(strnum, "%d", CalculateStatusEffectValue(targets[0], primaryEffectValue, false));
        message = CombineStrings((*caster).baseStats.name, " mauls ");
        message = CombineStrings(message, targets[0]->baseStats.name);
        message = CombineStrings(message, " with its exposed endoskeleton, applying ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " Bleed.");
        AddCreatureToFlicker(targets[0]);
        AddMessageToFeed(message);
        ApplyStatusEffect(targets[0], SE_BLEED, primaryEffectValue,false);
        break;
    case AB_FOLEM_MEND:
        if ((appState.stateData.gameState.stateData.battleState.fleshGolemSkillMask & (1 << 4)) == false)
        {
            appState.stateData.gameState.stateData.battleState.fleshGolemSkillMask += 16;
        }
        primaryEffectValue = CalculateDamage(caster->baseStats.currentHealth*0.3, caster);
        sprintf(strnum, "%d", primaryEffectValue);
        message = CombineStrings((*caster).baseStats.name, " loses ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " health while filling ");
        message = CombineStrings(message, targets[0]->baseStats.name);
        message = CombineStrings(message, "'s wounds with malleable tissue, restoring ");
        sprintf(strnum, "%d", (short)(primaryEffectValue * 0.6));
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " Health and cleansing their ailments.");
        AddCreatureToFlicker(targets[0]);
        AddMessageToFeed(message);
        AddCreatureToFlicker(caster);
        caster->baseStats.currentHealth -= primaryEffectValue;
        targets[0]->baseStats.currentHealth += (short)(primaryEffectValue * 0.6);
        if(targets[0]->baseStats.currentHealth > GET_SCALING(targets[0], health))
        {
            targets[0]->baseStats.currentHealth = GET_SCALING(targets[0], health);
        }
        EmptyStatusEffects(targets[0]);
    break;
    case AB_SHAPESHIFTER_SCRATCH:
        primaryEffectValue = (10 + GET_SCALING(caster, mastery) * 2.0) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true);
        sprintf(strnum, "%d", CalculateDamage(primaryEffectValue, targets[0]));
        message = CombineStrings((*caster).baseStats.name, " scratches ");
        message = CombineStrings(message, targets[0]->baseStats.name);
        message = CombineStrings(message, " for ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " damage.");
        AddMessageToFeed(message);
        AddCreatureToFlicker(targets[0]);
        DealDamage(primaryEffectValue, targets[0], false, caster);
        break;
    case AB_SHAPESHIFTER_TRANSFORM:
        if(caster==targets[0])
        {
            AddMessageToFeed("Somehow in its confusion, the Shapeshifter remembers its original form.\nIt feels like home...");
            Character shafter = InitCharacterData(CHAR_SHAPESHIFTER);
            caster->baseStats = shafter.stats.baseStats;
            caster->abilities = shafter.stats.abilities;
            caster->abilityCount = shafter.stats.abilityCount;
            break;
        }
        else if(strcmp(targets[0]->baseStats.name, "Empty Space") == 0)
        {
        message = CombineStrings((*caster).baseStats.name, " becomes an incidental little critter found on the dungeon floor.");
        }
        else if(appState.stateData.gameState.floor%8 == 0 || targets[0]->baseStats.tileset == TL_BIG_CREATURES || targets[0]->baseStats.tileset == TL_BIG_JTAD)
        {
            AddMessageToFeed("Despite best efforts, the Shapeshifter fails to assume that form.");
            AddCreatureToFlicker(caster);
            break;
        }
        else
        {
        message = CombineStrings((*caster).baseStats.name, " becomes ");
        message = CombineStrings(message, targets[0]->baseStats.name);
        message = CombineStrings(message, ".");
        }
        AddMessageToFeed(message);
        char abCount = targets[0]->abilityCount + 1;
        ABILITY *abilities = malloc(abCount * sizeof(int));
        for (int i = 0; i < targets[0]->abilityCount - 1; i++)
        {
            abilities[i] = targets[0]->abilities[i].abilityId;
        }
        abilities[abCount - 2] = AB_SHAPESHIFTER_TRANSFORM;
        abilities[abCount - 1] = AB_WAIT;
        caster->baseStats = targets[0]->baseStats;
        caster->baseStats.color = beige;
        caster->abilities = InitAbilities(abilities, abCount);
        caster->abilityCount = abCount;
        caster->creatureEffect = targets[0]->creatureEffect;
        if(targets[0]->creatureEffect != LE_NONE)
        {
            ApplyLingeringEffect(caster,(LingeringEffect){targets[0]->creatureEffect,0,0,0,true});
        }
        if(strcmp(targets[0]->baseStats.name, "Empty Space") == 0)
        {
            caster->baseStats.health = 1;
            caster->baseStats.currentHealth = 1;
            caster->baseStats.name = "Critter";
            switch(rand()%4)
            {
                case 0: caster->baseStats.tileLookupPosition = (Vector2){8,9}; caster->baseStats.tileset = TL_CREATURES; break;
                case 1: caster->baseStats.tileLookupPosition = (Vector2){10,9}; caster->baseStats.tileset = TL_CREATURES; break;
                case 2: caster->baseStats.tileLookupPosition = (Vector2){0,10}; caster->baseStats.tileset = TL_CREATURES; break;
                case 3: caster->baseStats.tileLookupPosition = (Vector2){6,0}; caster->baseStats.tileset = TL_JTAD; break;
            }
        }
        AddCreatureToFlicker(caster);
        AddCreatureToFlicker(targets[0]);
        break;
    case AB_MAGUS_DISINTEGRATE:
        primaryEffectValue = ((20 + GET_SCALING(caster, mastery) * 1.5) + 
            (GET_SCALING(caster, stamina)-caster->baseStats.currentStamina) * 0.4) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true);
        sprintf(strnum, "%d", CalculateDamage(primaryEffectValue, targets[0]));
        message = CombineStrings((*caster).baseStats.name, " shoots a ray of concentrated arcane energy at ");
        message = CombineStrings(message, targets[0]->baseStats.name);
        message = CombineStrings(message, ", dealing ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " damage.");
        AddMessageToFeed(message);
        AddCreatureToFlicker(targets[0]);
        DealDamage(primaryEffectValue, targets[0], false, caster);
        break;
    case AB_MAGUS_ARCANE_BLAST:
        primaryEffectValue = ((50 + GET_SCALING(caster, mastery) * 0.8) + 
            (GET_SCALING(caster, stamina)-caster->baseStats.currentStamina) * 0.2) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true);
        sprintf(strnum, "%d", primaryEffectValue);
        message = CombineStrings((*caster).baseStats.name, " projects an explosive wave of arcane energy, dealing ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " damage to all enemies.");
        AddMessageToFeed(message);
        for (int i = 0; i < numberOfTargets; i++)
        {
            AddCreatureToFlicker(targets[i]);
            DealDamage(primaryEffectValue, targets[i], false, caster);
        }
        break;
    case AB_MAGUS_TUTOR:
        primaryEffectValue = ((40 + GET_SCALING(caster, mastery) * 0.4)) * CalculateEffectAmplification(caster, false);
        sprintf(strnum, "%d", primaryEffectValue);
        short magusTutorCM = ((10+(GET_SCALING(caster, stamina)-caster->baseStats.currentStamina) * 0.01)) * CalculateEffectAmplification(caster, false);
        if(targets[0] != caster)
        {
            message = CombineStrings((*caster).baseStats.name, " gives ");
            message = CombineStrings(message, targets[0]->baseStats.name);
            message = CombineStrings(message, " a chaotic lecture mid-battle, granting them ");
        }
        else
        {
            message = CombineStrings((*caster).baseStats.name, " takes a moment to study and practice, gaining ");
        }
        message = CombineStrings(message, strnum);
        sprintf(strnum, "%d", magusTutorCM);
        message = CombineStrings(message, " Mastery and ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " Crit Multiplier.");
        AddCreatureToFlicker(targets[0]);
        AddMessageToFeed(message);
        targets[0]->encounterStats.mastery += primaryEffectValue;
        targets[0]->encounterStats.critBonus += magusTutorCM;
        break;
    case AB_MAGUS_SARCOPHAGUS:
        primaryEffectValue = ((GET_SCALING(caster, mastery) * 1.0) + 
            (GET_SCALING(caster, stamina)-caster->baseStats.currentStamina)) * CalculateEffectAmplification(caster, true);
        short magusSarcophagusArmor = ((GET_SCALING(caster, mastery) * 0.05) + 
            (GET_SCALING(caster, stamina)-caster->baseStats.currentStamina) * 0.1) * CalculateEffectAmplification(caster, false);
        sprintf(strnum, "%d", primaryEffectValue);
        message = CombineStrings((*caster).baseStats.name, " entombs ");
        message = CombineStrings(message, targets[0]->baseStats.name);
        message = CombineStrings(message, " in a sarcophagus, granting them ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " Defense and ");
        sprintf(strnum, "%d", magusSarcophagusArmor);
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " Armour until their next turn, but delaying it by a whole another turn.");
        AddCreatureToFlicker(targets[0]);
        AddMessageToFeed(message);
        targets[0]->baseStats.ticksUntilNextTurn += CalculateNextTurnTicks(targets[0]);
        StatBonuses magusSarcophagusBonus = CreateEmptyStatBonuses();
        magusSarcophagusBonus.armor = magusSarcophagusArmor;
        magusSarcophagusBonus.defense = primaryEffectValue;
        StatDebuff magusSarcophagusBuff = (StatDebuff){CalculateNextTurnTicks(caster), magusSarcophagusBonus};
        ApplyStatDebuff(targets[0], magusSarcophagusBuff);
        break;
    case AB_RIPPER_REND:
        primaryEffectValue = (20 + GET_SCALING(caster, mastery) * 0.3) * CalculateEffectAmplification(caster, true);
        sprintf(strnum, "%d", CalculateStatusEffectValue(targets[0], primaryEffectValue, false));
        message = CombineStrings((*caster).baseStats.name, " hacks at ");
        message = CombineStrings(message, targets[0]->baseStats.name);
        message = CombineStrings(message, ", applying ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " Bleed and Pain.");
        AddMessageToFeed(message);
        AddCreatureToFlicker(targets[0]);
        ApplyStatusEffect(targets[0], SE_BLEED, primaryEffectValue,false);
        ApplyStatusEffect(targets[0], SE_PAIN, primaryEffectValue,false);
        DealDamage(0, targets[0], true, caster);
        break;
    case AB_RIPPER_EVISCERATE:
        primaryEffectValue = (2 * (targets[0]->statusEffects[SE_BLEED] + targets[0]->statusEffects[SE_BERSERK] + targets[0]->statusEffects[SE_EXHAUSTION] 
            + targets[0]->statusEffects[SE_PAIN]  + MAX(0,targets[0]->statusEffects[SE_CONFUSION]))) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true);
        sprintf(strnum, "%d", primaryEffectValue);
        message = CombineStrings((*caster).baseStats.name, " tears ");
        message = CombineStrings(message, targets[0]->baseStats.name);
        message = CombineStrings(message, " apart from the inside, dealing ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " damage.");
        AddMessageToFeed(message);
        AddCreatureToFlicker(targets[0]);
        DealDamage(primaryEffectValue, targets[0], false, caster);
        break;
    case AB_RIPPER_STALK:
        primaryEffectValue = (20 + GET_SCALING(caster, mastery) * 0.3) * CalculateEffectAmplification(caster, true);
        sprintf(strnum, "%d", primaryEffectValue);
        message = CombineStrings((*caster).baseStats.name, " conceals ");
        message = CombineStrings(message, targets[0]->baseStats.name);
        message = CombineStrings(message, ", making them Untargetable for 500 moments and giving them ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, "% Crit Bonus.");
        targets[0]->statusEffects[SE_UNTARGETABLE] = 500;
        targets[0]->encounterStats.critBonus += primaryEffectValue;
        AddCreatureToFlicker(targets[0]);
        AddMessageToFeed(message);
        dontResetCritProgress = true;
        break;
    case AB_RIPPER_CHASE:
        if(targets[0]->baseStats.currentHealth <= 0)
        {
            AddMessageToFeed("Chasing the dead didn't prove very exciting.");
            break;
        }
        primaryEffectValue = (200 + GET_SCALING(caster, mastery) * 1.0) * CalculateEffectAmplification(caster, true);
        short ripperChaseMastery = ((GET_SCALING(targets[0], health) - targets[0]->baseStats.currentHealth) * 0.2);
        sprintf(strnum, "%d", CalculateStatusEffectValue(targets[0], primaryEffectValue, false));
        message = CombineStrings((*caster).baseStats.name, " chases ");
        message = CombineStrings(message, targets[0]->baseStats.name);
        message = CombineStrings(message, " maniacally, applying ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " Exhaustion and gaining ");
        sprintf(strnum, "%d", ripperChaseMastery);
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " Mastery through the excitement.");
        ApplyStatusEffect(targets[0], SE_EXHAUSTION, primaryEffectValue,false);
        caster->encounterStats.mastery += ripperChaseMastery;
        AddCreatureToFlicker(targets[0]);
        AddMessageToFeed(message);
        if(targets[0]->baseStats.currentHealth <= 0) appState.stateData.gameState.stateData.battleState.takeAnotherTurn = true;
    break;
    case AB_CULTIST_MADDENING_TOUCH:
        primaryEffectValue = (60 + GET_SCALING(caster, mastery) * 1.0) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true);
        short cultistMadTouchConfusion = (400 + GET_SCALING(caster, mastery) * 4.0) * CalculateEffectAmplification(caster, true);
        sprintf(strnum, "%d", CalculateDamage(primaryEffectValue, targets[0]));
        message = CombineStrings((*caster).baseStats.name, " invades ");
        message = CombineStrings(message, targets[0]->baseStats.name);
        message = CombineStrings(message, "'s mind with incomprehensible visions of the divine, dealing ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " damage and applying ");
        sprintf(strnum, "%d", CalculateStatusEffectValue(targets[0], cultistMadTouchConfusion, false));
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " Confusion.");
        AddMessageToFeed(message);
        AddCreatureToFlicker(targets[0]);
        ApplyStatusEffect(targets[0], SE_CONFUSION, cultistMadTouchConfusion,false);
        DealDamage(primaryEffectValue, targets[0], false, caster);
        break;
    case AB_CULTIST_MANIA:
        primaryEffectValue = (400 + GET_SCALING(caster, mastery) * 3.0) * CalculateEffectAmplification(caster, true);
        short cultistManiaMastery = (100 + GET_SCALING(caster, mastery) * 1.5) * CalculateEffectAmplification(caster, true);
        sprintf(strnum, "%d", primaryEffectValue, targets[0]);
        message = CombineStrings((*caster).baseStats.name, " imbues ");
        message = CombineStrings(message, targets[0]->baseStats.name);
        message = CombineStrings(message, " with eldritch euphoria, granting ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " Stamina Regen, ");
        sprintf(strnum, "%d", cultistManiaMastery);
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " Mastery and inflicts Confusion for 400 moments.");
        AddMessageToFeed(message);
        AddCreatureToFlicker(targets[0]);
        StatBonuses cultistManiaBonus = CreateEmptyStatBonuses();
        cultistManiaBonus.mastery = cultistManiaMastery;
        cultistManiaBonus.staminaRegen = primaryEffectValue;
        StatDebuff cultistManiaBuff = (StatDebuff){400, cultistManiaBonus};
        ApplyStatDebuff(targets[0], cultistManiaBuff);
        ApplyStatusEffect(targets[0], SE_CONFUSION, 400,true);
        break;
    case AB_CULTIST_SUMMON:
        if(targets[0]->baseStats.currentHealth>0)
        {
            Enemy cultistAbortedSummon = InitEnemyData(EN_CULTIST_SUMMON);
            char cultistSummonAbCount = targets[0]->abilityCount + 1;
            ABILITY *cultistSummonAbilities = malloc(cultistSummonAbCount * sizeof(int));
            for (int i = 0; i < targets[0]->abilityCount - 1; i++)
            {
                cultistSummonAbilities[i] = targets[0]->abilities[i].abilityId;
            }
            cultistSummonAbilities[cultistSummonAbCount - 2] = cultistAbortedSummon.stats.abilities[rand()%cultistAbortedSummon.stats.abilityCount-1].abilityId;
            cultistSummonAbilities[cultistSummonAbCount - 1] = AB_WAIT;
            targets[0]->abilities = InitAbilities(cultistSummonAbilities, cultistSummonAbCount);
            targets[0]->abilityCount = cultistSummonAbCount;
            targets[0]->baseStats.color = darkpurple;
            message = CombineStrings("As ", caster->baseStats.name);
            message = CombineStrings(message, "'s summoning ritual fails, ");
            message = CombineStrings(message, targets[0]->baseStats.name);
            message = CombineStrings(message, " is altered by divine influence, becoming more... fungal.");
            AddMessageToFeed(message);
        }
        else
        {
            for(int i = 0; i < 3; i++)
            {
                if(&appState.stateData.gameState.stateData.battleState.enemies[i].stats != targets[0]) continue;

                appState.stateData.gameState.stateData.battleState.enemies[i] = InitEnemyData(EN_CULTIST_SUMMON);
                appState.stateData.gameState.stateData.battleState.enemies[i].stats.baseStats.mastery = 
                    GET_SCALING(caster, mastery) * CalculateEffectAmplification(caster, true);
                appState.stateData.gameState.stateData.battleState.enemies[i].stats.baseStats.speed = 
                    GET_SCALING(caster, speed) * CalculateEffectAmplification(caster, true);
                message = CombineStrings((*caster).baseStats.name, " summons the spawn of The Mindless One, blessing the earth with its presence.");
                AddCreatureToFlicker(targets[0]);
                AddMessageToFeed(message);
            }
        }
        break;
    case AB_CULTIST_PRAY:
        message = CombineStrings((*caster).baseStats.name, " prays to The Mindless One, causing fate to change.");
        AddMessageToFeed(message);
        appState.stateData.gameState.stateData.battleState.prayerFatigue++;
        if(caster->statusEffects[SE_CONFUSION] > 0 || rng_next_u32(&appState.stateData.gameState.stateData.battleState.battleRng) % (450 + GET_SCALING(caster, mastery)*4 
            + appState.stateData.gameState.stateData.battleState.prayerFatigue * 15) < 400 * CalculateEffectAmplification(caster, true))
        {
            CreatureStats* target;
            switch(rand() % 17)
            {
                case 0:
                target = &appState.stateData.gameState.playerTeam[rand()%3].stats;
                (*target).encounterStats.shield += 100;
                message = CombineStrings("The Mindless One grants ", target->baseStats.name);
                message = CombineStrings(message, " 100 Shield.");
                AddMessageToFeed(message);
                break;
                case 1:
                target = &appState.stateData.gameState.stateData.battleState.enemies[rand()%3].stats;
                message = CombineStrings("The Mindless One smites ", target->baseStats.name);
                message = CombineStrings(message, " for 300 damage.");
                AddMessageToFeed(message);
                DealDamage(300, target,false, NULL);
                break;
                case 2:
                Item cultistPrayItem = InitItem(itemPoolTier1[rand() % ITEM_POOL_TIER_ONE_SIZE]);
                message = CombineStrings("The Mindless One conjures ", cultistPrayItem.name);
                message = CombineStrings(message, " inside your shared inventory.");
                AddItemToInventory(cultistPrayItem);
                AddMessageToFeed(message);
                break;
                case 3:
                Character* cultistPrayUpgradeCharacter = &appState.stateData.gameState.playerTeam[rand()%3];
                Item* cultistPrayUpgradeItem = &(*cultistPrayUpgradeCharacter).items[rand()%4];
                if(cultistPrayUpgradeItem->itemId == ITEM_NONE) break;
                cultistPrayUpgradeItem->statBonuses.mastery += 20;
                cultistPrayUpgradeCharacter->stats.itemStats.mastery += 20;
                message = CombineStrings("The Mindless One upgrades ", (*cultistPrayUpgradeItem).name);
                message = CombineStrings(message, " used by ");
                message = CombineStrings(message, (*cultistPrayUpgradeCharacter).stats.baseStats.name);
                message = CombineStrings(message, ", imbuing it with 20 additional Mastery.");
                AddMessageToFeed(message);
                break;
                case 4:
                target = &appState.stateData.gameState.playerTeam[rand()%3].stats;
                (*target).baseStats.currentStamina += 150;
                message = CombineStrings("The Mindless One grants ", target->baseStats.name);
                message = CombineStrings(message, " 150 Stamina.");
                AddMessageToFeed(message);
                break;
                case 5:
                AddMessageToFeed("The Mindless One chirps an alien melody.");
                break;
                case 6:
                target = &appState.stateData.gameState.playerTeam[rand()%3].stats;
                dontResetCritProgress = true;
                (*target).baseStats.critCounter += 50;
                message = CombineStrings("The Mindless One blesses ", target->baseStats.name);
                message = CombineStrings(message, " with luck, granting them 50 Crit Progress.");
                AddMessageToFeed(message);
                break;
                case 7:
                AddMessageToFeed("The Mindless One cackles like mad. Something seems to be different...");
                appState.stateData.gameState.playerTeam[0].stats.baseStats.color = green;
                appState.stateData.gameState.playerTeam[1].stats.baseStats.color = darkpurple;
                appState.stateData.gameState.playerTeam[2].stats.baseStats.color = red;
                break;
                case 8:
                AddMessageToFeed("The Mindless One grants everyone 20 Mastery.");
                appState.stateData.gameState.playerTeam[0].stats.encounterStats.mastery += 20;
                appState.stateData.gameState.playerTeam[1].stats.encounterStats.mastery += 20;
                appState.stateData.gameState.playerTeam[2].stats.encounterStats.mastery += 20;
                appState.stateData.gameState.stateData.battleState.enemies[0].stats.encounterStats.mastery += 20;
                appState.stateData.gameState.stateData.battleState.enemies[1].stats.encounterStats.mastery += 20;
                appState.stateData.gameState.stateData.battleState.enemies[2].stats.encounterStats.mastery += 20;
                break;
                case 9:
                appState.stateData.gameState.stateData.battleState.takeAnotherTurn = true;
                message = CombineStrings("The Mindless One yanks ", caster->baseStats.name);
                message = CombineStrings(message, " outside the flow of time, granting them an additional turn.");
                AddMessageToFeed(message);
                break;
                case 10:
                target = &appState.stateData.gameState.playerTeam[rand()%3].stats;
                dontResetCritProgress = true;
                EmptyStatusEffects(target);
                message = CombineStrings("The Mindless One cures ", target->baseStats.name);
                message = CombineStrings(message, " of all ailments.");
                AddMessageToFeed(message);
                break;
                case 11:
                AddMessageToFeed("The Mindless One elevates the battleground. You've seen those surroundings before.");
                appState.stateData.gameState.floor -= 1;
                if(appState.stateData.gameState.floor < 1) appState.stateData.gameState.floor = 1;
                break;
                case 12:
                target = &appState.stateData.gameState.playerTeam[rand()%3].stats;
                (*target).itemStats.health += 200;
                message = CombineStrings("The Mindless One makes ", target->baseStats.name);
                message = CombineStrings(message, " a little fatter.");
                AddMessageToFeed(message);
                break;
                case 13:
                target = &appState.stateData.gameState.playerTeam[rand()%3].stats;
                if((*target).baseStats.currentHealth > 0) break;
                (*target).baseStats.currentHealth = 200;
                (*target).baseStats.color = orange;
                (*target).encounterStats.speed -= 50;
                message = CombineStrings("The Mindless One raises ", target->baseStats.name);
                message = CombineStrings(message, " from the dead. Something's off...");
                AddMessageToFeed(message);
                break;
                case 14:
                AddMessageToFeed("Suddenly the world seems a little nicer.");
                appState.stateData.gameState.karmicBalance += 1;
                break;
                case 15:
                target = &appState.stateData.gameState.playerTeam[rand()%3].stats;
                ApplyStatusEffect(target, SE_PROTECTION, 2,true);
                message = CombineStrings("The Mindless One blankets ", target->baseStats.name);
                message = CombineStrings(message, " in an aura of good fortune.");
                AddMessageToFeed(message);
                break;
                default:
                AddMessageToFeed("The Mindless One laughs jubilantly, the otherworldly voice echoing across the cave system.");
                break;
            }

            if(appState.stateData.gameState.stateData.battleState.enemies[1].enemyId == EN_GORLAK)
            {
                if(rand()%10<4)
                {
                    AddMessageToFeed("The Mindless One bargains with the Gorlak, asking for mercy. The Gorlak smirks at your adventuring party, walking away while leaving a little gift.");
                    appState.stateData.gameState.stateData.battleState.enemies[1].stats.baseStats.currentHealth = 0;
                }
            }
        }
        break;
    case AB_WOLF_BITE:
        primaryEffectValue = (50 + GET_SCALING(caster, mastery) * 0.8) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true);
        short wolfBiteBerserk = (40 + GET_SCALING(caster, mastery) * 0.8) * CalculateEffectAmplification(caster, true);
        sprintf(strnum, "%d", CalculateDamage(primaryEffectValue, targets[0]));
        message = CombineStrings((*caster).baseStats.name, " bites ");
        message = CombineStrings(message, targets[0]->baseStats.name);
        message = CombineStrings(message, ", dealing ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " damage and aggravating the wound.");
        AddMessageToFeed(message);
        AddCreatureToFlicker(targets[0]);
        LingeringEffect wolfBiteEffect = (LingeringEffect){LE_ONHIT_WOLF_BITE, 400, 0, wolfBiteBerserk};
        ApplyLingeringEffect(targets[0], wolfBiteEffect);
        DealDamage(primaryEffectValue, targets[0], false, caster);
        break;
    case AB_WOLF_HUNT:
        primaryEffectValue = (200 + GET_SCALING(caster, mastery) * 3.0) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true);
        sprintf(strnum, "%d", CalculateDamage(primaryEffectValue, targets[0]));
        message = CombineStrings((*caster).baseStats.name, " springs at ");
        message = CombineStrings(message, targets[0]->baseStats.name);
        message = CombineStrings(message, " with a lethal attack, dealing ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " damage and losing 50 Speed.");
        AddMessageToFeed(message);
        AddCreatureToFlicker(targets[0]);
        caster->encounterStats.speed -= 50;
        DealDamage(primaryEffectValue, targets[0], false, caster);
        break;
    case AB_WOLF_FERAL_AURA:
        primaryEffectValue = (40 + GET_SCALING(caster, mastery) * 0.4) * CalculateEffectAmplification(caster, true);
        for (int i = 0; i < numberOfTargets; i++)
        {
            if(targets[i]->baseStats.currentHealth <= 0) continue;
            if(targets[i] == caster) continue;
            AddCreatureToFlicker(targets[i]);
            ApplyStatusEffect(targets[i], SE_BERSERK, primaryEffectValue,false);
        }
        sprintf(strnum, "%d", primaryEffectValue);
        message = CombineStrings((*caster).baseStats.name, " stands ominously still, applying ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " Berserk to everyone else and gaining 1 Protection.");
        AddMessageToFeed(message);
        if(caster->statusEffects[SE_PROTECTION] < 1) caster->statusEffects[SE_PROTECTION] += 1;
        break;
    case AB_WOLF_PURSUE:
        primaryEffectValue = targets[0]->statusEffects[SE_BERSERK];
        sprintf(strnum, "%d", primaryEffectValue);
        message = CombineStrings((*caster).baseStats.name, " steadily paces behind ");
        message = CombineStrings(message, targets[0]->baseStats.name);
        message = CombineStrings(message, ", removing ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " Speed in their overexertion.");
        AddMessageToFeed(message);
        AddCreatureToFlicker(targets[0]);
        targets[0]->encounterStats.speed -= primaryEffectValue;
        break;
    case AB_GUIDE_RESONANT_STRIKE:
        primaryEffectValue = (20 + GET_SCALING(caster, mastery) * 0.3 +
            MAX(0, GET_SCALING(caster, defense) - 
            GET_SCALING(targets[0], defense))) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true);
        short guideResonantStrikeShield = (50 + GET_SCALING(caster, mastery) * 0.8) * CalculateEffectAmplification(caster, true);
        sprintf(strnum, "%d", CalculateDamage(primaryEffectValue, targets[0]));
        message = CombineStrings((*caster).baseStats.name, " strikes ");
        message = CombineStrings(message, targets[0]->baseStats.name);
        message = CombineStrings(message, " with their bell, dealing ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " damage and gaining ");
        sprintf(strnum, "%d", guideResonantStrikeShield);
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " Shield points.");
        AddMessageToFeed(message);
        AddCreatureToFlicker(targets[0]);
        caster->encounterStats.shield += guideResonantStrikeShield;
        DealDamage(primaryEffectValue, targets[0], false, caster);
        break;
    case AB_GUIDE_HARMONIZE:
        primaryEffectValue = (40 + GET_SCALING(caster, mastery) * 1.0) * CalculateEffectAmplification(caster, true);
        sprintf(strnum, "%d", primaryEffectValue);
        message = CombineStrings((*caster).baseStats.name, " plays a somber note with their bell, attuning the team to its resonance, granting all allies ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " Defense and Poise.");
        AddMessageToFeed(message);
        for (int i = 0; i < numberOfTargets; i++)
        {
            AddCreatureToFlicker(targets[i]);
            targets[i]->encounterStats.defense += primaryEffectValue;
            targets[i]->encounterStats.poise += primaryEffectValue;
        }
        break;
    case AB_GUIDE_DISTRACT:
        primaryEffectValue = (400 + GET_SCALING(caster, mastery) * 2.5) * CalculateEffectAmplification(caster, true);
        sprintf(strnum, "%d", primaryEffectValue);
        message = CombineStrings((*caster).baseStats.name, " creates an aggravating dissonance near ");
        message = CombineStrings(message, targets[0]->baseStats.name);
        message = CombineStrings(message, ", making them the centre of attention for ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " moments.");
        AddMessageToFeed(message);
        AddCreatureToFlicker(targets[0]);
        appState.stateData.gameState.stateData.battleState.distractionTimer = primaryEffectValue;
        for(int i = 0; i < 3; i++)
        {
            if(&appState.stateData.gameState.playerTeam[i].stats == targets[0])
            {
                appState.stateData.gameState.stateData.battleState.distractionTarget = i;
                break;
            }
            if(&appState.stateData.gameState.stateData.battleState.enemies[i].stats == targets[0])
            {
                appState.stateData.gameState.stateData.battleState.distractionTarget = i + 3;
                break;
            }
        }
        break;
    case AB_GUIDE_DANCE_OF_THE_DESPERATE:
        primaryEffectValue = (100 + GET_SCALING(caster, mastery) * 0.6) * CalculateEffectAmplification(caster, true);
        short guideDancePain = (50 + GET_SCALING(caster, mastery) * 1.0) * CalculateEffectAmplification(caster, true);
        sprintf(strnum, "%d", primaryEffectValue, targets[0]);
        message = CombineStrings((*caster).baseStats.name, " enters a feverish dance, granting every ally ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " Stamina and Max Stamina, while applying ");
        sprintf(strnum, "%d", CalculateStatusEffectValue(caster, guideDancePain, false));
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " Pain to self.");
        AddMessageToFeed(message);
        ApplyStatusEffect(caster, SE_PAIN, guideDancePain,false);
        for (int i = 0; i < numberOfTargets; i++)
        {
            AddCreatureToFlicker(targets[i]);
            targets[i]->encounterStats.stamina += primaryEffectValue;
            targets[i]->baseStats.currentStamina += primaryEffectValue;
        }
        break;
    case AB_CULTIST_SPAWN_ENROOT:
        primaryEffectValue = (60 + GET_SCALING(caster, mastery) * 0.8) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true);
        sprintf(strnum, "%d", primaryEffectValue);
        message = CombineStrings((*caster).baseStats.name, " expands its roots, piercing and strangling its allies for ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " damage.");
        AddMessageToFeed(message);
        for (int i = 0; i < numberOfTargets; i++)
        {
            if(targets[i]->baseStats.tileLookupPosition.x == caster->baseStats.tileLookupPosition.x && 
                targets[i]->baseStats.tileLookupPosition.y == caster->baseStats.tileLookupPosition.y &&
                targets[i]->baseStats.tileset == caster->baseStats.tileset) continue;
            AddCreatureToFlicker(targets[i]);
            DealDamage(primaryEffectValue, targets[i], false, caster);
        }
        break;
    case AB_CULTIST_SPAWN_SPORES:
        primaryEffectValue = (400 + GET_SCALING(caster, mastery) * 3.0) * CalculateEffectAmplification(caster, true);
        sprintf(strnum, "%d", primaryEffectValue);
        message = CombineStrings((*caster).baseStats.name, " explodes with its spores, confusing its allies for ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " moments.");
        AddMessageToFeed(message);
        for (int i = 0; i < numberOfTargets; i++)
        {
            if(targets[i]->baseStats.tileLookupPosition.x == caster->baseStats.tileLookupPosition.x && 
                targets[i]->baseStats.tileLookupPosition.y == caster->baseStats.tileLookupPosition.y &&
                targets[i]->baseStats.tileset == caster->baseStats.tileset) continue;
            AddCreatureToFlicker(targets[i]);
            ApplyStatusEffect(targets[i], SE_CONFUSION, primaryEffectValue,false);
        }
        break;
    case AB_CULTIST_SPAWN_GROW:
        primaryEffectValue = ((80 + GET_SCALING(caster, mastery) * 0.8)) * CalculateEffectAmplification(caster, true);
        sprintf(strnum, "%d", primaryEffectValue);
        caster->encounterStats.speed += primaryEffectValue;
        message = CombineStrings((*caster).baseStats.name, " rapidly grows in complexity, giving itself ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " Speed.");
        AddMessageToFeed(message);
        break;
    case AB_CULTIST_SPAWN_INVIGORATE:
        primaryEffectValue = (60 + GET_SCALING(caster, mastery) * 1.0) * CalculateEffectAmplification(caster, false);
        sprintf(strnum, "%d", primaryEffectValue);
        message = CombineStrings((*caster).baseStats.name, " radiates a nurturing aura, granting ");
        message = CombineStrings(message, targets[0]->baseStats.name);
        message = CombineStrings(message, " ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " Stamina.");
        AddMessageToFeed(message);
        AddCreatureToFlicker(targets[0]);
        targets[0]->baseStats.currentStamina += primaryEffectValue;
        break;
    case AB_CULTIST_SPAWN_MIRACLE:
        primaryEffectValue = (50 + GET_SCALING(caster, mastery) * 1.0) * CalculateEffectAmplification(caster, false);
        sprintf(strnum, "%d", primaryEffectValue);
        message = CombineStrings((*caster).baseStats.name, " transmits the divine presence through its mycelium, granting ");
        message = CombineStrings(message, targets[0]->baseStats.name);
        message = CombineStrings(message, " ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " Shield and curing all ailments.");
        AddMessageToFeed(message);
        EmptyStatusEffects(targets[0]);
        AddCreatureToFlicker(targets[0]);
        targets[0]->encounterStats.shield += primaryEffectValue;
        break;
    case AB_BLACK_DRAGON_VITALITY_SAP:
    {
        short totalStaminaDrained = 0;
        for (int i = 0; i < numberOfTargets; i++)
        {
            if ((*targets[i]).baseStats.currentHealth <= 0) continue;
            short drained = (*targets[i]).baseStats.currentStamina / 2;
            (*targets[i]).baseStats.currentStamina -= drained;
            totalStaminaDrained += drained;
        }
        caster->encounterStats.mastery += totalStaminaDrained;
        sprintf(strnum, "%d", totalStaminaDrained);
        message = CombineStrings((*caster).baseStats.name, " gathers living mana from its surroundings with a proud and cruel stare, halving the Stamina of all its opponents and gaining ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " Mastery.");
        AddMessageToFeed(message);
        AddCreatureToFlicker(caster);
        break;
    }
    case AB_BLACK_DRAGON_VISAGE_OF_DEATH:
    {
        int emptySlot = -1;
        for (int i = 0; i < 3; i++)
        {
            if (appState.stateData.gameState.stateData.battleState.enemies[i].stats.baseStats.currentHealth <= 0
                || appState.stateData.gameState.stateData.battleState.enemies[i].enemyId == EN_CULTIST_SUMMON)
            {
                emptySlot = i;
                break;
            }
        }
        if (emptySlot == -1)
        {
            AddMessageToFeed(CombineStrings(caster->baseStats.name, " attempts to summon more undead, but the battlefield is too crowded."));
            break;
        }
        
        CreatureStats visageTarget = *targets[0];

        appState.stateData.gameState.stateData.battleState.enemies[emptySlot].stats = visageTarget;
        short missingHealth = GET_SCALING(&visageTarget, health) - visageTarget.baseStats.currentHealth;
        if (missingHealth < 1) missingHealth = 1;
        appState.stateData.gameState.stateData.battleState.enemies[emptySlot].stats.baseStats.currentHealth = missingHealth;
        appState.stateData.gameState.stateData.battleState.enemies[emptySlot].stats.encounterStats = CreateEmptyStatBonuses();
        appState.stateData.gameState.stateData.battleState.enemies[emptySlot].stats.baseStats.name = CombineStrings("Loss of ", visageTarget.baseStats.name);
        appState.stateData.gameState.stateData.battleState.enemies[emptySlot].stats.baseStats.color = raywhite;
        EmptyLingeringEffects(&appState.stateData.gameState.stateData.battleState.enemies[emptySlot].stats);

        message = CombineStrings((*caster).baseStats.name, " creates a mirror image of ");
        message = CombineStrings(message, targets[0]->baseStats.name);
        message = CombineStrings(message, ", made of everything they've lost along the journey.");
        AddMessageToFeed(message);
        AddCreatureToFlicker(caster);
        break;
    }
    case AB_BLACK_DRAGON_DISINTEGRATION_BREATH:
    {
        primaryEffectValue = (200 + GET_SCALING(caster, mastery) * 0.3);
        sprintf(strnum, "%d", primaryEffectValue);
        message = CombineStrings((*caster).baseStats.name, " exhales a beam of pure annihilation at ");
        message = CombineStrings(message, targets[0]->baseStats.name);
        message = CombineStrings(message, ", dealing ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " unavoidable damage.");
        AddMessageToFeed(message);
        AddCreatureToFlicker(targets[0]);
        DealDamage(primaryEffectValue, targets[0], true, caster);
        break;
    }
    case AB_BLACK_DRAGON_CURSE_OF_WITHERING:
    {
        short curseDuration = (100 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 0.8) * CalculateEffectAmplification(caster, true);
        for (int i = 0; i < numberOfTargets; i++)
        {
            if ((*targets[i]).baseStats.currentHealth <= 0) continue;
            LingeringEffect witheringCurse;
            witheringCurse.effectId = LE_ONABIL_BLACK_DRAGON_CURSE;
            witheringCurse.tickDuration = curseDuration;
            witheringCurse.triggerLimit = 0;
            witheringCurse.isPermanent = false;
            ApplyLingeringEffect((targets[i]), witheringCurse);
        }
        sprintf(strnum, "%d", curseDuration);
        message = CombineStrings((*caster).baseStats.name, " hums in an ancient draconic language, cursing all enemies for ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " moments. Using abilities will now cause Pain and Exhaustion equal to the stamina cost of chosen ability.");
        AddMessageToFeed(message);
        AddCreatureToFlicker(caster);
        break;
    }
    case AB_CAT_WIZARD_ARCANE_BLAST:
        primaryEffectValue = (50 + GET_SCALING(caster, mastery) * 1.0) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true);
        sprintf(strnum, "%d", primaryEffectValue);
        message = CombineStrings((*caster).baseStats.name, " projects an explosive wave of arcane energy, dealing ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " damage to all enemies.");
        AddMessageToFeed(message);
        for (int i = 0; i < numberOfTargets; i++)
        {
            AddCreatureToFlicker(targets[i]);
            DealDamage(primaryEffectValue, targets[i], false, caster);
        }
        break;
    case AB_CAT_WIZARD_CURSE_OF_MEEK:
        targets[0]->encounterStats.mastery -= GET_SCALING(targets[0], mastery) * 0.8;
        sprintf(strnum, "%d", GET_SCALING(targets[0], mastery));
        message = CombineStrings((*caster).baseStats.name, " renders ");
        message = CombineStrings(message, targets[0]->baseStats.name);
        message = CombineStrings(message, " feeble through dark magic, reducing their Mastery down to ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, ".");
        AddMessageToFeed(message);
        break;
    case AB_CAT_WIZARD_HEX_OF_AMBITION:
        primaryEffectValue = targets[0]->baseStats.critCounter * MAX(GET_SCALING(targets[0], critBonus) - 100, 1) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true);
        sprintf(strnum, "%d", CalculateDamage(primaryEffectValue, targets[0]));
        message = CombineStrings((*caster).baseStats.name, " turns ");
        message = CombineStrings(message, targets[0]->baseStats.name);
        message = CombineStrings(message, "'s hopes and aspirations against them, dealing ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " damage and emptying their Crit Progress.");
        AddMessageToFeed(message);
        DealDamage(primaryEffectValue, targets[0], false, caster);
        targets[0]->baseStats.critCounter = 0;
        AddCreatureToFlicker(targets[0]);
        break;
    case AB_CAT_WIZARD_THOUSAND_SCRATCHES:
        primaryEffectValue = GET_SCALING(caster, mastery) * 0.8 * GetDamageMult(caster) * CalculateEffectAmplification(caster, true);
        sprintf(strnum, "%d", CalculateStatusEffectValue(targets[0], primaryEffectValue, false));
        message = CombineStrings((*caster).baseStats.name, " scratches ");
        message = CombineStrings(message, targets[0]->baseStats.name);
        message = CombineStrings(message, " in a flurry, applying ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " Bleed and Pain.");
        AddMessageToFeed(message);
        ApplyStatusEffect(targets[0], SE_PAIN, primaryEffectValue,false);
        ApplyStatusEffect(targets[0], SE_BLEED, primaryEffectValue,false);
        AddCreatureToFlicker(targets[0]);
        break;
    case AB_CAT_WIZARD_CRUSH:
        primaryEffectValue = (GET_SCALING(targets[0], defense) + GET_SCALING(targets[0], health) - targets[0]->baseStats.currentHealth) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true);
        sprintf(strnum, "%d", CalculateDamage(primaryEffectValue, targets[0]));
        message = CombineStrings((*caster).baseStats.name, " crushes ");
        message = CombineStrings(message, targets[0]->baseStats.name);
        message = CombineStrings(message, " with their telekinetic grip, dealing ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " damage.");
        AddMessageToFeed(message);
        DealDamage(primaryEffectValue, targets[0], false, caster);
        AddCreatureToFlicker(targets[0]);
        break;
    case AB_CAT_WIZARD_ERECT_PILLAR:
        if(appState.stateData.gameState.stateData.battleState.enemies[0].stats.baseStats.currentHealth < 1)
        {
            appState.stateData.gameState.stateData.battleState.enemies[0] = InitEnemyData(ENB_CAT_WIZARD_PILLAR);
            AddMessageToFeed("The cat magically assembles an arcane device to its left.");
        }
        else if(appState.stateData.gameState.stateData.battleState.enemies[2].stats.baseStats.currentHealth < 1)
        {
            appState.stateData.gameState.stateData.battleState.enemies[2] = InitEnemyData(ENB_CAT_WIZARD_PILLAR);
            AddMessageToFeed("The cat magically assembles an arcane device to its right.");
        }
        else
        {
            AddMessageToFeed("Seeing that both Arcane Resonators remain intact, Nebulon decides to do something else.");
            ApplyStatDebuff(caster, (StatDebuff){2, (StatBonuses){.speed = 1000}});
        }
        break;
    case AB_CAT_WIZARD_PILLAR_ZAP:
        message = CombineStrings((*caster).baseStats.name, " zaps ");
        message = CombineStrings(message, targets[0]->baseStats.name);
        message = CombineStrings(message, " with arcane energy, dealing 50 unavoidable damage.");
        AddMessageToFeed(message);
        DealDamage(50, targets[0], true, caster);
        AddCreatureToFlicker(targets[0]);
        break;
        case AB_CAT_WIZARD_PILLAR_OVERCLOCK:
        message = CombineStrings((*caster).baseStats.name, " enmeshes its machinery, causing all Arcane Resonators to gain 100 Speed.");
        AddMessageToFeed(message);
        for (int i = 0; i < numberOfTargets; i++)
        {
            if((*targets[i]).baseStats.tileLookupPosition.y == 9) continue;
            AddCreatureToFlicker(targets[i]);
            targets[i]->encounterStats.speed += 100;
        }
        break;
        case AB_CAT_WIZARD_PILLAR_AMPLIFY:
        message = CombineStrings((*caster).baseStats.name, " recalibrates its frequencies, granting all allies 20 Mastery.");
        AddMessageToFeed(message);
        for (int i = 0; i < numberOfTargets; i++)
        {
            AddCreatureToFlicker(targets[i]);
            targets[i]->encounterStats.mastery += 20;
        }
        break;
    case AB_GREEN_DRAGON_THRUM:
        primaryEffectValue = ((100 + GET_SCALING(caster, mastery) * 0.3)) * CalculateEffectAmplification(caster, true);
        sprintf(strnum, "%d", primaryEffectValue);
        message = CombineStrings((*caster).baseStats.name, " flaps its majestic wings with might, applying ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " Exhaustion to all enemies and stripping their Untargetability through the sheer force of the shockwave.");
        AddMessageToFeed(message);
        for (int i = 0; i < numberOfTargets; i++)
        {
            AddCreatureToFlicker(targets[i]);
            ApplyStatusEffect(targets[i], SE_EXHAUSTION, primaryEffectValue, false);
            targets[i]->statusEffects[SE_UNTARGETABLE] = 0;
        }
        break;
    case AB_GREEN_DRAGON_TAIL_SWEEP:
    {
        int casterMissingHealth = MAX(0,GET_SCALING(caster, health) - caster->baseStats.currentHealth);
        primaryEffectValue = (100 + casterMissingHealth * 0.10) * CalculateEffectAmplification(caster, true);
        short tailSweepPain = (50 + casterMissingHealth * 0.05) * CalculateEffectAmplification(caster, true);
        short tailSweepDelay = (short)(casterMissingHealth * 0.60);
        sprintf(strnum, "%d", primaryEffectValue);
        message = CombineStrings((*caster).baseStats.name, " sweeps its hefty tail in a wide arc, dealing ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " damage to all enemies, applying ");
        sprintf(strnum, "%d", tailSweepPain);
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " Pain, and delaying their turns by ");
        sprintf(strnum, "%d", tailSweepDelay);
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " moments.");
        AddMessageToFeed(message);

        for (int i = 0; i < numberOfTargets; i++)
        {
            AddCreatureToFlicker(targets[i]);
            targets[i]->baseStats.ticksUntilNextTurn += tailSweepDelay;
            ApplyStatusEffect(targets[i], SE_PAIN, tailSweepPain, false);
            DealDamage(primaryEffectValue, targets[i], false, caster);
        }
        break;
    }
    case AB_GREEN_DRAGON_FIRE_BREATH:
        primaryEffectValue = (150 + GET_SCALING(caster, mastery) * 1.0
            + (GET_SCALING(caster, health) - caster->baseStats.currentHealth) * 0.15) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true);

        targets[0]->encounterStats.defense -= GET_SCALING(targets[0], defense) / 2;

        sprintf(strnum, "%d", primaryEffectValue);
        message = CombineStrings((*caster).baseStats.name, " breathes a concentrated beam of fire at ");
        message = CombineStrings(message, targets[0]->baseStats.name);
        message = CombineStrings(message, ", halving their Defense and dealing ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " damage.");
        AddMessageToFeed(message);
        AddCreatureToFlicker(targets[0]);
        DealDamage(primaryEffectValue, targets[0], false, caster);
        break;
        case AB_GREEN_DRAGON_STALK:
        if (numberOfTargets < 1)
        {
            AddMessageToFeed("Inanimate targets don't excite the hunting instinct.");
            break;
        }
        primaryEffectValue = GET_SCALING(targets[0], health) - targets[0]->baseStats.currentHealth;
        short stalkMastery = (GET_SCALING(targets[0], stamina) - targets[0]->baseStats.currentStamina) / 2;
        sprintf(strnum, "%d", primaryEffectValue);
        message = CombineStrings((*caster).baseStats.name, " studies ");
        message = CombineStrings(message, targets[0]->baseStats.name);
        message = CombineStrings(message, ", assessing their weakness and getting ready to strike, gaining ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " Shield and ");
        sprintf(strnum, "%d", stalkMastery);
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " Mastery.");
        AddMessageToFeed(message);
        AddCreatureToFlicker(targets[0]);
        caster->encounterStats.shield += primaryEffectValue;
        caster->encounterStats.mastery += stalkMastery;
        break;
    case AB_MIMIC_CHOMP:
        primaryEffectValue = (50 + GET_SCALING(caster, mastery) * 0.2) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true);
        short mimicChompStaminaLoss = (150 + GET_SCALING(caster, mastery) * 0.8) * CalculateEffectAmplification(caster, true);
        sprintf(strnum, "%d", primaryEffectValue);
        message = CombineStrings((*caster).baseStats.name, " bites down on ");
        message = CombineStrings(message, targets[0]->baseStats.name);
        message = CombineStrings(message, ", dealing ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " unavoidable damage. ");
        message = CombineStrings(message, targets[0]->baseStats.name);
        message = CombineStrings(message, " expends ");
        sprintf(strnum, "%d", mimicChompStaminaLoss);
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " Stamina in their struggle to get free.");
        AddMessageToFeed(message);
        AddCreatureToFlicker(targets[0]);
        targets[0]->baseStats.currentStamina -= mimicChompStaminaLoss;
        if(targets[0]->baseStats.currentStamina < 0) targets[0]->baseStats.currentStamina = 0;
        DealDamage(primaryEffectValue, targets[0], true, caster);
        break;
    case AB_MIMIC_IMPALE:
        primaryEffectValue = (150 + GET_SCALING(caster, mastery) * 0.8) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true);
        sprintf(strnum, "%d", primaryEffectValue);
        message = CombineStrings((*caster).baseStats.name, " opens its maw in an explosion of sharp spikes, dealing ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " damage to all enemies.");
        AddMessageToFeed(message);
        for (int i = 0; i < numberOfTargets; i++)
        {
            AddCreatureToFlicker(targets[i]);
            DealDamage(primaryEffectValue, targets[i], false, caster);
        }
        break;
    case AB_MIMIC_PETRIFY:
        primaryEffectValue = (50 + GET_SCALING(caster, mastery) * 1.0) * CalculateEffectAmplification(caster, true);
        sprintf(strnum, "%d", primaryEffectValue);
        message = CombineStrings((*caster).baseStats.name, " stings ");
        message = CombineStrings(message, targets[0]->baseStats.name);
        message = CombineStrings(message, ", injecting them with a petrifying toxin. They gain ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " Defense, and lose ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " Speed.");
        AddMessageToFeed(message);
        targets[0]->encounterStats.defense += primaryEffectValue;
        targets[0]->encounterStats.speed -= primaryEffectValue;
        AddCreatureToFlicker(targets[0]);
        break;
    case AB_BLOFAEWAR_CUT:
        primaryEffectValue = CalculateDamage(((5 + GET_SCALING(caster, mastery) * 0.5)) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true), targets[0]);
        primaryEffectValue = primaryEffectValue < 0 ? 0 : primaryEffectValue;
        sprintf(strnum, "%d", primaryEffectValue);
        message = CombineStrings((*caster).baseStats.name, " cuts ");
        message = CombineStrings(message, targets[0]->baseStats.name);
        message = CombineStrings(message, ", applying ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " Bleed.");
        AddMessageToFeed(message);
        AddCreatureToFlicker(targets[0]);
        DealDamage(0, targets[0], true, caster); // 0 damage proc to cause on-hit reactions
        ApplyStatusEffect(targets[0], SE_BLEED, primaryEffectValue,true);
        break;
    case AB_BLOFAEMYS_INSPIRE:
        primaryEffectValue = 10 * CalculateEffectAmplification(caster, true);
        sprintf(strnum, "%d", primaryEffectValue);
        for (int i = 0; i < numberOfTargets; i++)
        {
            targets[i]->encounterStats.mastery += primaryEffectValue;
        }
        message = CombineStrings((*caster).baseStats.name, " sings an ancient fae hymn, increasing Mastery by ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " for each team member.");
        AddMessageToFeed(message);
        break;
    case AB_BLOFAEMYS_HASTE:
        primaryEffectValue = (40 + GET_SCALING(caster, mastery) * 0.4) * CalculateEffectAmplification(caster, false);
        sprintf(strnum, "%d", primaryEffectValue);
        message = CombineStrings((*caster).baseStats.name, " spurs ");
        message = CombineStrings(message, targets[0]->baseStats.name);
        message = CombineStrings(message, " on, granting ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " Speed.");
        AddMessageToFeed(message);
        AddCreatureToFlicker(targets[0]);
        targets[0]->encounterStats.speed += primaryEffectValue;
        break;
    case AB_BLOFAEMYS_MOCK:
        primaryEffectValue = ((100 + GET_SCALING(caster, mastery) * 5.0)) * CalculateEffectAmplification(caster, true);
        sprintf(strnum, "%d", primaryEffectValue);
        message = CombineStrings((*caster).baseStats.name, " giggles at ");
        message = CombineStrings(message, targets[0]->baseStats.name);
        message = CombineStrings(message, ", delaying their turn by ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " moments out of shyness.");
        AddMessageToFeed(message);
        AddCreatureToFlicker(targets[0]);
        targets[0]->baseStats.ticksUntilNextTurn += primaryEffectValue;
        break;
    case AB_BLOFAEMYS_HARVEST:
        AddMessageToFeed(CombineStrings((*caster).baseStats.name, " pulls a sudden gush of blood out of everyone with their hemokinetic powers."));
        for (int i = 0; i < numberOfTargets; i++)
        {
            if(targets[i]->statusEffects[SE_BLEED] <= 0) continue;
            if(targets[i]->baseStats.currentHealth <= 0) continue;
            DealDamage(targets[i]->statusEffects[SE_BLEED], targets[i], true, caster);
            AddCreatureToFlicker(targets[i]);
        }
        break;
    case AB_CAUCUBE_NIBBLE:
        primaryEffectValue = (30 + GET_SCALING(caster, mastery) * 0.6) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true);
        short caucubeNibbleMasteryLoss = (2 + GET_SCALING(caster, mastery) * 0.2) * CalculateEffectAmplification(caster, true);
        sprintf(strnum, "%d", CalculateDamage(primaryEffectValue, targets[0]));
        message = CombineStrings((*caster).baseStats.name, " covers ");
        message = CombineStrings(message, targets[0]->baseStats.name);
        message = CombineStrings(message, " with digestive oozes, dealing ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " damage and degrading their equipment, lowering their Mastery and Defense by ");
        sprintf(strnum, "%d", caucubeNibbleMasteryLoss);
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, ".");
        AddMessageToFeed(message);
        AddCreatureToFlicker(targets[0]);
        targets[0]->encounterStats.mastery -= caucubeNibbleMasteryLoss;
        targets[0]->encounterStats.defense -= caucubeNibbleMasteryLoss;
        DealDamage(primaryEffectValue, targets[0], false, caster);
        break;
    case AB_CAUCUBE_SPLIT:
        bool hasSummonedCubeling;
        for(int i = 0; i < 3; i++)
            {
                if(appState.stateData.gameState.stateData.battleState.enemies[i].stats.baseStats.currentHealth > 0) continue;

                appState.stateData.gameState.stateData.battleState.enemies[i] = InitEnemyData(EN_CAUSTIC_CUBE_CLONE);
                message = CombineStrings((*caster).baseStats.name, " spawns a Cubeling next to itself.");
                AddCreatureToFlicker(&appState.stateData.gameState.stateData.battleState.enemies[i].stats);
                AddMessageToFeed(message);
                hasSummonedCubeling = true;
                break;
            }
            if(!hasSummonedCubeling)
            {
                message = CombineStrings((*caster).baseStats.name, " attempted to produce a cubeling but there's no more room.");
                AddMessageToFeed(message);
            }
        break;
    case AB_CAUCUBE_METABOLIZE:
        primaryEffectValue = (40 + GET_SCALING(caster, mastery) * 0.2) * CalculateEffectAmplification(caster, true);
        sprintf(strnum, "%d", primaryEffectValue);
        message = CombineStrings((*caster).baseStats.name, " makes its acid more potent and voluminous, gaining 10 Mastery and ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " Shield.");
        AddMessageToFeed(message);
        AddCreatureToFlicker(caster);
        caster->encounterStats.shield += primaryEffectValue;
        caster->encounterStats.mastery += 10;
        break;
    case AB_TOOFAIRY_SUMMON:
        primaryEffectValue = (40 + GET_SCALING(caster, mastery) * 0.5) * CalculateEffectAmplification(caster, true);
        sprintf(strnum, "%d", primaryEffectValue);
        if(appState.stateData.gameState.stateData.battleState.enemies[1].stats.baseStats.currentHealth > 0)
        {
            if(strcmp( appState.stateData.gameState.stateData.battleState.enemies[1].stats.baseStats.name, "Tooth Golem") == 0)
            {
                message = CombineStrings((*caster).baseStats.name, " nurtures the dental abomination, expanding its Health by ");
                message = CombineStrings(message, strnum);
                message = CombineStrings(message, ".");
                AddMessageToFeed(message);
                AddCreatureToFlicker(&appState.stateData.gameState.stateData.battleState.enemies[1].stats);
                appState.stateData.gameState.stateData.battleState.enemies[1].stats.baseStats.health += primaryEffectValue;
                appState.stateData.gameState.stateData.battleState.enemies[1].stats.baseStats.currentHealth += primaryEffectValue;
            }
            else
            {
                message = CombineStrings((*caster).baseStats.name, " causes a sudden spurt of growing teeth inside ");
                message = CombineStrings(message, appState.stateData.gameState.stateData.battleState.enemies[1].stats.baseStats.name);
                message = CombineStrings(message, "'s body, dealing ");
                message = CombineStrings(message, strnum);
                message = CombineStrings(message, " unavoidable internal damage.");
                AddMessageToFeed(message);
                AddCreatureToFlicker(&appState.stateData.gameState.stateData.battleState.enemies[1].stats);
                DealDamage(primaryEffectValue, &appState.stateData.gameState.stateData.battleState.enemies[1].stats,true, caster);
            }
        }
        else
        {
            message = CombineStrings((*caster).baseStats.name, " creates an animate golem out of teeth.");
            AddMessageToFeed(message);
            appState.stateData.gameState.stateData.battleState.enemies[1] = InitEnemyData(EN_TOOTH_GOLEM);
        }
        break;
    case AB_TOOFAIRY_CALCINIZE:
        primaryEffectValue = (10 + GET_SCALING(caster, mastery) * 0.2) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true);
        short toothfairyCalcinizeDelay = (100 + GET_SCALING(caster, mastery) * 1.4) * CalculateEffectAmplification(caster, true);
        sprintf(strnum, "%d", CalculateDamage(primaryEffectValue, targets[0]));
        message = CombineStrings((*caster).baseStats.name, " calcifies ");
        message = CombineStrings(message, targets[0]->baseStats.name);
        message = CombineStrings(message, "'s bones, dealing ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " damage and delaying their turn by ");
        sprintf(strnum, "%d", toothfairyCalcinizeDelay);
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " moments.");
        AddMessageToFeed(message);
        AddCreatureToFlicker(targets[0]);
        targets[0]->baseStats.ticksUntilNextTurn += toothfairyCalcinizeDelay;
        DealDamage(primaryEffectValue, targets[0], false, caster);
        break;
        case AB_TOOFAIRY_BONEDUST:
            primaryEffectValue = 10 * CalculateEffectAmplification(caster, true);
            sprintf(strnum, "%d", primaryEffectValue);
            for (int i = 0; i < numberOfTargets; i++)
            {
                targets[i]->encounterStats.mastery += primaryEffectValue;
                targets[i]->encounterStats.armor += 1;
                AddCreatureToFlicker(targets[i]);
            }
            message = CombineStrings((*caster).baseStats.name, " sprinkles bone dust over its allies, granting ");
            message = CombineStrings(message, strnum);
            message = CombineStrings(message, " Mastery and 1 Armour to each.");
            AddMessageToFeed(message);
            break;
        case AB_TOOTHOLEM_STRIKE:
            primaryEffectValue = (100 + GET_SCALING(caster, mastery) * 0.5) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true);
            short toothgolemStrikePain = (GET_SCALING(caster, defense) * 0.3) * CalculateEffectAmplification(caster, true);
            sprintf(strnum, "%d", CalculateDamage(primaryEffectValue, targets[0]));
            message = CombineStrings((*caster).baseStats.name, " slams its jagged appendage into ");
            message = CombineStrings(message, targets[0]->baseStats.name);
            message = CombineStrings(message, ", dealing ");
            message = CombineStrings(message, strnum);
            message = CombineStrings(message, " damage and applying ");
            sprintf(strnum, "%d", CalculateStatusEffectValue(targets[0], toothgolemStrikePain, false));
            message = CombineStrings(message, strnum);
            message = CombineStrings(message, " Pain.");
            AddMessageToFeed(message);
            AddCreatureToFlicker(targets[0]);
        ApplyStatusEffect(targets[0], SE_PAIN, toothgolemStrikePain,false);
            DealDamage(primaryEffectValue, targets[0], false, caster);
            break;
        case AB_TOOTHOLEM_PROTECT:
            primaryEffectValue = (40 + GET_SCALING(caster, mastery) * 1.0) * CalculateEffectAmplification(caster, true);
            sprintf(strnum, "%d", primaryEffectValue);
            for (int i = 0; i < numberOfTargets; i++)
            {
                targets[i]->encounterStats.defense += 10;
                targets[i]->encounterStats.shield += primaryEffectValue;
                AddCreatureToFlicker(targets[i]);
            }
            message = CombineStrings((*caster).baseStats.name, " creates a protective barrier from excess bone mass, granting 10 Defense and ");
            message = CombineStrings(message, strnum);
            message = CombineStrings(message, " Shield to each.");
            AddMessageToFeed(message);
            break;
        case AB_TOOTHOLEM_HARDEN:
        primaryEffectValue = 100 * CalculateEffectAmplification(caster, true);
        sprintf(strnum, "%d", primaryEffectValue);
        message = CombineStrings((*caster).baseStats.name, " reinforces its exterior, gaining ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " Defense and 3 Armour.");
        AddMessageToFeed(message);
        AddCreatureToFlicker(caster);
        caster->encounterStats.defense += primaryEffectValue;
        caster->encounterStats.armor += 3;
        break;
    case AB_STEVENANT_SIPHON:
        primaryEffectValue = (10 + GET_SCALING(caster, mastery) * 0.2) * CalculateEffectAmplification(caster, true);
        sprintf(strnum, "%d", CalculateStatusEffectValue(targets[0], primaryEffectValue, false));
        message = CombineStrings((*caster).baseStats.name, " siphons ");
        message = CombineStrings(message, targets[0]->baseStats.name);
        message = CombineStrings(message, "'s life force, applying ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " Exhaustion and gaining ");
        sprintf(strnum, "%d", primaryEffectValue);
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " Speed.");
        AddMessageToFeed(message);
        ApplyStatusEffect(targets[0], SE_EXHAUSTION, primaryEffectValue,false);
        caster->encounterStats.speed += primaryEffectValue;
        AddCreatureToFlicker(targets[0]);
        break;
    case AB_STEVENANT_PHASING_STRIKE:
        primaryEffectValue = (30 + GET_SCALING(caster, mastery) * 1.0) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true);
        sprintf(strnum, "%d", CalculateDamage(primaryEffectValue, targets[0]));
        message = CombineStrings((*caster).baseStats.name, " passes through ");
        message = CombineStrings(message, targets[0]->baseStats.name);
        message = CombineStrings(message, " with malice, dealing ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " damage and becoming Untargetable for 200 moments.");
        AddMessageToFeed(message);
        ApplyStatusEffect(caster, SE_UNTARGETABLE, 200,true);
        AddCreatureToFlicker(targets[0]);
        DealDamage(primaryEffectValue, targets[0], false, caster);
        break;
    case AB_STEVENANT_ECTOPLASMIC_MANIFESTATION:
        primaryEffectValue = 20 * CalculateEffectAmplification(caster, true);
        sprintf(strnum, "%d", primaryEffectValue);
        message = CombineStrings((*caster).baseStats.name, " stirs its ectoplasm, gaining ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " Mastery and ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " Defense.");
        AddMessageToFeed(message);
        caster->encounterStats.mastery += primaryEffectValue;
        caster->encounterStats.defense += primaryEffectValue;
        AddCreatureToFlicker(caster);
        break;
    case AB_BANDIT_STRONGMAN_SLAM:
        primaryEffectValue = (100 + GET_SCALING(caster, mastery) * 0.5) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true);
        sprintf(strnum, "%d", CalculateDamage(primaryEffectValue, targets[0]));
        message = CombineStrings((*caster).baseStats.name, " strikes at ");
        message = CombineStrings(message, targets[0]->baseStats.name);
        message = CombineStrings(message, " with all their might, dealing ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " damage.");
        AddMessageToFeed(message);
        AddCreatureToFlicker(targets[0]);
        DealDamage(primaryEffectValue, targets[0], false, caster);
        break;
    case AB_BANDIT_JESTER_MOCK:
        primaryEffectValue = (30 + GET_SCALING(caster, mastery) * 0.6) * CalculateEffectAmplification(caster, true);
        bool jesterMockMimic = false;
        sprintf(strnum, "%d", CalculateStatusEffectValue(targets[0], primaryEffectValue, false));
        message = CombineStrings((*caster).baseStats.name, " points at ");
        message = CombineStrings(message, targets[0]->baseStats.name);
        message = CombineStrings(message, " and says:\n");
        if(strcmp(targets[0]->baseStats.name, "Berserker") == 0)
        {
            switch(rand()%3)
            {
                case 0:
                message = CombineStrings(message, "\"Getting angry? Is that your special power?\"");
                break;
                case 1:
                message = CombineStrings(message, "\"Do they know what happened to your previous party?\"");
                break;
                case 2:
                message = CombineStrings(message, "\"You belong here.\" Cackles.");
                break;
            }
        }
        else if(strcmp(targets[0]->baseStats.name, "Duelist") == 0)
        {
            switch(rand()%3)
            {
                case 0:
                message = CombineStrings(message, "\"You were handed the good life on a platter and you threw it all away just to chase adventure? And I thought I am the clown here.\"");
                break;
                case 1:
                message = CombineStrings(message, "\"What could you possibly be seeking here? Riches? Meaning?\" Snickers.");
                break;
                case 2:
                message = CombineStrings(message, "\"Feeling free yet?\"");
                break;
            }
        }
        else if(strcmp(targets[0]->baseStats.name, "Monk") == 0)
        {
            switch(rand()%5)
            {
                case 0:
                message = CombineStrings(message, "\"Your facade is crumbling.\"");
                break;
                case 1:
                message = CombineStrings(message, "\"Ran out of breath already?\"");
                break;
                case 2:
                message = CombineStrings(message, "\"Something to hide?\"");
                break;
                case 3:
                message = CombineStrings(message, "\"How little you truly know...\"");
                break;
                case 4:
                message = CombineStrings(message, "\"Once a monster, always a monster.\"");
                break;
            }
        }
        else if(strcmp(targets[0]->baseStats.name, "Shapeshifter") == 0)
        {
            switch(rand()%2)
            {
                case 0:
                message = CombineStrings(message, "\"Oh, did you forget how to change forms? Or are you being a burden on purpose?\"");
                break;
                case 1:
                message = CombineStrings(message, "\"Yes, you go, scratch us to death!\" Cackles.");
                break;
            }
        }
        else if(strcmp(targets[0]->baseStats.name, "Flesh Golem") == 0)
        {
            switch(rand()%2)
            {
                case 0:
                message = CombineStrings(message, "\"How do I even insult a walking pile of viscera?\"");
                break;
                case 1:
                message = CombineStrings(message, "\"So are you the party's meal or...?\"");
                break;
            }
        }
        else if(strcmp(targets[0]->baseStats.name, "Magus") == 0)
        {
            switch(rand()%4)
            {
                case 0:
                message = CombineStrings(message, "\"I've heard of the scrawny sorcerer stereotype, but you're really overdoing it.\"");
                break;
                case 1:
                message = CombineStrings(message, "\"Reduced just to your bones, huh? Weren't you supposed to be the smart one?\"");
                break;
                case 2:
                message = CombineStrings(message, "\"Yes, he's disappointed, I will save you the trip.\"");
                break;
                case 3:
                message = CombineStrings(message, "\"Think you're ready to face him again? You idiot.\"");
                break;
            }
        }
        else if(strcmp(targets[0]->baseStats.name, "Ripper") == 0)
        {
            switch(rand()%4)
            {
                case 0:
                message = CombineStrings(message, "\"It's what's inside that matters, right?\" Giggles.");
                break;
                case 1:
                message = CombineStrings(message, "\"What exactly do you need the amulet for? To find yourself someone who won't run away screaming?\"");
                break;
                case 2:
                message = CombineStrings(message, "\"Aww look at you! Being... tolerated.\"");
                break;
                case 3:
                message = CombineStrings(message, "\"We both know they will betray you the moment you stop being useful.\"");
                break;
            }
        }
        else if(strcmp(targets[0]->baseStats.name, "Cultist") == 0)
        {
            switch(rand()%3)
            {
                case 0:
                message = CombineStrings(message, "\"Worshipping a mushroom, huh? The innuendo writes itself.\"");
                break;
                case 1:
                message = CombineStrings(message, "\"My God can beat up your God.\" Snickers.");
                break;
                case 2:
                message = CombineStrings(message, "\"Blind idiot lead by a blind idiot.\"");
                break;
            }
        }
        else if(strcmp(targets[0]->baseStats.name, "Wolf") == 0)
        {
            switch(rand()%4)
            {
                case 0:
                message = CombineStrings(message, "\"Who let the dogs out?\"");
                break;
                case 1:
                message = CombineStrings(message, "\"You will never see them again.\"");
                break;
                case 2:
                message = CombineStrings(message, "\"You don't belong. You'll never belong.\"");
                break;
                case 3:
                message = CombineStrings(message, "\"How does it feel to rely on your lesser? How does it feel to be mistaken for an equal?\"");
                break;
            }
        }
        else if(strcmp(targets[0]->baseStats.name, "Guide") == 0)
        {
            switch(rand()%3)
            {
                case 0:
                message = CombineStrings(message, "\"Your saviour complex is nothing short of pathetic.\"");
                break;
                case 1:
                message = CombineStrings(message, "\"New lambs to a slaughter...\"");
                break;
                case 2:
                message = CombineStrings(message, "\"Are you ready to face their judgement? You really didn't think this through.\"");
                break;
            }
        }
        else if(strcmp(targets[0]->baseStats.name, "Mimic") == 0)
        {
                message = CombineStrings(message, "\"Why are you idiots hauling a whole treasure chest with you?\"");
                jesterMockMimic = true;
        }
        else if(strcmp(targets[0]->baseStats.name, "Strongman") == 0)
        {
                message = CombineStrings(message, "\"Of all the things you could choose to be...\"");
        }
        else if(strcmp(targets[0]->baseStats.name, "Cutpurse") == 0)
        {
                message = CombineStrings(message, "\"Oi Herc, I didn't know you had an ugly twin.\"");
        }
        else if(strcmp(targets[0]->baseStats.name, "Jester") == 0)
        {
                message = CombineStrings(message, "\"That's not funny!\"");
        }
        else if(strcmp(targets[0]->baseStats.name, "Gorlak") == 0)
        {
                message = CombineStrings(message, "\"G-Gorlak?!\"\n");
                message = CombineStrings(message, caster->baseStats.name);
                message = CombineStrings(message, " leaves the battle hastily.");
                caster->baseStats.currentHealth = 0;
        }
        else
        {
            message = CombineStrings(message, "\"What the hell even is that?\"");
        }
        message = CombineStrings(message, "\n");
        message = CombineStrings(message, targets[0]->baseStats.name);
        message = CombineStrings(message, " is enraged and gains ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " Berserk.");
        AddMessageToFeed(message);
        AddCreatureToFlicker(targets[0]);
        if(jesterMockMimic)
        {
            message = CombineStrings((*caster).baseStats.name, " approaches the Mimic chest and tries to open it. The Mimic accepts the easy meal.");
            AddMessageToFeed(message);
            DealDamage(1000, caster, true,targets[0]);
        }
        ApplyStatusEffect(targets[0], SE_BERSERK, primaryEffectValue,false);
        break;
    case AB_BANDIT_JESTER_BACKFLIP:
        message = CombineStrings((*caster).baseStats.name, " performs a spontaeous backflip and yells \"Jester's immunity!\", gaining 300 moments of Untargettability in the process.");
        AddMessageToFeed(message);
        AddCreatureToFlicker(caster);
        caster->statusEffects[SE_UNTARGETABLE] = 300;
        break;
    case AB_BANDIT_JESTER_PRANK:
        primaryEffectValue = (40 + GET_SCALING(caster, mastery) * 0.6) * CalculateEffectAmplification(caster, true);
        sprintf(strnum, "%d", CalculateStatusEffectValue(targets[0], primaryEffectValue, false));
        message = CombineStrings((*caster).baseStats.name, " pulls a mean practical joke on ");
        message = CombineStrings(message, targets[0]->baseStats.name);
        message = CombineStrings(message, ", causing ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " Pain.");
        AddMessageToFeed(message);
        AddCreatureToFlicker(targets[0]);
        ApplyStatusEffect(targets[0], SE_PAIN, primaryEffectValue,false);
        break;
    case AB_BANDIT_CUTPURSE_SHIV:
        primaryEffectValue = (20 + GET_SCALING(caster, mastery) * 0.5) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true);
        sprintf(strnum, "%d", CalculateStatusEffectValue(targets[0], primaryEffectValue, false));
        message = CombineStrings((*caster).baseStats.name, " cuts ");
        message = CombineStrings(message, targets[0]->baseStats.name);
        message = CombineStrings(message, ", applying ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " Bleed.");
        AddMessageToFeed(message);
        AddCreatureToFlicker(targets[0]);
        ApplyStatusEffect(targets[0], SE_BLEED, primaryEffectValue,false);
        break;
    case AB_BANDIT_CUTPURSE_DISCOMBOBULATE:
        primaryEffectValue = (30 + GET_SCALING(caster, mastery) * 0.6) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true);
        sprintf(strnum, "%d", CalculateDamage(primaryEffectValue, targets[0]));
        message = CombineStrings((*caster).baseStats.name, " elbows ");
        message = CombineStrings(message, targets[0]->baseStats.name);
        message = CombineStrings(message, " to the head, dealing ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " damage and applying ");
        sprintf(strnum, "%d", CalculateStatusEffectValue(targets[0], 300, false));
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " Confusion.");
        AddMessageToFeed(message);
        AddCreatureToFlicker(targets[0]);
        ApplyStatusEffect(targets[0], SE_CONFUSION, 300,false);
        DealDamage(primaryEffectValue, targets[0], false, caster);
        break;
    case AB_BANDIT_CUTPURSE_INVIGORATING_SMOKE:
        primaryEffectValue = (20 + GET_SCALING(caster, mastery) * 0.3) * CalculateEffectAmplification(caster, true);
        sprintf(strnum, "%d", primaryEffectValue);
        message = CombineStrings((*caster).baseStats.name, " throws a magical smoke grenade under their feet, applying ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " Shield to all allies and granting them 20 Speed.");
        AddMessageToFeed(message);
        for (int i = 0; i < numberOfTargets; i++)
        {
            AddCreatureToFlicker(targets[i]);
            targets[i]->encounterStats.shield += primaryEffectValue;
            targets[i]->encounterStats.speed += 20;
        }
        break;
    case AB_GORLAK_FLURRY:
        primaryEffectValue = (1 + GET_SCALING(caster, mastery) * 0.5) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true);
        multihit = appState.stateData.gameState.floor + 1;
        sprintf(strnum, "%d", CalculateDamage(primaryEffectValue, targets[0]));
        message = CombineStrings((*caster).baseStats.name, " performs a flurry of stabs against ");
        message = CombineStrings(message, targets[0]->baseStats.name);
        message = CombineStrings(message, ", dealing ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " damage ");
        sprintf(strnum, "%d", multihit);
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " times.");
        AddMessageToFeed(message);
        AddCreatureToFlicker(targets[0]);
        for(int i = 0; i < multihit; i++)
        {
            DealDamage(primaryEffectValue, targets[0], false, caster);
        }
        break;
    case AB_GORLAK_CLAP:
        primaryEffectValue = (20 + GET_SCALING(caster, mastery) * 0.8) * CalculateEffectAmplification(caster, true);
        short gorlakClapConfusion = (250 + GET_SCALING(caster, mastery) * 2.8) * CalculateEffectAmplification(caster, true);
        sprintf(strnum, "%d", primaryEffectValue);
        message = CombineStrings((*caster).baseStats.name, " performs a mighty, incredibly loud clap, applying ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " Pain and ");
        sprintf(strnum, "%d", gorlakClapConfusion);
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " Confusion to the opposing team.");
        AddMessageToFeed(message);
        for (int i = 0; i < numberOfTargets; i++)
        {
            AddCreatureToFlicker(targets[i]);
        ApplyStatusEffect(targets[i], SE_PAIN, primaryEffectValue,false);
        ApplyStatusEffect(targets[i], SE_CONFUSION, gorlakClapConfusion,false);
        }
        break;
    case AB_GORLAK_EQUIP:
        Item gorlakItem = InitItem(itemPoolTier1[rand() % ITEM_POOL_TIER_ONE_SIZE]);
        message = CombineStrings((*caster).baseStats.name, " finds ");
        message = CombineStrings(message, gorlakItem.name);
        message = CombineStrings(message, " in their backpack and puts it on despite already being overdressed. They now seem stronger than before.");
        AddMessageToFeed(message);
        AddCreatureToFlicker(caster);
        caster->encounterStats.armor += gorlakItem.statBonuses.armor;
        caster->encounterStats.critBonus += gorlakItem.statBonuses.critBonus;
        caster->encounterStats.critRate += gorlakItem.statBonuses.critRate;
        caster->encounterStats.health += gorlakItem.statBonuses.health;
        caster->encounterStats.stamina += gorlakItem.statBonuses.stamina;
        caster->encounterStats.staminaRegen += gorlakItem.statBonuses.staminaRegen;
        caster->encounterStats.speed += gorlakItem.statBonuses.speed;
        caster->encounterStats.defense += gorlakItem.statBonuses.defense;
        caster->encounterStats.poise += gorlakItem.statBonuses.poise;
        caster->encounterStats.mastery += gorlakItem.statBonuses.mastery;
        caster->encounterStats.targetPriority += gorlakItem.statBonuses.targetPriority;
        break;
    case AB_GORLAK_POSE:
        primaryEffectValue = (70 + GET_SCALING(caster, mastery) * 1.0) * CalculateEffectAmplification(caster, true);
        sprintf(strnum, "%d", primaryEffectValue);
        message = CombineStrings((*caster).baseStats.name, " strikes an awe-inspiring pose, shining with renewed luster, gaining ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " Shield and 80 Speed.");
        AddMessageToFeed(message);
        AddCreatureToFlicker(caster);
        caster->encounterStats.shield += primaryEffectValue;
        caster->encounterStats.speed += 80;
        switch(rand()%4)
        {
            case 0: caster->baseStats.color = magenta; break;
            case 1: caster->baseStats.color = raywhite; break;
            case 2: caster->baseStats.color = skyblue; break;
            case 3: caster->baseStats.color = gold; break;
        }
        break;
    case AB_ICE_ELEMENTAL_FREEZE:
        primaryEffectValue = ((400 + GET_SCALING(caster, mastery) * 1.0)) * CalculateEffectAmplification(caster, true);
        sprintf(strnum, "%d", primaryEffectValue);
        message = CombineStrings((*caster).baseStats.name, " freezes ");
        message = CombineStrings(message, targets[0]->baseStats.name);
        message = CombineStrings(message, ", delaying their turn by ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " moments.");
        AddMessageToFeed(message);
        AddCreatureToFlicker(targets[0]);
        targets[0]->baseStats.ticksUntilNextTurn += primaryEffectValue;
        break;
    case AB_ICE_ELEMENTAL_SHARDS:
        primaryEffectValue = (50 + GET_SCALING(caster, mastery) * 0.5) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true);
        short iceElemShardsExhaustion = (200 + GET_SCALING(caster, mastery) * 0.5) * CalculateEffectAmplification(caster, true);
        sprintf(strnum, "%d", CalculateDamage(primaryEffectValue, targets[0]));
        message = CombineStrings((*caster).baseStats.name, " shoots shards of ice at ");
        message = CombineStrings(message, targets[0]->baseStats.name);
        message = CombineStrings(message, ", dealing ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " damage and applying ");
        sprintf(strnum, "%d", CalculateStatusEffectValue(targets[0], iceElemShardsExhaustion, false));
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " Exhaustion.");
        AddMessageToFeed(message);
        AddCreatureToFlicker(targets[0]);
        ApplyStatusEffect(targets[0], SE_EXHAUSTION, iceElemShardsExhaustion,false);
        DealDamage(primaryEffectValue, targets[0], false, caster);
        break;
    case AB_ICE_ELEMENTAL_AURA:
        primaryEffectValue = ((60 + GET_SCALING(caster, mastery) * 0.8)) * CalculateEffectAmplification(caster, true);
        sprintf(strnum, "%d", primaryEffectValue);
        message = CombineStrings((*caster).baseStats.name, " creates a chilling aura that engulfs the room, reducing the Speed of the opposing team by ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, ".");
        AddMessageToFeed(message);
        for (int i = 0; i < numberOfTargets; i++)
        {
            AddCreatureToFlicker(targets[i]);
            targets[i]->encounterStats.speed -= primaryEffectValue;
        }
        break;
    case AB_FIRE_ELEMENTAL_FIREBALL:
        primaryEffectValue = (80 + GET_SCALING(caster, mastery) * 1.0) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true);
        sprintf(strnum, "%d", CalculateDamage(primaryEffectValue, targets[0]));
        message = CombineStrings((*caster).baseStats.name, " launches a ball of fire at ");
        message = CombineStrings(message, targets[0]->baseStats.name);
        message = CombineStrings(message, ", dealing ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " damage.");
        AddMessageToFeed(message);
        AddCreatureToFlicker(targets[0]);
        DealDamage(primaryEffectValue, targets[0], false, caster);
        break;
    case AB_FIRE_ELEMENTAL_FLARE:
        primaryEffectValue = (20 + GET_SCALING(caster, mastery) * 0.3) * CalculateEffectAmplification(caster, true);
        sprintf(strnum, "%d", primaryEffectValue);
        message = CombineStrings((*caster).baseStats.name, " flares up, gaining ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " Mastery and Speed.");
        AddMessageToFeed(message);
        AddCreatureToFlicker(caster);
        caster->encounterStats.speed += primaryEffectValue;
        caster->encounterStats.mastery += primaryEffectValue;
        break;
    case AB_FIRE_ELEMENTAL_INFERNO:
        primaryEffectValue = (30 + GET_SCALING(caster, mastery) * 0.5) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true);
        sprintf(strnum, "%d", primaryEffectValue);
        message = CombineStrings((*caster).baseStats.name, " explodes into an inferno, dealing ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " damage to all enemies.");
        AddMessageToFeed(message);
        for (int i = 0; i < numberOfTargets; i++)
        {
            AddCreatureToFlicker(targets[i]);
            DealDamage(primaryEffectValue, targets[i], false, caster);
        }
        break;
    case AB_MANRAT_RALLYING_ASSAULT:
        primaryEffectValue = ((50 + GET_SCALING(caster, mastery) * 0.5)) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true);
        sprintf(strnum, "%d", CalculateDamage(primaryEffectValue, targets[0]));
        short rallyBoost = (((20 + GET_SCALING(caster, mastery) * 0.3)) * CalculateEffectAmplification(caster, true));
        bool isEnemy = true;
        message = CombineStrings((*caster).baseStats.name, " lets out a courageous cry and jabs forward towards ");
        message = CombineStrings(message, targets[0]->baseStats.name);
        message = CombineStrings(message, ", dealing ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " damage and granting its team ");
        sprintf(strnum, "%d", rallyBoost);
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " Speed.");
        AddMessageToFeed(message);
        AddCreatureToFlicker(targets[0]);
        DealDamage(primaryEffectValue, targets[0], false, caster);
        for (int i = 0; i < 3; i++)
        {
            if (caster == &appState.stateData.gameState.playerTeam[i].stats)
            {
                isEnemy = false;
            }
        }
        for (int i = 0; i < 3; i++)
        {
            if (isEnemy == false)
            {
                appState.stateData.gameState.playerTeam[i].stats.encounterStats.speed+=rallyBoost;
            }
            else
            {
                appState.stateData.gameState.stateData.battleState.enemies[i].stats.encounterStats.speed+=rallyBoost;
            }
        }
        break;
    case AB_MANRAT_STRUGGLE:
        primaryEffectValue = ((30 + GET_SCALING(caster, mastery) * 0.3)) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true);
        sprintf(strnum, "%d", primaryEffectValue);
        message = CombineStrings((*caster).baseStats.name, " lashes out desperately, dealing ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " damage to all enemies.");
        AddMessageToFeed(message);
        for (int i = 0; i < numberOfTargets; i++)
        {
            AddCreatureToFlicker(targets[i]);
            DealDamage(primaryEffectValue, targets[i], false, caster);
        }
        break;
    case AB_MANRAT_PINPOINT:
        primaryEffectValue = ((5 + GET_SCALING(targets[0], defense) * 0.05)) * CalculateEffectAmplification(caster, true);
        sprintf(strnum, "%d", primaryEffectValue);
        message = CombineStrings((*caster).baseStats.name, " strikes at the weak points in ");
        message = CombineStrings(message, targets[0]->baseStats.name);
        message = CombineStrings(message, "'s armor, applying ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " Pain.");
        AddMessageToFeed(message);
        AddCreatureToFlicker(targets[0]);
        ApplyStatusEffect(targets[0], SE_PAIN, primaryEffectValue,true);
        break;
    case AB_FROG_FLY_STINK:
        primaryEffectValue = (50 + GET_SCALING(caster, mastery) * 0.3);
        sprintf(strnum, "%d", CalculateStatusEffectValue(targets[0], primaryEffectValue, false));
        message = CombineStrings((*caster).baseStats.name, " emits a most foul odour, applying ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " Exhaustion to ");
        message = CombineStrings(message, targets[0]->baseStats.name);
        sprintf(strnum, "%d", primaryEffectValue/2);
        message = CombineStrings(message, " and raises their target priority by ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, ".");
        AddMessageToFeed(message);

        AddCreatureToFlicker(targets[0]);
        ApplyStatusEffect(targets[0], SE_EXHAUSTION, primaryEffectValue,false);
        targets[0]->encounterStats.targetPriority += primaryEffectValue*0.5;
        break;
    case AB_FROG_FLY_BUZZ:
        primaryEffectValue = ((20 + GET_SCALING(caster, speed) * 0.1) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true));
        sprintf(strnum, "%d", CalculateDamage(primaryEffectValue, targets[0]));
        message = CombineStrings((*caster).baseStats.name, " frantically flies around, dealing ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " damage to ");
        message = CombineStrings(message, targets[0]->baseStats.name);
        message = CombineStrings(message, " and becoming Untargetable for 200 moments.");
        AddMessageToFeed(message);
        for (int i = 0; i < numberOfTargets; i++)
        {
            AddCreatureToFlicker(targets[i]);
            DealDamage(primaryEffectValue, targets[i], false, caster);
        }
        caster->statusEffects[SE_UNTARGETABLE] = 200;
        break; 
    case AB_FROG_STOMP:
        primaryEffectValue = ((25 + 
            (GET_SCALING(caster, mastery) * 0.25)+
            (GET_SCALING(caster, defense) * 0.10)
            ) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true));
        sprintf(strnum, "%d", CalculateDamage(primaryEffectValue, targets[0]));
        message = CombineStrings((*caster).baseStats.name, " launches its full body weight at ");
        message = CombineStrings(message, targets[0]->baseStats.name);
        message = CombineStrings(message, ", dealing ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " damage.");
        AddMessageToFeed(message);
        for (int i = 0; i < numberOfTargets; i++)
        {
            AddCreatureToFlicker(targets[i]);
            DealDamage(primaryEffectValue, targets[i], false, caster);
        }
        break; 
    case AB_FROG_DEVOUR:
        primaryEffectValue = ((50 + (GET_SCALING(caster, mastery) * 0.50)) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true));
        sprintf(strnum, "%d", CalculateDamage(primaryEffectValue, targets[0]));
        message = CombineStrings((*caster).baseStats.name, " fires its tongue at ");
        message = CombineStrings(message, targets[0]->baseStats.name);
        message = CombineStrings(message, " at a blinding speed, dealing ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " damage.");
        AddMessageToFeed(message);
        for (int i = 0; i < numberOfTargets; i++)
        {
            AddCreatureToFlicker(targets[i]);
            DealDamage(primaryEffectValue, targets[i], false, caster);
            int healthcheck = targets[i]->baseStats.currentHealth;
            for (int tmbr = 0; tmbr < 3; tmbr++) {
                if (&appState.stateData.gameState.playerTeam[tmbr].stats == targets[0]) {
                    healthcheck += targets[0]->baseStats.currentStamina;
                }
            }

            if (healthcheck <= 500) {
            
            if (targets[0] != caster) {
                message = CombineStrings("Having sufficiently weakened its prey, ",(*caster).baseStats.name);
                message = CombineStrings(message, " swallows ");
                message = CombineStrings(message, targets[0]->baseStats.name);
                message = CombineStrings(message, " whole, never to be seen again.");
            } else {
                message = CombineStrings("In a curious error, ",(*caster).baseStats.name);
                message = CombineStrings(message, " disapears into its own mouth, never to be seen again.");
            }

            AddMessageToFeed(message);
                //replacement effect
                Enemy example_of_nothing = InitEnemyData(EN_NONE);
                targets[i]->baseStats = example_of_nothing.stats.baseStats;
            }
        }
        break; 
    case AB_FROG_SING:
        primaryEffectValue = (20 + (GET_SCALING(caster, defense) * 0.10));
        sprintf(strnum, "%d", primaryEffectValue);
        message = CombineStrings((*caster).baseStats.name, " croaks out a powerful song, granting each of its allies ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " Mastery.");
        AddMessageToFeed(message);
        for (int i = 0; i < numberOfTargets; i++)
        {
            AddCreatureToFlicker(targets[i]);
            targets[i]->encounterStats.mastery += primaryEffectValue;
        }
        break;
    case AB_QPIG_SPRINT:
        primaryEffectValue = (GET_SCALING(caster, mastery) * 0.4);
        sprintf(strnum, "%d", primaryEffectValue);
        message = CombineStrings((*caster).baseStats.name, " picks up the pace and gains ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " Speed.");
        AddMessageToFeed(message);
        AddCreatureToFlicker(caster);
        caster->encounterStats.speed += primaryEffectValue;
        break;
    case AB_QPIG_TACKLE:
        primaryEffectValue = (150 + (GET_SCALING(caster, mastery) * 0.40))* GetDamageMult(caster) * CalculateEffectAmplification(caster, true);
        sprintf(strnum, "%d", CalculateDamage(primaryEffectValue, targets[0]));
        message = CombineStrings((*caster).baseStats.name, " dashes at ");
        message = CombineStrings(message, targets[0]->baseStats.name);
        message = CombineStrings(message, " and tackles them, dealing ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " damage and delaying their turn by ");
        sprintf(strnum, "%d", GET_SCALING(caster, speed));
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " moments.");
        AddMessageToFeed(message);
        for (int i = 0; i < numberOfTargets; i++)
        {
            AddCreatureToFlicker(targets[i]);
            DealDamage(primaryEffectValue, targets[i], false, caster);
        }
        break; 
    case AB_QPIG_ROB:
        primaryEffectValue = (100 + (GET_SCALING(caster, mastery) * 0.30) + (GET_SCALING(caster, speed) * 0.1))* GetDamageMult(caster) * CalculateEffectAmplification(caster, true);
        sprintf(strnum, "%d", CalculateDamage(primaryEffectValue, targets[0]));
        bool stealing_item = caster->statusEffects[SE_BAGGED] == 0;
        if (stealing_item) {
            short theft_options = 0;
            int theft_slots[4];
            int theft_victim_index = -1;
            
            // find the target's index
            for (int i = 0; i < 3; i++) {
                if (&appState.stateData.gameState.playerTeam[i].stats == targets[0]) {
                    theft_victim_index = i;
                    break;
                }
            }
            // find that target's gear slots
            if (theft_victim_index >= 0) {
                for (int i = 0; i < 4; i++) {
                    if (appState.stateData.gameState.playerTeam[theft_victim_index].items[i].itemId != ITEM_NONE){
                        theft_options +=1;
                        theft_slots[theft_options-1] = i;
                    }
                }
            }
            // if nothing to steal
            if (theft_options == 0) {
                message = CombineStrings((*caster).baseStats.name, " swiftly strikes at ");
                message = CombineStrings(message, targets[0]->baseStats.name);
                message = CombineStrings(message, ", dealing ");
                message = CombineStrings(message, strnum);
                message = CombineStrings(message, " damage, but fails to steal anything.");
            } else {
                // Choose an item slot
                int stolen_item_slot = theft_slots[rand() % theft_options];

                message = CombineStrings((*caster).baseStats.name, " swiftly strikes at ");
                message = CombineStrings(message, targets[0]->baseStats.name);
                message = CombineStrings(message, ", dealing ");
                message = CombineStrings(message, strnum);
                message = CombineStrings(message, " damage and stealing their ");
                message = CombineStrings(message, appState.stateData.gameState.playerTeam[theft_victim_index].items[stolen_item_slot].name);
                message = CombineStrings(message, " right off their person! The item is completely ruined in the process.");
                
                // steal the item for realsies
                
                // remove lingering effect
                Item removedItemExample = InitItem(appState.stateData.gameState.playerTeam[theft_victim_index].items[stolen_item_slot].itemId);
                for (int i = 0; i < LINGERING_EFFECTS; i++)
                { 
                    if (removedItemExample.triggerAbility == targets[0]->lingeringEffects[i].effectId) {
                        targets[0]->lingeringEffects[i].effectId = LE_NONE;
                        targets[0]->lingeringEffects[i].triggerLimit = 0;
                        targets[0]->lingeringEffects[i].tickDuration = 0;
                        break;
                    }
                }
                // remove stats and the actual item
                appState.stateData.gameState.playerTeam[theft_victim_index].items[stolen_item_slot].itemId = ITEM_NONE;
                UnequipItem(&appState.stateData.gameState.playerTeam[theft_victim_index], stolen_item_slot);
                caster->statusEffects[SE_BAGGED] = 1;
            }
        } else {
            message = CombineStrings((*caster).baseStats.name, " swiftly strikes at ");
            message = CombineStrings(message, targets[0]->baseStats.name);
            message = CombineStrings(message, ", dealing ");
            message = CombineStrings(message, strnum);
            message = CombineStrings(message, " damage, opting not to steal any more items.");
        }
        AddMessageToFeed(message);
        for (int i = 0; i < numberOfTargets; i++)
        {
            AddCreatureToFlicker(targets[i]);
            DealDamage(primaryEffectValue, targets[i], false, caster);
        }
        break; 
    case AB_TWYRM_VENOM_SPIT:
        primaryEffectValue = (120 + (GET_SCALING(caster, mastery) * 0.50))* GetDamageMult(caster) * CalculateEffectAmplification(caster, true);
        sprintf(strnum, "%d", CalculateDamage(primaryEffectValue, targets[0]));
        message = CombineStrings((*caster).baseStats.name, " shoots a spout of venom from a newly opened slit in its side, dealing ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " damage to ");
        message = CombineStrings(message, targets[0]->baseStats.name);
        message = CombineStrings(message, " but applying 40 Bleed to themselves.");
        AddMessageToFeed(message);
        ApplyStatusEffect(caster, SE_BLEED, 40,true);
        AddCreatureToFlicker(targets[0]);
        DealDamage(primaryEffectValue, targets[0], false, caster);
        break; 
    case AB_TWYRM_IMPEDE:
        primaryEffectValue = ((GET_SCALING(targets[0], speed) * 0.30)) * CalculateEffectAmplification(caster, true);
        short defenseSap = ((GET_SCALING(targets[0], defense) * 0.30)) * CalculateEffectAmplification(caster, true);
        short targetPriSap = ((GET_SCALING(targets[0], targetPriority) * 0.30)) * CalculateEffectAmplification(caster, true);
        sprintf(strnum, "%d", primaryEffectValue);
        message = CombineStrings("The holes dug by ", (*caster).baseStats.name);
        message = CombineStrings(message, " around their position make the terrain harder for ");
        message = CombineStrings(message, targets[0]->baseStats.name);
        message = CombineStrings(message, " to traverse, causing them to lose ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " Speed, ");
        sprintf(strnum, "%d", defenseSap);
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " Defense, and ");
        sprintf(strnum, "%d", targetPriSap);
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " Target Priority.");
        AddMessageToFeed(message);
        AddCreatureToFlicker(targets[0]);
        targets[0]->encounterStats.speed-=primaryEffectValue;
        targets[0]->encounterStats.defense-=defenseSap;
        targets[0]->encounterStats.targetPriority-=targetPriSap;
        break; 
    case AB_TWYRM_CLAMP_DOWN:
        primaryEffectValue = (50 + (GET_SCALING(caster, mastery) * 0.60))* GetDamageMult(caster) * CalculateEffectAmplification(caster, true);
        short masteryDebuff = -1* (60 + (GET_SCALING(caster, mastery) * 0.20))* CalculateEffectAmplification(caster, true);
        sprintf(strnum, "%d", CalculateDamage(primaryEffectValue, targets[0]));
        message = CombineStrings((*caster).baseStats.name, " bites down as hard as it can on ");
        message = CombineStrings(message, targets[0]->baseStats.name);
        message = CombineStrings(message, " and doesn't let go, dealing ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " damage and reducing their Mastery by ");
        sprintf(strnum, "%d", -masteryDebuff);
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " for 500 moments.");
        AddMessageToFeed(message);
        AddCreatureToFlicker(targets[0]);
        DealDamage(primaryEffectValue, targets[0], false, caster);
        StatBonuses twyrmClampBonus = CreateEmptyStatBonuses();
        twyrmClampBonus.mastery = masteryDebuff;
        StatDebuff twyrmClampDebuff = (StatDebuff){500, twyrmClampBonus};
        ApplyStatDebuff(targets[0], twyrmClampDebuff);
        break;
    case AB_TRAPPER_SET_TRAP:
        bool didSetUpSnaptraps = false;
        for (int i = 0; i < 3; i++) {
            if(appState.stateData.gameState.stateData.battleState.enemies[i].stats.baseStats.currentHealth < 1)
            {
                appState.stateData.gameState.stateData.battleState.enemies[i] = InitEnemyData(EN_SNAPTRAP);
                LingeringEffect le;
                le.effectId = LE_ONHIT_SNAPTRAP;
                le.isPermanent = true;
                ApplyLingeringEffect(&appState.stateData.gameState.stateData.battleState.enemies[i].stats, le);
                didSetUpSnaptraps = true;
            }
        }
        if (didSetUpSnaptraps) {
            message = CombineStrings(caster->baseStats.name, " sets up Snaptraps.");
            AddMessageToFeed(message);
        } else {
            message = CombineStrings(caster->baseStats.name, " fails to set up any more traps.");
            AddMessageToFeed(message);
        }
        break;
    case AB_TRAPPER_CBOLT:
        primaryEffectValue = (100 + GET_SCALING(caster, mastery) * 1.0) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true);
        short ChaosBoltConfusion = (300 + GET_SCALING(caster, mastery) * 3.0) * CalculateEffectAmplification(caster, true);
        sprintf(strnum, "%d", CalculateDamage(primaryEffectValue, targets[0]));
        message = CombineStrings((*caster).baseStats.name, " fires a poisonous dart at ");
        message = CombineStrings(message, targets[0]->baseStats.name);
        message = CombineStrings(message, ", dealing ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " damage and applying ");
        sprintf(strnum, "%d", CalculateStatusEffectValue(targets[0], ChaosBoltConfusion, false));
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " Confusion.");
        AddMessageToFeed(message);
        AddCreatureToFlicker(targets[0]);
        ApplyStatusEffect(targets[0], SE_CONFUSION, ChaosBoltConfusion,false);
        DealDamage(primaryEffectValue, targets[0], false, caster);
        break;
    case AB_TRAPPER_DBOLT:
        primaryEffectValue = (100 + GET_SCALING(caster, mastery) * 1.5 + GET_SCALING(caster, speed) * .5) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true);
        sprintf(strnum, "%d", CalculateDamage(primaryEffectValue, targets[0]));
        message = CombineStrings((*caster).baseStats.name, " fires a massive dart at ");
        message = CombineStrings(message, targets[0]->baseStats.name);
        message = CombineStrings(message, ", dealing ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " damage.");
        AddMessageToFeed(message);
        AddCreatureToFlicker(targets[0]);
        DealDamage(primaryEffectValue, targets[0], false, caster);
        break;
    case AB_TRAPPER_HAZE:
        int trapperHazeConfusion = ((100 + (caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * 1.5)) * CalculateEffectAmplification(caster, true);
        primaryEffectValue = (((caster->baseStats.mastery + caster->encounterStats.mastery + caster->itemStats.mastery) * .15));
        message = CombineStrings((*caster).baseStats.name, " conjures a sweet-smelling haze, applying ");
        sprintf(strnum, "%d", trapperHazeConfusion);
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " confusion to the opposing team, while gaining ");
        sprintf(strnum, "%d", primaryEffectValue);
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " speed.");
        AddMessageToFeed(message);

        AddCreatureToFlicker(caster);
        for (int i = 0; i < numberOfTargets; i++)
        {
            AddCreatureToFlicker(targets[i]);
            ApplyStatusEffect(targets[i], SE_CONFUSION, trapperHazeConfusion,false);
        }
        caster->encounterStats.speed += primaryEffectValue;
        break;
    case AB_MSAGE_STALWART:
        primaryEffectValue = (60 + (GET_SCALING(caster, speed) * 0.2))* CalculateEffectAmplification(caster, true);
        sprintf(strnum, "%d", primaryEffectValue);
        message = CombineStrings((*caster).baseStats.name, " gives a rousing speech, giving all its other allies ");
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " Armor until its next turn.");
        AddMessageToFeed(message);
        for (int i = 0; i < numberOfTargets; i++)
        {
            AddCreatureToFlicker(targets[i]);
            if(targets[i] != caster)
            {
            StatBonuses stall = CreateEmptyStatBonuses();
            stall.armor = primaryEffectValue;
            StatDebuff stallBuff = (StatDebuff){CalculateNextTurnTicks(caster), stall};
            ApplyStatDebuff(targets[i], stallBuff);
            }
        }
        break;
    case AB_MSAGE_PUNISH:
        primaryEffectValue = (30 + GET_SCALING(caster, mastery) * 0.5) * GetDamageMult(caster) * CalculateEffectAmplification(caster, true);
        int painCount = targets[0]->statusEffects[SE_PAIN];
        message = CombineStrings((*caster).baseStats.name, " wrathfully strikes ");
        message = CombineStrings(message, targets[0]->baseStats.name);
        message = CombineStrings(message, " with its staff, applying ");
        sprintf(strnum, "%d", painCount);
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " Pain and dealing ");
        sprintf(strnum, "%d", CalculateDamage(primaryEffectValue, targets[0]));
        message = CombineStrings(message, strnum);
        message = CombineStrings(message, " damage twice.");
        AddMessageToFeed(message);
        AddCreatureToFlicker(targets[0]);
        ApplyStatusEffect(targets[0], SE_PAIN, painCount,false);
        DealDamage(primaryEffectValue, targets[0], false, caster);
        DealDamage(primaryEffectValue, targets[0], false, caster);
        break;
    case AB_MSAGE_REINFORCEMENTS:
        primaryEffectValue = (strnum, "%.0f", (GET_SCALING(caster, mastery)) * CalculateEffectAmplification(caster, true));
        bool hasSummonedRAT;
        for(int i = 0; i < 3; i++)
            {
                if(appState.stateData.gameState.stateData.battleState.enemies[i].stats.baseStats.currentHealth > 0) continue;

                appState.stateData.gameState.stateData.battleState.enemies[i] = InitEnemyData(EN_MANRAT);
                LingeringEffect le;
                le.effectId = LE_ONDTH_MANRAT;
                le.isPermanent = true;
                ApplyLingeringEffect(&appState.stateData.gameState.stateData.battleState.enemies[i].stats, le);
                message = CombineStrings((*caster).baseStats.name, " is joined by an additional Manrat, who gets ");
                sprintf(strnum, "%d", primaryEffectValue);
                message = CombineStrings(message, strnum);
                message = CombineStrings(message, " Mastery.");
                AddCreatureToFlicker(&appState.stateData.gameState.stateData.battleState.enemies[i].stats);
                AddMessageToFeed(message);
                appState.stateData.gameState.stateData.battleState.enemies[i].stats.encounterStats.mastery += primaryEffectValue;
                hasSummonedRAT = true;
                break;
            }
            if(!hasSummonedRAT)
            {
                message = "More Manrats push towards the frontline. The tunnels are too narrow to accomodate them.";
                AddMessageToFeed(message);
            }
        break;
        
    default:
        message = CombineStrings((*caster).baseStats.name, " uses an ability that wasn't implemented yet, how embarassing!");
        AddMessageToFeed(message);
        break;
    }
    }

    for(int i = 0; i<numberOfTargets;i++)
    {
        HandlePain(targets[i], multihit);
    }

    HandleOnAbilityEffects(caster, id,targets,numberOfTargets);

    if (!dontResetCritProgress)
    {
        (*caster).baseStats.critCounter = (*caster).baseStats.critCounter % CRIT_PROGRESS_MAX;
    }
    (*caster).baseStats.critCounter += GET_SCALING(caster, critRate);

    // Monk's quirk
    if (strcmp(caster->baseStats.name, "Monk") == 0)
    {
        if ((*caster).baseStats.critCounter >= CRIT_PROGRESS_MAX)
        {
            if (!DoesAbilityHaveFlag(caster->abilities[1], AF_AOE))
            {
                caster->abilities[1].abilityFlags += AF_AOE;
                caster->abilities[2].abilityFlags += AF_AOE;
                caster->abilities[3].abilityFlags += AF_AOE;
            }
        }
        else
        {
            if (DoesAbilityHaveFlag(caster->abilities[1], AF_AOE))
            {
                caster->abilities[1].abilityFlags -= AF_AOE;
                caster->abilities[2].abilityFlags -= AF_AOE;
                caster->abilities[3].abilityFlags -= AF_AOE;
            }
        }
    }
}
