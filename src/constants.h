#ifndef constants_h
#define constants_h

#include <stdint.h>

#define ARR_SIZE(arr) ( sizeof((arr)) / sizeof((arr[0])) )
#define MAX(x, y) (((x) > (y)) ? (x) : (y))
#define MIN(x, y) (((x) < (y)) ? (x) : (y))

#define CONFIG_FILE "yendor-delve.config"
#define ITEM_SLOTS 4
#define INVENTORY_SIZE 64
#define ITEM_POOL_TIER_ONE_SIZE 31
#define ITEM_POOL_TIER_TWO_SIZE 31
#define ITEM_POOL_TIER_THREE_SIZE 4
#define STAT_DEBUFFS 16
#define LINGERING_EFFECTS 16
#define TURN_PROGNOSES 9
#define OPPORTUNITY_MAX_TURNS 6
#define TURN_ACTION_DURATION (float[]){2.0, 0.9, 0.5, 0.1}
extern const int SCREEN_WIDTH;
extern const int SCREEN_HEIGHT;
extern const int TILE_SIZE;
extern const char *GAME_TITLE;
extern const char *GAME_VERSION_FOOTER;
extern const int PAUSE_MENU_OPTION_COUNT;
extern const char CRIT_PROGRESS_MAX;
extern const float CHARACTER_BLINK_INTERVAL;
extern const float GAME_MESSAGE_DISPLAY_TIME;
extern const float GAME_MESSAGE_DISPLAY_TIME_PER_CHARACTER;

typedef struct RNG {
    uint32_t state;
} RNG;

enum TILESET
{
	TL_CREATURES,
	TL_BIG_CREATURES,
	TL_ITEMS,
	TL_GENERAL,
	TL_JTAD,
	TL_LUNATICDANCER,
	TL_MAGNETER,
	TL_PHOLIDIA,
	TL_QUIEK,
	TL_SOFUS,
	TL_BIG_JTAD,
};

enum APP_STATE
{
	AS_MAIN_MENU,
	AS_SETTINGS,
	AS_GAMEPLAY,
};

enum GAME_STATE
{
	GS_DUNGEON,
	GS_BATTLE,
	GS_CHARACTER_SELECT,
	GS_GAME_OVER,
};

enum BATTLE_STATE
{
	BS_PLAYER_ABILITY_SELECT,
	BS_PLAYER_TARGET_SELECT,
	BS_PLAYER_OVERVIEW,
	BS_ENEMY_TURN,
	BS_SHOW_ABILITY_VFX,
	BS_OPPORTUNITY_CHOICE,
};

enum FONT_SELECTION
{
	FS_FANCY,
	FS_SIMPLE,
};

enum COLOR_SELECTION
{
	CS_CLASSIC,		// by Raylib
	CS_FADING,		// by LunaticDancer
	CS_GREENORANGE,		// by LunaticDancer
	CS_NIGHT_SKY,		// by Jtad
	CS_TOXIC_WASTE,			// by Pholidia
	CS_ELDRITCH_DREAMER,	// by Jtad
	CS_NEON,		// by Jtad
	//CS_EPHEMERA,			// by LunaticDancer
	//CS_DELICIOUS_BLOOD,		// by Jtad
	//CS_OVERGROWN_TEMPLE,		// by Jtad
	CS_CAUTERIZER,		// by Jtad
	CS_LENGTH,
};

enum ACTION_SPEED
{
	ACT_SLOW,
	ACT_REGULAR,
	ACT_FAST,
	ACT_INSTANT,
};

enum MENU_SELECTION
{
	MS_PLAY,
	MS_SETTINGS,
	MS_QUIT,
	MS_LENGTH,
};

enum SETTINGS_SELECTION
{
	SET_ACTION_SPEED,
	SET_FONT,
	SET_PALETTE,
	SET_WINDOWED,
	SET_SFX_VOLUME,
	SET_MUSIC_VOLUME,
	SET_LENGTH,
};

enum CONTROLS
{
	K_UP = 1,
	K_DOWN = 2,
	K_LEFT = 4,
	K_RIGHT = 8,
	K_CONFIRM = 16,
	K_BACK = 32,
};

// UTILITY FUNCTIONS
void rng_init(RNG* rng, uint32_t seed);
uint32_t rng_next_u32(RNG* rng) ;
char* CombineStrings(char* str1, char* str2);
void TrimString(char* s) ;
float ClampFloat(float num, float min, float max);

#endif