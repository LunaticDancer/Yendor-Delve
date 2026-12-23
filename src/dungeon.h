#ifndef dungeon_h
#define dungeon_h

#include "enemy.h"
#include "item.h"

typedef enum ENCOUNTER_ID
{
    ENC_NONE,
    ENCB_DUNGEON_MASTER,
    ENCB_BLACK_DRAGON,
    ENCB_CAT_WIZARD,
    ENCB_GREEN_DRAGON,
    ENCB_CHOIR,
    ENC_BONFIRE,
    ENC_CHEST,
    ENC_MIMIC,
    ENC_BLOOD_FAERIES,
    ENC_CAUSTIC_CUBE,
    ENC_TOOTH_FAERIES,
    ENC_GHOSTS_EASY,
    ENC_BANDITS_EASY,
    ENC_GORLAK,
    ENC_ELEMENTAL_DUO,
    ENC_MANRAT_TROUPE,

    ENC_GIANT_FROG,
    ENC_JAR_CAMP,
    ENC_TUNNEL_WYRMS,
    ENC_TRAPPER,
    ENC_MANRAT_SAGE,
} ENCOUNTER_ID;

extern ENCOUNTER_ID encounterPoolTier1[];
extern ENCOUNTER_ID encounterPoolTier2[];
extern ENCOUNTER_ID encounterPoolTier3[];

typedef struct Encounter
{
    ENCOUNTER_ID id;
    char* name;
    char* welcomeMessage;
    enum TILESET tileset;
    Vector2 tileLookupPosition;
    Color *color;
    char* description;
    ENEMY_ID enemies[3];
    bool hidesLoot;
} Encounter;

ENCOUNTER_ID* SelectRandomEncounters(char floor);
Encounter GetEncounterData(ENCOUNTER_ID);
void InitEncounterPools();
ITEM_ID MatchRewardToEncounter(ENCOUNTER_ID, char);
void InitItemPools();

#endif
