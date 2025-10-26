//CREDITS
//TheXaman:             https://github.com/TheXaman/pokeemerald/tree/tx_debug_system
//CODE USED FROM:
//ketsuban:             https://github.com/pret/pokeemerald/wiki/Add-a-debug-menu
//Pyredrid:             https://github.com/Pyredrid/pokeemerald/tree/debugmenu
//AsparagusEduardo:     https://github.com/AsparagusEduardo/pokeemerald/tree/InfusedEmerald_v2
//Ghoulslash:           https://github.com/ghoulslash/pokeemerald
//Jaizu:                https://jaizu.moe/
//AND OTHER RHH POKEEMERALD-EXPANSION CONTRIBUTORS
#include "global.h"
#include "battle.h"
#include "battle_setup.h"
#include "berry.h"
#include "clock.h"
#include "coins.h"
#include "credits.h"
#include "data.h"
#include "daycare.h"
#include "debug.h"
#include "decoration.h"
#include "decoration_inventory.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "event_scripts.h"
#include "field_message_box.h"
#include "field_screen_effect.h"
#include "field_weather.h"
#include "follower_npc.h"
#include "international_string_util.h"
#include "item.h"
#include "item_icon.h"
#include "list_menu.h"
#include "m4a.h"
#include "main.h"
#include "main_menu.h"
#include "malloc.h"
#include "map_name_popup.h"
#include "menu.h"
#include "money.h"
#include "naming_screen.h"
#include "new_game.h"
#include "overworld.h"
#include "palette.h"
#include "party_menu.h"
#include "pokedex.h"
#include "pokemon.h"
#include "pokemon_icon.h"
#include "pokemon_storage_system.h"
#include "random.h"
#include "region_map.h"
#include "rtc.h"
#include "script.h"
#include "script_pokemon_util.h"
#include "sound.h"
#include "strings.h"
#include "string_util.h"
#include "task.h"
#include "tv.h"
#include "pokemon_summary_screen.h"
#include "wild_encounter.h"
#include "constants/abilities.h"
#include "constants/battle_ai.h"
#include "constants/battle_frontier.h"
#include "constants/coins.h"
#include "constants/decorations.h"
#include "constants/event_objects.h"
#include "constants/expansion.h"
#include "constants/flags.h"
#include "constants/items.h"
#include "constants/map_groups.h"
#include "constants/rgb.h"
#include "constants/songs.h"
#include "constants/species.h"
#include "constants/weather.h"
#include "siirtc.h"
#include "rtc.h"
#include "fake_rtc.h"
#include "save.h"

enum FollowerNPCCreateDebugMenu
{
    DEBUG_FNPC_BRENDAN,
    DEBUG_FNPC_MAY,
    DEBUG_FNPC_STEVEN,
    DEBUG_FNPC_WALLY,
    DEBUG_FNPC_RED,
    DEBUG_FNPC_LEAF,
    DEBUG_FNPC_COUNT,
};

enum FlagsVarsDebugMenu
{
    DEBUG_FLAGVAR_MENU_ITEM_FLAGS,
    DEBUG_FLAGVAR_MENU_ITEM_VARS,
    DEBUG_FLAGVAR_MENU_ITEM_DEXFLAGS_ALL,
    DEBUG_FLAGVAR_MENU_ITEM_DEXFLAGS_RESET,
    DEBUG_FLAGVAR_MENU_ITEM_TOGGLE_POKEDEX,
    DEBUG_FLAGVAR_MENU_ITEM_TOGGLE_NATDEX,
    DEBUG_FLAGVAR_MENU_ITEM_TOGGLE_POKENAV,
    DEBUG_FLAGVAR_MENU_ITEM_TOGGLE_MATCH_CALL,
    DEBUG_FLAGVAR_MENU_ITEM_TOGGLE_RUN_SHOES,
    DEBUG_FLAGVAR_MENU_ITEM_TOGGLE_LOCATIONS,
    DEBUG_FLAGVAR_MENU_ITEM_TOGGLE_BADGES_ALL,
    DEBUG_FLAGVAR_MENU_ITEM_TOGGLE_GAME_CLEAR,
    DEBUG_FLAGVAR_MENU_ITEM_TOGGLE_FRONTIER_PASS,
    DEBUG_FLAGVAR_MENU_ITEM_TOGGLE_COLLISION,
    DEBUG_FLAGVAR_MENU_ITEM_TOGGLE_ENCOUNTER,
    DEBUG_FLAGVAR_MENU_ITEM_TOGGLE_TRAINER_SEE,
    DEBUG_FLAGVAR_MENU_ITEM_TOGGLE_BAG_USE,
    DEBUG_FLAGVAR_MENU_ITEM_TOGGLE_CATCHING,
};

enum DebugBattleType
{
    DEBUG_BATTLE_0_MENU_ITEM_WILD,
    DEBUG_BATTLE_0_MENU_ITEM_WILD_DOUBLE,
    DEBUG_BATTLE_0_MENU_ITEM_SINGLE,
    DEBUG_BATTLE_0_MENU_ITEM_DOUBLE,
    DEBUG_BATTLE_0_MENU_ITEM_MULTI,
};

enum DebugBattleAIFlags
{
    DEBUG_BATTLE_1_MENU_ITEM_AI_FLAG_00,
    DEBUG_BATTLE_1_MENU_ITEM_AI_FLAG_01,
    DEBUG_BATTLE_1_MENU_ITEM_AI_FLAG_02,
    DEBUG_BATTLE_1_MENU_ITEM_AI_FLAG_03,
    DEBUG_BATTLE_1_MENU_ITEM_AI_FLAG_04,
    DEBUG_BATTLE_1_MENU_ITEM_AI_FLAG_05,
    DEBUG_BATTLE_1_MENU_ITEM_AI_FLAG_06,
    DEBUG_BATTLE_1_MENU_ITEM_AI_FLAG_07,
    DEBUG_BATTLE_1_MENU_ITEM_AI_FLAG_08,
    DEBUG_BATTLE_1_MENU_ITEM_AI_FLAG_09,
    DEBUG_BATTLE_1_MENU_ITEM_AI_FLAG_10,
    DEBUG_BATTLE_1_MENU_ITEM_AI_FLAG_11,
    DEBUG_BATTLE_1_MENU_ITEM_AI_FLAG_12,
    DEBUG_BATTLE_1_MENU_ITEM_AI_FLAG_13,
    DEBUG_BATTLE_1_MENU_ITEM_AI_FLAG_14,
    DEBUG_BATTLE_1_MENU_ITEM_AI_FLAG_15,
    DEBUG_BATTLE_1_MENU_ITEM_AI_FLAG_16,
    DEBUG_BATTLE_1_MENU_ITEM_AI_FLAG_17,
    DEBUG_BATTLE_1_MENU_ITEM_CONTINUE,
};

enum DebugBattleEnvironment
{
    DEBUG_BATTLE_2_MENU_ITEM_ENVIRONMENT_0,
    DEBUG_BATTLE_2_MENU_ITEM_ENVIRONMENT_1,
    DEBUG_BATTLE_2_MENU_ITEM_ENVIRONMENT_2,
    DEBUG_BATTLE_2_MENU_ITEM_ENVIRONMENT_3,
    DEBUG_BATTLE_2_MENU_ITEM_ENVIRONMENT_4,
    DEBUG_BATTLE_2_MENU_ITEM_ENVIRONMENT_5,
    DEBUG_BATTLE_2_MENU_ITEM_ENVIRONMENT_6,
    DEBUG_BATTLE_2_MENU_ITEM_ENVIRONMENT_7,
    DEBUG_BATTLE_2_MENU_ITEM_ENVIRONMENT_8,
    DEBUG_BATTLE_2_MENU_ITEM_ENVIRONMENT_9,
};

// *******************************
// Constants
#define DEBUG_MENU_FONT FONT_NORMAL

#define DEBUG_MENU_WIDTH_MAIN 17
#define DEBUG_MENU_HEIGHT_MAIN 9

#define DEBUG_MENU_WIDTH_EXTRA 10
#define DEBUG_MENU_HEIGHT_EXTRA 4

#define DEBUG_MENU_WIDTH_WEATHER 15
#define DEBUG_MENU_HEIGHT_WEATHER 3

#define DEBUG_MENU_WIDTH_SOUND 20
#define DEBUG_MENU_HEIGHT_SOUND 6

#define DEBUG_MENU_WIDTH_FLAGVAR 4
#define DEBUG_MENU_HEIGHT_FLAGVAR 2

#define DEBUG_NUMBER_DIGITS_FLAGS 4
#define DEBUG_NUMBER_DIGITS_VARIABLES 5
#define DEBUG_NUMBER_DIGITS_VARIABLE_VALUE 5
#define DEBUG_NUMBER_DIGITS_ITEMS 4
#define DEBUG_NUMBER_DIGITS_ITEM_QUANTITY 3

#define DEBUG_NUMBER_ICON_X 210
#define DEBUG_NUMBER_ICON_Y 50

#define DEBUG_MAX_MENU_ITEMS 20
#define DEBUG_MAX_SUB_MENU_LEVELS 4

// *******************************
struct DebugMenuOption;

typedef void (*DebugFunc)(u8 taskId);
typedef void (*DebugSubmenuFunc)(u8 taskId, const struct DebugMenuOption *items);

struct DebugMenuOption
{
    const u8 *text;
    const void *action;
    const void *actionParams;
};

struct DebugMonData
{
    u16 species;
    u8 level;
    bool8 isShiny:1;
    u8 nature:5;
    u8 abilityNum:2;
    u8 monIVs[NUM_STATS];
    u16 monMoves[MAX_MON_MOVES];
    u8 monEVs[NUM_STATS];
    u8 teraType;
    u8 dynamaxLevel:7;
    u8 gmaxFactor:1;
};

struct DebugMenuListData
{
    const struct DebugMenuOption *subMenuItems[DEBUG_MAX_SUB_MENU_LEVELS];
    struct ListMenuItem listItems[DEBUG_MAX_MENU_ITEMS + 1];
    u8 itemNames[DEBUG_MAX_MENU_ITEMS + 1][26];
    u8 listId;
};

// EWRAM
static EWRAM_DATA struct DebugMonData *sDebugMonData = NULL;
static EWRAM_DATA struct DebugMenuListData *sDebugMenuListData = NULL;
EWRAM_DATA bool8 gIsDebugBattle = FALSE;
EWRAM_DATA u64 gDebugAIFlags = 0;

// *******************************
// Define functions
static void Debug_ShowMenu(DebugFunc HandleInput, const struct DebugMenuOption *items);
static u8 Debug_GenerateListMenuNames(void);
static void Debug_DestroyMenu(u8 taskId);
static void DebugAction_Cancel(u8 taskId);
static void DebugAction_DestroyExtraWindow(u8 taskId);
static void Debug_RefreshListMenu(u8 taskId);

static void DebugAction_OpenSubMenu(u8 taskId, const struct DebugMenuOption *items);
static void DebugAction_OpenSubMenuFlagsVars(u8 taskId, const struct DebugMenuOption *items);
static void DebugAction_OpenSubMenuFakeRTC(u8 taskId, const struct DebugMenuOption *items);
static void DebugAction_OpenSubMenuCreateFollowerNPC(u8 taskId, const struct DebugMenuOption *items);
static void DebugAction_ExecuteScript(u8 taskId, const u8 *script);
static void DebugAction_ToggleFlag(u8 taskId);

static void DebugTask_HandleMenuInput_General(u8 taskId);

static void DebugAction_Util_Fly(u8 taskId);
static void DebugAction_Util_Warp_Warp(u8 taskId);
static void DebugAction_Util_Warp_SelectMapGroup(u8 taskId);
static void DebugAction_Util_Warp_SelectMap(u8 taskId);
static void DebugAction_Util_Warp_SelectWarp(u8 taskId);
static void DebugAction_Util_Weather(u8 taskId);
static void DebugAction_Util_Weather_SelectId(u8 taskId);
static void DebugAction_Util_WatchCredits(u8 taskId);
static void DebugAction_Util_CheatStart(u8 taskId);

static void DebugAction_TimeMenu_ChangeTimeOfDay(u8 taskId);
static void DebugAction_TimeMenu_ChangeWeekdays(u8 taskId);

static void DebugAction_CreateFollowerNPC(u8 taskId);
static void DebugAction_DestroyFollowerNPC(u8 taskId);

static void DebugAction_PCBag_Fill_PCBoxes_Fast(u8 taskId);
static void DebugAction_PCBag_Fill_PCBoxes_Slow(u8 taskId);
static void DebugAction_PCBag_Fill_PCItemStorage(u8 taskId);
static void DebugAction_PCBag_Fill_PocketItems(u8 taskId);
static void DebugAction_PCBag_Fill_PocketPokeBalls(u8 taskId);
static void DebugAction_PCBag_Fill_PocketTMHM(u8 taskId);
static void DebugAction_PCBag_Fill_PocketBerries(u8 taskId);
static void DebugAction_PCBag_Fill_PocketKeyItems(u8 taskId);
static void DebugAction_PCBag_ClearBag(u8 taskId);
static void DebugAction_PCBag_ClearBoxes(u8 taskId);

static void DebugAction_Party_HealParty(u8 taskId);
static void DebugAction_Party_ClearParty(u8 taskId);
static void DebugAction_Party_SetParty(u8 taskId);
static void DebugAction_Party_BattleSingle(u8 taskId);

static void DebugAction_FlagsVars_Flags(u8 taskId);
static void DebugAction_FlagsVars_FlagsSelect(u8 taskId);
static void DebugAction_FlagsVars_Vars(u8 taskId);
static void DebugAction_FlagsVars_Select(u8 taskId);
static void DebugAction_FlagsVars_SetValue(u8 taskId);
static void DebugAction_FlagsVars_PokedexFlags_All(u8 taskId);
static void DebugAction_FlagsVars_PokedexFlags_Reset(u8 taskId);
static void DebugAction_FlagsVars_SwitchDex(u8 taskId);
static void DebugAction_FlagsVars_SwitchNatDex(u8 taskId);
static void DebugAction_FlagsVars_SwitchPokeNav(u8 taskId);
static void DebugAction_FlagsVars_SwitchMatchCall(u8 taskId);
static void DebugAction_FlagsVars_ToggleFlyFlags(u8 taskId);
static void DebugAction_FlagsVars_ToggleBadgeFlags(u8 taskId);
static void DebugAction_FlagsVars_ToggleGameClear(u8 taskId);
static void DebugAction_FlagsVars_ToggleFrontierPass(u8 taskId);
static void DebugAction_FlagsVars_CollisionOnOff(u8 taskId);
static void DebugAction_FlagsVars_EncounterOnOff(u8 taskId);
static void DebugAction_FlagsVars_TrainerSeeOnOff(u8 taskId);
static void DebugAction_FlagsVars_BagUseOnOff(u8 taskId);
static void DebugAction_FlagsVars_CatchingOnOff(u8 taskId);
static void DebugAction_FlagsVars_RunningShoes(u8 taskId);

static void DebugAction_Give_Item(u8 taskId);
static void DebugAction_Give_Item_SelectId(u8 taskId);
static void DebugAction_Give_Item_SelectQuantity(u8 taskId);
static void DebugAction_Give_PokemonSimple(u8 taskId);
static void DebugAction_Give_PokemonComplex(u8 taskId);
static void DebugAction_Give_Pokemon_SelectId(u8 taskId);
static void DebugAction_Give_Pokemon_SelectLevel(u8 taskId);
static void DebugAction_Give_Pokemon_SelectShiny(u8 taskId);
static void DebugAction_Give_Pokemon_SelectNature(u8 taskId);
static void DebugAction_Give_Pokemon_SelectAbility(u8 taskId);
static void DebugAction_Give_Pokemon_SelectTeraType(u8 taskId);
static void DebugAction_Give_Pokemon_SelectDynamaxLevel(u8 taskId);
static void DebugAction_Give_Pokemon_SelectGigantamaxFactor(u8 taskId);
static void DebugAction_Give_Pokemon_SelectIVs(u8 taskId);
static void DebugAction_Give_Pokemon_SelectEVs(u8 taskId);
static void DebugAction_Give_Pokemon_ComplexCreateMon(u8 taskId);
static void DebugAction_Give_Pokemon_Move(u8 taskId);
static void DebugAction_Give_Decoration(u8 taskId);
static void DebugAction_Give_Decoration_SelectId(u8 taskId);
static void DebugAction_Give_MaxMoney(u8 taskId);
static void DebugAction_Give_MaxCoins(u8 taskId);
static void DebugAction_Give_MaxBattlePoints(u8 taskId);
static void DebugAction_Give_DayCareEgg(u8 taskId);

static void DebugAction_Sound_SE(u8 taskId);
static void DebugAction_Sound_SE_SelectId(u8 taskId);
static void DebugAction_Sound_MUS(u8 taskId);
static void DebugAction_Sound_MUS_SelectId(u8 taskId);

static void DebugAction_BerryFunctions_ClearAll(u8 taskId);
static void DebugAction_BerryFunctions_Ready(u8 taskId);
static void DebugAction_BerryFunctions_NextStage(u8 taskId);
static void DebugAction_BerryFunctions_Pests(u8 taskId);
static void DebugAction_BerryFunctions_Weeds(u8 taskId);

static void DebugAction_Player_Name(u8 taskId);
static void DebugAction_Player_Gender(u8 taskId);
static void DebugAction_Player_Id(u8 taskId);

extern const u8 Debug_FlagsNotSetOverworldConfigMessage[];
extern const u8 Debug_FlagsNotSetBattleConfigMessage[];
extern const u8 Debug_FlagsAndVarNotSetBattleConfigMessage[];
extern const u8 Debug_EventScript_FontTest[];
extern const u8 Debug_EventScript_CheckEVs[];
extern const u8 Debug_EventScript_CheckIVs[];
extern const u8 Debug_EventScript_InflictStatus1[];
extern const u8 Debug_EventScript_SetHiddenNature[];
extern const u8 Debug_EventScript_Script_1[];
extern const u8 Debug_EventScript_Script_2[];
extern const u8 Debug_EventScript_Script_3[];
extern const u8 Debug_EventScript_Script_4[];
extern const u8 Debug_EventScript_Script_5[];
extern const u8 Debug_EventScript_Script_6[];
extern const u8 Debug_EventScript_Script_7[];
extern const u8 Debug_EventScript_Script_8[];
extern const u8 DebugScript_DaycareMonsNotCompatible[];
extern const u8 DebugScript_OneDaycareMons[];
extern const u8 DebugScript_ZeroDaycareMons[];

extern const u8 Debug_ShowFieldMessageStringVar4[];
extern const u8 Debug_CheatStart[];
extern const u8 Debug_HatchAnEgg[];
extern const u8 PlayersHouse_2F_EventScript_SetWallClock[];
extern const u8 PlayersHouse_2F_EventScript_CheckWallClock[];
extern const u8 Debug_CheckSaveBlock[];
extern const u8 Debug_CheckROMSpace[];
extern const u8 Debug_BoxFilledMessage[];
extern const u8 Debug_ShowExpansionVersion[];
extern const u8 Debug_EventScript_EWRAMCounters[];
extern const u8 Debug_Follower_NPC_Event_Script[];
extern const u8 Debug_Follower_NPC_Not_Enabled[];
extern const u8 Debug_EventScript_Steven_Multi[];
extern const u8 Debug_EventScript_PrintTimeOfDay[];
extern const u8 Debug_EventScript_TellTheTime[];
extern const u8 Debug_EventScript_FakeRTCNotEnabled[];

extern const u8 Debug_BerryPestsDisabled[];
extern const u8 Debug_BerryWeedsDisabled[];

extern const u8 FallarborTown_MoveRelearnersHouse_EventScript_ChooseMon[];

#include "data/map_group_count.h"

// Text
// General
static const u8 sDebugText_Arrow[] =          _("{CLEAR_TO 110}{RIGHT_ARROW}");
static const u8 sDebugText_True[] =          _("TRUE");
static const u8 sDebugText_False[] =         _("FALSE");
static const u8 sDebugText_Colored_True[] =  _("{COLOR GREEN}TRUE");
static const u8 sDebugText_Colored_False[] = _("{COLOR RED}FALSE");
static const u8 sDebugText_Dashes[] =        _("---");
static const u8 sDebugText_Empty[] =         _("");
static const u8 sDebugText_Continue[] =      _("Continue…");
// Util Menu
static const u8 sDebugText_Util_WarpToMap_SelectMapGroup[] = _("Group: {STR_VAR_1}{CLEAR_TO 90}\n{CLEAR_TO 90}\n\n{STR_VAR_3}{CLEAR_TO 90}");
static const u8 sDebugText_Util_WarpToMap_SelectMap[] =      _("Map: {STR_VAR_1}{CLEAR_TO 90}\nMapSec:{CLEAR_TO 90}\n{STR_VAR_2}{CLEAR_TO 90}\n{STR_VAR_3}{CLEAR_TO 90}");
static const u8 sDebugText_Util_WarpToMap_SelectWarp[] =     _("Warp:{CLEAR_TO 90}\n{STR_VAR_1}{CLEAR_TO 90}\n{CLEAR_TO 90}\n{STR_VAR_3}{CLEAR_TO 90}");
static const u8 sDebugText_Util_WarpToMap_SelMax[] =         _("{STR_VAR_1} / {STR_VAR_2}");
static const u8 sDebugText_Util_Weather_ID[] =               _("Weather ID: {STR_VAR_3}\n{STR_VAR_1}\n{STR_VAR_2}");

//Time Menu

static const u8 *const gDayNameStringsTable[WEEKDAY_COUNT] = {
    COMPOUND_STRING("Sunday"),
    COMPOUND_STRING("Monday"),
    COMPOUND_STRING("Tuesday"),
    COMPOUND_STRING("Wednesday"),
    COMPOUND_STRING("Thursday"),
    COMPOUND_STRING("Friday"),
    COMPOUND_STRING("Saturday"),
};

static const u8 *const gTimeOfDayStringsTable[TIMES_OF_DAY_COUNT] = {
    COMPOUND_STRING("Morning"),
    COMPOUND_STRING("Day"),
    COMPOUND_STRING("Evening"),
    COMPOUND_STRING("Night"),
};

// Follower NPC

static const u8 *const gFollowerNPCStringsTable[DEBUG_FNPC_COUNT] = {
    COMPOUND_STRING("Brendan"),
    COMPOUND_STRING("May"),
    COMPOUND_STRING("Steven"),
    COMPOUND_STRING("Wally"),
    COMPOUND_STRING("Red"),
    COMPOUND_STRING("Leaf"),
};

// Flags/Vars Menu
static const u8 sDebugText_FlagsVars_VariableHex[] =         _("{STR_VAR_1}{CLEAR_TO 90}\n0x{STR_VAR_2}{CLEAR_TO 90}");
static const u8 sDebugText_FlagsVars_Variable[] =            _("Var: {STR_VAR_1}{CLEAR_TO 90}\nVal: {STR_VAR_3}{CLEAR_TO 90}\n{STR_VAR_2}");
static const u8 sDebugText_FlagsVars_VariableValueSet[] =    _("Var: {STR_VAR_1}{CLEAR_TO 90}\nVal: {STR_VAR_3}{CLEAR_TO 90}\n{STR_VAR_2}");
// Give Menu
static const u8 sDebugText_PokemonShiny[] =             _("Shiny:{CLEAR_TO 90}\n   {STR_VAR_2}{CLEAR_TO 90}\n{CLEAR_TO 90}\n{CLEAR_TO 90}");
static const u8 sDebugText_IVs[] =                      _("IV {STR_VAR_1}:{CLEAR_TO 90}\n    {STR_VAR_3}{CLEAR_TO 90}\n{CLEAR_TO 90}\n{STR_VAR_2}{CLEAR_TO 90}");
static const u8 sDebugText_EVs[] =                      _("EV {STR_VAR_1}:{CLEAR_TO 90}\n    {STR_VAR_3}{CLEAR_TO 90}\n{CLEAR_TO 90}\n{STR_VAR_2}{CLEAR_TO 90}");
// Sound Menu
static const u8 sDebugText_Sound_SFX_ID[] =             _("SFX ID: {STR_VAR_3}   {START_BUTTON} Stop\n{STR_VAR_1}    \n{STR_VAR_2}");
static const u8 sDebugText_Sound_Music_ID[] =           _("Music ID: {STR_VAR_3}   {START_BUTTON} Stop\n{STR_VAR_1}    \n{STR_VAR_2}");

const u8 *const gText_DigitIndicator[] =
{
    COMPOUND_STRING("{LEFT_ARROW}+1{RIGHT_ARROW}        "),
    COMPOUND_STRING("{LEFT_ARROW}+10{RIGHT_ARROW}       "),
    COMPOUND_STRING("{LEFT_ARROW}+100{RIGHT_ARROW}      "),
    COMPOUND_STRING("{LEFT_ARROW}+1000{RIGHT_ARROW}     "),
    COMPOUND_STRING("{LEFT_ARROW}+10000{RIGHT_ARROW}    "),
    COMPOUND_STRING("{LEFT_ARROW}+100000{RIGHT_ARROW}   "),
    COMPOUND_STRING("{LEFT_ARROW}+1000000{RIGHT_ARROW}  "),
    COMPOUND_STRING("{LEFT_ARROW}+10000000{RIGHT_ARROW} "),
};

static const s32 sPowersOfTen[] =
{
             1,
            10,
           100,
          1000,
         10000,
        100000,
       1000000,
      10000000,
     100000000,
    1000000000,
};

// *******************************
// Menu Actions. Make sure that submenus are defined before the menus that call them.
static const struct DebugMenuOption sDebugMenu_Actions_TimeMenu_TimesOfDay[] =
{
    [TIME_MORNING] = { gTimeOfDayStringsTable[TIME_MORNING], DebugAction_TimeMenu_ChangeTimeOfDay },
    [TIME_DAY]     = { gTimeOfDayStringsTable[TIME_DAY],     DebugAction_TimeMenu_ChangeTimeOfDay },
    [TIME_EVENING] = { gTimeOfDayStringsTable[TIME_EVENING], DebugAction_TimeMenu_ChangeTimeOfDay },
    [TIME_NIGHT]   = { gTimeOfDayStringsTable[TIME_NIGHT],   DebugAction_TimeMenu_ChangeTimeOfDay },
    { NULL }
};

static const struct DebugMenuOption sDebugMenu_Actions_TimeMenu_Weekdays[] =
{
    [WEEKDAY_SUN] = { gDayNameStringsTable[WEEKDAY_SUN], DebugAction_TimeMenu_ChangeWeekdays },
    [WEEKDAY_MON] = { gDayNameStringsTable[WEEKDAY_MON], DebugAction_TimeMenu_ChangeWeekdays },
    [WEEKDAY_TUE] = { gDayNameStringsTable[WEEKDAY_TUE], DebugAction_TimeMenu_ChangeWeekdays },
    [WEEKDAY_WED] = { gDayNameStringsTable[WEEKDAY_WED], DebugAction_TimeMenu_ChangeWeekdays },
    [WEEKDAY_THU] = { gDayNameStringsTable[WEEKDAY_THU], DebugAction_TimeMenu_ChangeWeekdays },
    [WEEKDAY_FRI] = { gDayNameStringsTable[WEEKDAY_FRI], DebugAction_TimeMenu_ChangeWeekdays },
    [WEEKDAY_SAT] = { gDayNameStringsTable[WEEKDAY_SAT], DebugAction_TimeMenu_ChangeWeekdays },
    { NULL }
};

static const struct DebugMenuOption sDebugMenu_Actions_FollowerNPCMenu_Create[] =
{
    [DEBUG_FNPC_BRENDAN] = { gFollowerNPCStringsTable[DEBUG_FNPC_BRENDAN], DebugAction_CreateFollowerNPC },
    [DEBUG_FNPC_MAY] =     { gFollowerNPCStringsTable[DEBUG_FNPC_MAY],     DebugAction_CreateFollowerNPC },
    [DEBUG_FNPC_STEVEN] =  { gFollowerNPCStringsTable[DEBUG_FNPC_STEVEN],  DebugAction_CreateFollowerNPC },
    [DEBUG_FNPC_WALLY] =   { gFollowerNPCStringsTable[DEBUG_FNPC_WALLY],   DebugAction_CreateFollowerNPC },
    [DEBUG_FNPC_RED] =     { gFollowerNPCStringsTable[DEBUG_FNPC_RED],     DebugAction_CreateFollowerNPC },
    [DEBUG_FNPC_LEAF] =    { gFollowerNPCStringsTable[DEBUG_FNPC_LEAF],    DebugAction_CreateFollowerNPC },
    { NULL }
};

static const struct DebugMenuOption sDebugMenu_Actions_TimeMenu[] =
{
    { COMPOUND_STRING("Get time…"),         DebugAction_ExecuteScript, Debug_EventScript_TellTheTime },
    { COMPOUND_STRING("Get time of day…"),  DebugAction_ExecuteScript, Debug_EventScript_PrintTimeOfDay },
    { COMPOUND_STRING("Set time of day…"),  DebugAction_OpenSubMenuFakeRTC, sDebugMenu_Actions_TimeMenu_TimesOfDay },
    { COMPOUND_STRING("Set weekday…"),      DebugAction_OpenSubMenuFakeRTC, sDebugMenu_Actions_TimeMenu_Weekdays },
    { COMPOUND_STRING("Check wall clock…"), DebugAction_ExecuteScript, PlayersHouse_2F_EventScript_CheckWallClock },
    { COMPOUND_STRING("Set wall clock…"),   DebugAction_ExecuteScript, PlayersHouse_2F_EventScript_SetWallClock },
    { NULL }
};

static const struct DebugMenuOption sDebugMenu_Actions_BerryFunctions[] =
{
    { COMPOUND_STRING("Clear map trees"),      DebugAction_BerryFunctions_ClearAll },
    { COMPOUND_STRING("Ready map trees"),      DebugAction_BerryFunctions_Ready },
    { COMPOUND_STRING("Grow map trees"),       DebugAction_BerryFunctions_NextStage },
    { COMPOUND_STRING("Give map trees pests"), DebugAction_BerryFunctions_Pests },
    { COMPOUND_STRING("Give map trees weeds"), DebugAction_BerryFunctions_Weeds },
    { NULL }
};

static const struct DebugMenuOption sDebugMenu_Actions_FollowerNPCMenu[] =
{
    { COMPOUND_STRING("Create Follower"),  DebugAction_OpenSubMenuCreateFollowerNPC, sDebugMenu_Actions_FollowerNPCMenu_Create },
    { COMPOUND_STRING("Destroy Follower"), DebugAction_DestroyFollowerNPC },
    { NULL }
};

static const struct DebugMenuOption sDebugMenu_Actions_Utilities[] =
{
    { COMPOUND_STRING("Fly to map…"),       DebugAction_Util_Fly },
    { COMPOUND_STRING("Warp to map warp…"), DebugAction_Util_Warp_Warp },
    { COMPOUND_STRING("Set weather…"),      DebugAction_Util_Weather },
    { COMPOUND_STRING("Font Test…"),        DebugAction_ExecuteScript, Debug_EventScript_FontTest },
    { COMPOUND_STRING("Time Functions…"),   DebugAction_OpenSubMenu, sDebugMenu_Actions_TimeMenu, },
    { COMPOUND_STRING("Watch credits…"),    DebugAction_Util_WatchCredits },
    { COMPOUND_STRING("Cheat start"),       DebugAction_Util_CheatStart },
    { COMPOUND_STRING("Berry Functions…"),  DebugAction_OpenSubMenu, sDebugMenu_Actions_BerryFunctions },
    { COMPOUND_STRING("EWRAM Counters…"),   DebugAction_ExecuteScript, Debug_EventScript_EWRAMCounters },
    { COMPOUND_STRING("Follower NPC…"),     DebugAction_OpenSubMenu, sDebugMenu_Actions_FollowerNPCMenu },
    { COMPOUND_STRING("Steven Multi"),      DebugAction_ExecuteScript, Debug_EventScript_Steven_Multi },
    { NULL }
};

static const struct DebugMenuOption sDebugMenu_Actions_PCBag_Fill[] =
{
    { COMPOUND_STRING("Fill PC Boxes Fast"),        DebugAction_PCBag_Fill_PCBoxes_Fast },
    { COMPOUND_STRING("Fill PC Boxes Slow (LAG!)"), DebugAction_PCBag_Fill_PCBoxes_Slow },
    { COMPOUND_STRING("Fill PC Items") ,            DebugAction_PCBag_Fill_PCItemStorage },
    { COMPOUND_STRING("Fill Pocket Items"),         DebugAction_PCBag_Fill_PocketItems },
    { COMPOUND_STRING("Fill Pocket Poké Balls"),    DebugAction_PCBag_Fill_PocketPokeBalls },
    { COMPOUND_STRING("Fill Pocket TMHM"),          DebugAction_PCBag_Fill_PocketTMHM },
    { COMPOUND_STRING("Fill Pocket Berries"),       DebugAction_PCBag_Fill_PocketBerries },
    { COMPOUND_STRING("Fill Pocket Key Items"),     DebugAction_PCBag_Fill_PocketKeyItems },
    { NULL }
};

static const struct DebugMenuOption sDebugMenu_Actions_PCBag[] =
{
    { COMPOUND_STRING("Access PC"),           DebugAction_ExecuteScript, EventScript_PC },
    { COMPOUND_STRING("Fill…"),               DebugAction_OpenSubMenu, sDebugMenu_Actions_PCBag_Fill },
    { COMPOUND_STRING("Clear Bag"),           DebugAction_PCBag_ClearBag },
    { COMPOUND_STRING("Clear Storage Boxes"), DebugAction_PCBag_ClearBoxes },
    { NULL }
};

static const struct DebugMenuOption sDebugMenu_Actions_Party[] =
{
    { COMPOUND_STRING("Move Reminder"),      DebugAction_ExecuteScript, FallarborTown_MoveRelearnersHouse_EventScript_ChooseMon },
    { COMPOUND_STRING("Hatch an Egg"),       DebugAction_ExecuteScript, Debug_HatchAnEgg },
    { COMPOUND_STRING("Heal party"),         DebugAction_Party_HealParty },
    { COMPOUND_STRING("Inflict Status1"),    DebugAction_ExecuteScript, Debug_EventScript_InflictStatus1 },
    { COMPOUND_STRING("Set Hidden Nature"),  DebugAction_ExecuteScript, Debug_EventScript_SetHiddenNature },
    { COMPOUND_STRING("Check EVs"),          DebugAction_ExecuteScript, Debug_EventScript_CheckEVs },
    { COMPOUND_STRING("Check IVs"),          DebugAction_ExecuteScript, Debug_EventScript_CheckIVs },
    { COMPOUND_STRING("Clear Party"),        DebugAction_Party_ClearParty },
    { COMPOUND_STRING("Set Party"),          DebugAction_Party_SetParty },
    { COMPOUND_STRING("Start Debug Battle"), DebugAction_Party_BattleSingle },
    { NULL }
};

static const struct DebugMenuOption sDebugMenu_Actions_Give[] =
{
    { COMPOUND_STRING("Give item XYZ…"),    DebugAction_Give_Item },
    { COMPOUND_STRING("Pokémon (Basic)"),   DebugAction_Give_PokemonSimple },
    { COMPOUND_STRING("Pokémon (Complex)"), DebugAction_Give_PokemonComplex },
    { COMPOUND_STRING("Give Decoration…"),  DebugAction_Give_Decoration },
    { COMPOUND_STRING("Max Money"),         DebugAction_Give_MaxMoney },
    { COMPOUND_STRING("Max Coins"),         DebugAction_Give_MaxCoins },
    { COMPOUND_STRING("Max Battle Points"), DebugAction_Give_MaxBattlePoints },
    { COMPOUND_STRING("Daycare Egg"),       DebugAction_Give_DayCareEgg },
    { NULL }
};

static const struct DebugMenuOption sDebugMenu_Actions_Player[] =
{
    { COMPOUND_STRING("Player name"),    DebugAction_Player_Name },
    { COMPOUND_STRING("Toggle gender"),  DebugAction_Player_Gender },
    { COMPOUND_STRING("New Trainer ID"), DebugAction_Player_Id },
    { NULL }
};

static const struct DebugMenuOption sDebugMenu_Actions_Scripts[] =
{
    { COMPOUND_STRING("Script 1"), DebugAction_ExecuteScript, Debug_EventScript_Script_1 },
    { COMPOUND_STRING("Script 2"), DebugAction_ExecuteScript, Debug_EventScript_Script_2 },
    { COMPOUND_STRING("Script 3"), DebugAction_ExecuteScript, Debug_EventScript_Script_3 },
    { COMPOUND_STRING("Script 4"), DebugAction_ExecuteScript, Debug_EventScript_Script_4 },
    { COMPOUND_STRING("Script 5"), DebugAction_ExecuteScript, Debug_EventScript_Script_5 },
    { COMPOUND_STRING("Script 6"), DebugAction_ExecuteScript, Debug_EventScript_Script_6 },
    { COMPOUND_STRING("Script 7"), DebugAction_ExecuteScript, Debug_EventScript_Script_7 },
    { COMPOUND_STRING("Script 8"), DebugAction_ExecuteScript, Debug_EventScript_Script_8 },
    { NULL }
};

static const struct DebugMenuOption sDebugMenu_Actions_Sound[] =
{
    { COMPOUND_STRING("SFX…"),   DebugAction_Sound_SE },
    { COMPOUND_STRING("Music…"), DebugAction_Sound_MUS },
    { NULL }
};

static const struct DebugMenuOption sDebugMenu_Actions_ROMInfo2[] =
{
    { COMPOUND_STRING("Save Block space"),  DebugAction_ExecuteScript, Debug_CheckSaveBlock },
    { COMPOUND_STRING("ROM space"),         DebugAction_ExecuteScript, Debug_CheckROMSpace },
    { COMPOUND_STRING("Expansion Version"), DebugAction_ExecuteScript, Debug_ShowExpansionVersion },
    { NULL }
};

static const struct DebugMenuOption sDebugMenu_Actions_Flags[] =
{
    [DEBUG_FLAGVAR_MENU_ITEM_FLAGS]                = { COMPOUND_STRING("Set Flag XYZ…"),                     DebugAction_FlagsVars_Flags },
    [DEBUG_FLAGVAR_MENU_ITEM_VARS]                 = { COMPOUND_STRING("Set Var XYZ…"),                      DebugAction_FlagsVars_Vars },
    [DEBUG_FLAGVAR_MENU_ITEM_DEXFLAGS_ALL]         = { COMPOUND_STRING("Pokédex Flags All"),                 DebugAction_FlagsVars_PokedexFlags_All },
    [DEBUG_FLAGVAR_MENU_ITEM_DEXFLAGS_RESET]       = { COMPOUND_STRING("Pokédex Flags Reset"),               DebugAction_FlagsVars_PokedexFlags_Reset },
    [DEBUG_FLAGVAR_MENU_ITEM_TOGGLE_POKEDEX]       = { COMPOUND_STRING("Toggle {STR_VAR_1}Pokédex"),         DebugAction_ToggleFlag, DebugAction_FlagsVars_SwitchDex },
    [DEBUG_FLAGVAR_MENU_ITEM_TOGGLE_NATDEX]        = { COMPOUND_STRING("Toggle {STR_VAR_1}National Dex"),    DebugAction_ToggleFlag, DebugAction_FlagsVars_SwitchNatDex },
    [DEBUG_FLAGVAR_MENU_ITEM_TOGGLE_POKENAV]       = { COMPOUND_STRING("Toggle {STR_VAR_1}PokéNav"),         DebugAction_ToggleFlag, DebugAction_FlagsVars_SwitchPokeNav },
    [DEBUG_FLAGVAR_MENU_ITEM_TOGGLE_MATCH_CALL]    = { COMPOUND_STRING("Toggle {STR_VAR_1}Match Call"),      DebugAction_ToggleFlag, DebugAction_FlagsVars_SwitchMatchCall },
    [DEBUG_FLAGVAR_MENU_ITEM_TOGGLE_RUN_SHOES]     = { COMPOUND_STRING("Toggle {STR_VAR_1}Running Shoes"),   DebugAction_ToggleFlag, DebugAction_FlagsVars_RunningShoes },
    [DEBUG_FLAGVAR_MENU_ITEM_TOGGLE_LOCATIONS]     = { COMPOUND_STRING("Toggle {STR_VAR_1}Fly Flags"),       DebugAction_ToggleFlag, DebugAction_FlagsVars_ToggleFlyFlags },
    [DEBUG_FLAGVAR_MENU_ITEM_TOGGLE_BADGES_ALL]    = { COMPOUND_STRING("Toggle {STR_VAR_1}All badges"),      DebugAction_ToggleFlag, DebugAction_FlagsVars_ToggleBadgeFlags },
    [DEBUG_FLAGVAR_MENU_ITEM_TOGGLE_GAME_CLEAR]    = { COMPOUND_STRING("Toggle {STR_VAR_1}Game clear"),      DebugAction_ToggleFlag, DebugAction_FlagsVars_ToggleGameClear },
    [DEBUG_FLAGVAR_MENU_ITEM_TOGGLE_FRONTIER_PASS] = { COMPOUND_STRING("Toggle {STR_VAR_1}Frontier Pass"),   DebugAction_ToggleFlag, DebugAction_FlagsVars_ToggleFrontierPass },
    [DEBUG_FLAGVAR_MENU_ITEM_TOGGLE_COLLISION]     = { COMPOUND_STRING("Toggle {STR_VAR_1}Collision OFF"),   DebugAction_ToggleFlag, DebugAction_FlagsVars_CollisionOnOff },
    [DEBUG_FLAGVAR_MENU_ITEM_TOGGLE_ENCOUNTER]     = { COMPOUND_STRING("Toggle {STR_VAR_1}Encounter OFF"),   DebugAction_ToggleFlag, DebugAction_FlagsVars_EncounterOnOff },
    [DEBUG_FLAGVAR_MENU_ITEM_TOGGLE_TRAINER_SEE]   = { COMPOUND_STRING("Toggle {STR_VAR_1}Trainer See OFF"), DebugAction_ToggleFlag, DebugAction_FlagsVars_TrainerSeeOnOff },
    [DEBUG_FLAGVAR_MENU_ITEM_TOGGLE_BAG_USE]       = { COMPOUND_STRING("Toggle {STR_VAR_1}Bag Use OFF"),     DebugAction_ToggleFlag, DebugAction_FlagsVars_BagUseOnOff },
    [DEBUG_FLAGVAR_MENU_ITEM_TOGGLE_CATCHING]      = { COMPOUND_STRING("Toggle {STR_VAR_1}Catching OFF"),    DebugAction_ToggleFlag, DebugAction_FlagsVars_CatchingOnOff },
    { NULL }
};

static const struct DebugMenuOption sDebugMenu_Actions_Main[] =
{
    { COMPOUND_STRING("Utilities…"),    DebugAction_OpenSubMenu, sDebugMenu_Actions_Utilities, },
    { COMPOUND_STRING("PC/Bag…"),       DebugAction_OpenSubMenu, sDebugMenu_Actions_PCBag, },
    { COMPOUND_STRING("Party…"),        DebugAction_OpenSubMenu, sDebugMenu_Actions_Party, },
    { COMPOUND_STRING("Give X…"),       DebugAction_OpenSubMenu, sDebugMenu_Actions_Give, },
    { COMPOUND_STRING("Player…"),       DebugAction_OpenSubMenu, sDebugMenu_Actions_Player, },
    { COMPOUND_STRING("Scripts…"),      DebugAction_OpenSubMenu, sDebugMenu_Actions_Scripts, },
    { COMPOUND_STRING("Flags & Vars…"), DebugAction_OpenSubMenuFlagsVars, sDebugMenu_Actions_Flags, },
    { COMPOUND_STRING("Sound…"),        DebugAction_OpenSubMenu, sDebugMenu_Actions_Sound, },
    { COMPOUND_STRING("ROM Info…"),     DebugAction_OpenSubMenu, sDebugMenu_Actions_ROMInfo2, },
    { COMPOUND_STRING("Cancel"),        DebugAction_Cancel, },
    { NULL }
};

// *******************************
// Windows
static const struct WindowTemplate sDebugMenuWindowTemplateMain =
{
    .bg = 0,
    .tilemapLeft = 1,
    .tilemapTop = 1,
    .width = DEBUG_MENU_WIDTH_MAIN,
    .height = 2 * DEBUG_MENU_HEIGHT_MAIN,
    .paletteNum = 15,
    .baseBlock = 1,
};

static const struct WindowTemplate sDebugMenuWindowTemplateExtra =
{
    .bg = 0,
    .tilemapLeft = 30 - DEBUG_MENU_WIDTH_EXTRA - 1,
    .tilemapTop = 1,
    .width = DEBUG_MENU_WIDTH_EXTRA,
    .height = 2 * DEBUG_MENU_HEIGHT_EXTRA,
    .paletteNum = 15,
    .baseBlock = 1,
};

static const struct WindowTemplate sDebugMenuWindowTemplateWeather =
{
    .bg = 0,
    .tilemapLeft = 30 - DEBUG_MENU_WIDTH_WEATHER - 1,
    .tilemapTop = 1,
    .width = DEBUG_MENU_WIDTH_WEATHER,
    .height = 2 * DEBUG_MENU_HEIGHT_WEATHER,
    .paletteNum = 15,
    .baseBlock = 1,
};

static const struct WindowTemplate sDebugMenuWindowTemplateSound =
{
    .bg = 0,
    .tilemapLeft = 30 - DEBUG_MENU_WIDTH_SOUND - 1,
    .tilemapTop = 1,
    .width = DEBUG_MENU_WIDTH_SOUND,
    .height = DEBUG_MENU_HEIGHT_SOUND,
    .paletteNum = 15,
    .baseBlock = 1,
};

static bool32 Debug_SaveCallbackMenu(struct DebugMenuOption *callbackItems);

// *******************************
// Functions universal
void Debug_ShowMainMenu(void)
{
    sDebugMenuListData = AllocZeroed(sizeof(*sDebugMenuListData));
    sDebugMenuListData->listId = 0;
    Debug_ShowMenu(DebugTask_HandleMenuInput_General, sDebugMenu_Actions_Main);
}

#define tMenuTaskId          data[0]
#define tWindowId            data[1]
#define tSubWindowId         data[2]
#define tInput               data[3]
#define tDigit               data[4]

static bool32 Debug_SaveCallbackMenu(struct DebugMenuOption *callbackItems)
{
    bool32 success = FALSE;
    for (u32 i = 0; i < DEBUG_MAX_SUB_MENU_LEVELS; i++)
    {
        if (sDebugMenuListData->subMenuItems[i] == NULL)
        {
            sDebugMenuListData->subMenuItems[i] = callbackItems;
            success = TRUE;
            break;
        }
    }
    return success;
}

static u32 Debug_RemoveCallbackMenu(void)
{
    u32 freeCallbackLevel = 0;
    for (u32 i = DEBUG_MAX_SUB_MENU_LEVELS; i > 0; i--)
    {
        if (sDebugMenuListData->subMenuItems[i - 1] != NULL)
        {
            sDebugMenuListData->subMenuItems[i - 1] = NULL;
            freeCallbackLevel = i - 1;
            break;
        }
    }
    return freeCallbackLevel;
}

static const struct DebugMenuOption *Debug_GetCurrentCallbackMenu(void)
{
    const struct DebugMenuOption *callbackItems = NULL;
    for (u32 i = DEBUG_MAX_SUB_MENU_LEVELS; i > 0; i--)
    {
        if (sDebugMenuListData->subMenuItems[i - 1] != NULL)
        {
            callbackItems = sDebugMenuListData->subMenuItems[i - 1];
            break;
        }
    }
    return callbackItems;
}

static bool32 IsSubMenuAction(const void *action)
{
    return action == DebugAction_OpenSubMenu
        || action == DebugAction_OpenSubMenuFlagsVars
        || action == DebugAction_OpenSubMenuFakeRTC
        || action == DebugAction_OpenSubMenuCreateFollowerNPC;
}

static void Debug_ShowMenu(DebugFunc HandleInput, const struct DebugMenuOption *items)
{
    struct ListMenuTemplate menuTemplate = {0};
    u8 windowId;
    u8 menuTaskId;
    u8 inputTaskId;

    if (items != NULL)
        Debug_SaveCallbackMenu((struct DebugMenuOption *)items);
    else
        items = Debug_GetCurrentCallbackMenu();

    // create window
    HideMapNamePopUpWindow();
    LoadMessageBoxAndBorderGfx();
    windowId = AddWindow(&sDebugMenuWindowTemplateMain);
    DrawStdWindowFrame(windowId, FALSE);

    u32 totalItems = 0;

    if (sDebugMenuListData->listId == 1)
    {
        totalItems = Debug_GenerateListMenuNames();
    }
    else
    {
        for (u32 i = 0; items[i].text != NULL; i++)
        {
            sDebugMenuListData->listItems[i].id = i;
            StringExpandPlaceholders(gStringVar4, items[i].text);
            if (IsSubMenuAction(items[i].action))
                StringAppend(gStringVar4, sDebugText_Arrow);
            StringCopy(&sDebugMenuListData->itemNames[i][0], gStringVar4);
            sDebugMenuListData->listItems[i].name = &sDebugMenuListData->itemNames[i][0];
            totalItems++;
        }
    }

    // create list menu
    menuTemplate.items = sDebugMenuListData->listItems;
    menuTemplate.moveCursorFunc = ListMenuDefaultCursorMoveFunc;
    menuTemplate.totalItems = totalItems;
    menuTemplate.maxShowed = DEBUG_MENU_HEIGHT_MAIN;
    menuTemplate.windowId = windowId;
    menuTemplate.header_X = 0;
    menuTemplate.item_X = 8;
    menuTemplate.cursor_X = 0;
    menuTemplate.upText_Y = 1;
    menuTemplate.cursorPal = 2;
    menuTemplate.fillValue = 1;
    menuTemplate.cursorShadowPal = 3;
    menuTemplate.lettersSpacing = 1;
    menuTemplate.itemVerticalPadding = 0;
    menuTemplate.scrollMultiple = LIST_NO_MULTIPLE_SCROLL;
    menuTemplate.fontId = DEBUG_MENU_FONT;
    menuTemplate.cursorKind = 0;
    menuTaskId = ListMenuInit(&menuTemplate, 0, 0);

    // create input handler task
    inputTaskId = CreateTask(HandleInput, 3);
    gTasks[inputTaskId].tMenuTaskId = menuTaskId;
    gTasks[inputTaskId].tWindowId = windowId;
    gTasks[inputTaskId].tSubWindowId = 0;

    Debug_RefreshListMenu(inputTaskId);

    // draw everything
    CopyWindowToVram(windowId, COPYWIN_FULL);
}

static void Debug_DestroyMenu(u8 taskId)
{
    DestroyListMenuTask(gTasks[taskId].tMenuTaskId, NULL, NULL);
    RemoveWindow(gTasks[taskId].tWindowId);
    DestroyTask(taskId);
}

static void Debug_DestroyMenu_Full(u8 taskId)
{
    if (gTasks[taskId].tSubWindowId != 0)
    {
        ClearStdWindowAndFrame(gTasks[taskId].tSubWindowId, FALSE);
        DebugAction_DestroyExtraWindow(taskId);
    }
    DestroyListMenuTask(gTasks[taskId].tMenuTaskId, NULL, NULL);
    ClearStdWindowAndFrame(gTasks[taskId].tWindowId, TRUE);
    RemoveWindow(gTasks[taskId].tWindowId);
    DestroyTask(taskId);
    UnfreezeObjectEvents();
    Free(sDebugMenuListData);
}

static void Debug_DestroyMenu_Full_Script(u8 taskId, const u8 *script)
{
    Debug_DestroyMenu_Full(taskId);
    LockPlayerFieldControls();
    FreezeObjectEvents();
    ScriptContext_SetupScript(script);
}

static void Debug_HandleInput_Numeric(u8 taskId, s32 min, s32 max, u32 digits)
{
    if (JOY_NEW(DPAD_UP))
    {
        gTasks[taskId].tInput += sPowersOfTen[gTasks[taskId].tDigit];
        if (gTasks[taskId].tInput > max)
            gTasks[taskId].tInput = max;
    }
    if (JOY_NEW(DPAD_DOWN))
    {
        gTasks[taskId].tInput -= sPowersOfTen[gTasks[taskId].tDigit];
        if (gTasks[taskId].tInput < min)
            gTasks[taskId].tInput = min;
    }
    if (JOY_NEW(DPAD_LEFT))
    {
        if (gTasks[taskId].tDigit > 0)
            gTasks[taskId].tDigit -= 1;
    }
    if (JOY_NEW(DPAD_RIGHT))
    {
        if (gTasks[taskId].tDigit < digits - 1)
            gTasks[taskId].tDigit += 1;
    }
}

static void DebugAction_Cancel(u8 taskId)
{
    Debug_DestroyMenu_Full(taskId);
    ScriptContext_Enable();
}

static void DebugAction_DestroyExtraWindow(u8 taskId)
{
    ClearStdWindowAndFrame(gTasks[taskId].tWindowId, TRUE);
    RemoveWindow(gTasks[taskId].tWindowId);

    ClearStdWindowAndFrame(gTasks[taskId].tSubWindowId, TRUE);
    RemoveWindow(gTasks[taskId].tSubWindowId);

    DestroyListMenuTask(gTasks[taskId].tMenuTaskId, NULL, NULL);
    DestroyTask(taskId);
    ScriptContext_Enable();
    UnfreezeObjectEvents();
}

static const u16 sLocationFlags[] =
{
    FLAG_VISITED_LITTLEROOT_TOWN,
    FLAG_VISITED_OLDALE_TOWN,
    FLAG_VISITED_DEWFORD_TOWN,
    FLAG_VISITED_LAVARIDGE_TOWN,
    FLAG_VISITED_FALLARBOR_TOWN,
    FLAG_VISITED_VERDANTURF_TOWN,
    FLAG_VISITED_PACIFIDLOG_TOWN,
    FLAG_VISITED_PETALBURG_CITY,
    FLAG_VISITED_SLATEPORT_CITY,
    FLAG_VISITED_MAUVILLE_CITY,
    FLAG_VISITED_RUSTBORO_CITY,
    FLAG_VISITED_FORTREE_CITY,
    FLAG_VISITED_LILYCOVE_CITY,
    FLAG_VISITED_MOSSDEEP_CITY,
    FLAG_VISITED_SOOTOPOLIS_CITY,
    FLAG_VISITED_EVER_GRANDE_CITY,
    FLAG_LANDMARK_POKEMON_LEAGUE,
    FLAG_LANDMARK_BATTLE_FRONTIER,
};

static u8 Debug_CheckToggleFlags(u8 id)
{
    u8 result = FALSE;

    switch (id)
    {
        case DEBUG_FLAGVAR_MENU_ITEM_TOGGLE_POKEDEX:
            result = FlagGet(FLAG_SYS_POKEDEX_GET);
            break;
        case DEBUG_FLAGVAR_MENU_ITEM_TOGGLE_NATDEX:
            result = IsNationalPokedexEnabled();
            break;
        case DEBUG_FLAGVAR_MENU_ITEM_TOGGLE_POKENAV:
            result = FlagGet(FLAG_SYS_POKENAV_GET);
            break;
        case DEBUG_FLAGVAR_MENU_ITEM_TOGGLE_MATCH_CALL:
            result = FlagGet(FLAG_ADDED_MATCH_CALL_TO_POKENAV) && FlagGet(FLAG_HAS_MATCH_CALL);
            break;
        case DEBUG_FLAGVAR_MENU_ITEM_TOGGLE_RUN_SHOES:
            result = FlagGet(FLAG_SYS_B_DASH);
            break;
        case DEBUG_FLAGVAR_MENU_ITEM_TOGGLE_LOCATIONS:
            result = TRUE;
            for (u32 i = 0; i < ARRAY_COUNT(sLocationFlags); i++)
            {
                if (!FlagGet(sLocationFlags[i]))
                {
                    result = FALSE;
                    break;
                }
            }
            break;
        case DEBUG_FLAGVAR_MENU_ITEM_TOGGLE_BADGES_ALL:
            result = TRUE;
            for (u32 i = 0; i < ARRAY_COUNT(gBadgeFlags); i++)
            {
                if (!FlagGet(gBadgeFlags[i]))
                {
                    result = FALSE;
                    break;
                }
            }
            break;
        case DEBUG_FLAGVAR_MENU_ITEM_TOGGLE_GAME_CLEAR:
            result = FlagGet(FLAG_SYS_GAME_CLEAR);
            break;
        case DEBUG_FLAGVAR_MENU_ITEM_TOGGLE_FRONTIER_PASS:
            result = FlagGet(FLAG_SYS_FRONTIER_PASS);
            break;
    #if OW_FLAG_NO_COLLISION != 0
        case DEBUG_FLAGVAR_MENU_ITEM_TOGGLE_COLLISION:
            result = FlagGet(OW_FLAG_NO_COLLISION);
            break;
    #endif
    #if OW_FLAG_NO_ENCOUNTER != 0
        case DEBUG_FLAGVAR_MENU_ITEM_TOGGLE_ENCOUNTER:
            result = FlagGet(OW_FLAG_NO_ENCOUNTER);
            break;
    #endif
    #if OW_FLAG_NO_TRAINER_SEE != 0
        case DEBUG_FLAGVAR_MENU_ITEM_TOGGLE_TRAINER_SEE:
            result = FlagGet(OW_FLAG_NO_TRAINER_SEE);
            break;
    #endif
    #if B_FLAG_NO_BAG_USE != 0
        case DEBUG_FLAGVAR_MENU_ITEM_TOGGLE_BAG_USE:
            result = FlagGet(B_FLAG_NO_BAG_USE);
            break;
    #endif
    #if B_FLAG_NO_CATCHING != 0
        case DEBUG_FLAGVAR_MENU_ITEM_TOGGLE_CATCHING:
            result = FlagGet(B_FLAG_NO_CATCHING);
            break;
    #endif
        default:
            result = 0xFF;
            break;
    }

    return result;
}

static u8 Debug_GenerateListMenuNames(void)
{
    const u8 sColor_Red[] = _("{COLOR RED}");
    const u8 sColor_Green[] = _("{COLOR GREEN}");
    u32 i, flagResult = 0;
    u8 const *name = NULL;

    u8 totalItems = 0;
    if (sDebugMenuListData->listId == 1)
        // Failsafe to prevent memory corruption
        totalItems = min(ARRAY_COUNT(sDebugMenu_Actions_Flags) - 1, DEBUG_MAX_MENU_ITEMS);

    // Copy item names for all entries but the last (which is Cancel)
    for (i = 0; i < totalItems; i++)
    {
        if (sDebugMenuListData->listId == 1)
        {
            flagResult = Debug_CheckToggleFlags(i);
            name = sDebugMenu_Actions_Flags[i].text;
        }

        if (flagResult == 0xFF)
        {
            StringCopy(&sDebugMenuListData->itemNames[i][0], name);
        }
        else if (flagResult)
        {
            StringCopy(gStringVar1, sColor_Green);
            StringExpandPlaceholders(gStringVar4, name);
            StringCopy(&sDebugMenuListData->itemNames[i][0], gStringVar4);
        }
        else
        {
            StringCopy(gStringVar1, sColor_Red);
            StringExpandPlaceholders(gStringVar4, name);
            StringCopy(&sDebugMenuListData->itemNames[i][0], gStringVar4);
        }

        sDebugMenuListData->listItems[i].name = &sDebugMenuListData->itemNames[i][0];
        sDebugMenuListData->listItems[i].id = i;
    }
    return totalItems;
}

static void Debug_RefreshListMenu(u8 taskId)
{
    u8 totalItems = Debug_GenerateListMenuNames();

    // Set list menu data
    gMultiuseListMenuTemplate.items = sDebugMenuListData->listItems;
    gMultiuseListMenuTemplate.totalItems = totalItems;
    gMultiuseListMenuTemplate.maxShowed = DEBUG_MENU_HEIGHT_MAIN;
    gMultiuseListMenuTemplate.windowId = gTasks[taskId].tWindowId;
    gMultiuseListMenuTemplate.header_X = 0;
    gMultiuseListMenuTemplate.item_X = 8;
    gMultiuseListMenuTemplate.cursor_X = 0;
    gMultiuseListMenuTemplate.upText_Y = 1;
    gMultiuseListMenuTemplate.cursorPal = 2;
    gMultiuseListMenuTemplate.fillValue = 1;
    gMultiuseListMenuTemplate.cursorShadowPal = 3;
    gMultiuseListMenuTemplate.lettersSpacing = 1;
    gMultiuseListMenuTemplate.itemVerticalPadding = 0;
    gMultiuseListMenuTemplate.scrollMultiple = LIST_NO_MULTIPLE_SCROLL;
    gMultiuseListMenuTemplate.fontId = 1;
    gMultiuseListMenuTemplate.cursorKind = 0;
}

static void DebugTask_HandleMenuInput_General(u8 taskId)
{
    const struct DebugMenuOption *options = Debug_GetCurrentCallbackMenu();
    u32 input = ListMenu_ProcessInput(gTasks[taskId].tMenuTaskId);
    struct DebugMenuOption option = options[input];

    if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SELECT);
        if (option.action != NULL)
        {
            if (IsSubMenuAction(option.action))
            {
                ((DebugSubmenuFunc)option.action)(taskId, option.actionParams);
            }
            else if (option.action == DebugAction_ExecuteScript)
            {
                Debug_DestroyMenu_Full_Script(taskId, (const u8 *)option.actionParams);
            }
            else if (option.action == DebugAction_ToggleFlag)
            {
                ((DebugFunc)option.actionParams)(taskId);
                DebugAction_ToggleFlag(taskId);
            }
            else
            {
                ((DebugFunc)option.action)(taskId);
            }
        }
    }
    else if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        if (Debug_GetCurrentCallbackMenu() != NULL && Debug_RemoveCallbackMenu() != 0)
        {
            Debug_DestroyMenu(taskId);
            if (sDebugMenuListData->listId != 0)
                sDebugMenuListData->listId = 0;
            Debug_ShowMenu(DebugTask_HandleMenuInput_General, NULL);
        }
        else
        {
            Debug_DestroyMenu_Full(taskId);
            ScriptContext_Enable();
        }
    }
}

static void DebugAction_OpenSubMenuFlagsVars(u8 taskId, const struct DebugMenuOption *items)
{
    Debug_DestroyMenu(taskId);
    sDebugMenuListData->listId = 1;
    Debug_ShowMenu(DebugTask_HandleMenuInput_General, items);
}

static void DebugAction_OpenSubMenu(u8 taskId, const struct DebugMenuOption *items)
{
    Debug_DestroyMenu(taskId);
    sDebugMenuListData->listId = 0;
    Debug_ShowMenu(DebugTask_HandleMenuInput_General, items);
}

static void DebugAction_OpenSubMenuFakeRTC(u8 taskId, const struct DebugMenuOption *items)
{
    if (!OW_USE_FAKE_RTC)
    {
        Debug_DestroyMenu_Full_Script(taskId, Debug_EventScript_FakeRTCNotEnabled);
    }
    else
    {
        Debug_DestroyMenu(taskId);
        Debug_ShowMenu(DebugTask_HandleMenuInput_General, items);
    }
}

static void DebugAction_ExecuteScript(u8 taskId, const u8 *script)
{
    Debug_DestroyMenu_Full_Script(taskId, script);
}

static void DebugAction_ToggleFlag(u8 taskId)
{
    Debug_GenerateListMenuNames();
    RedrawListMenu(gTasks[taskId].tMenuTaskId);
}

static void DebugAction_OpenSubMenuCreateFollowerNPC(u8 taskId, const struct DebugMenuOption *items)
{
    if (FNPC_ENABLE_NPC_FOLLOWERS)
    {
        Debug_DestroyMenu(taskId);
        Debug_ShowMenu(DebugTask_HandleMenuInput_General, items);
    }
    else
    {
        Debug_DestroyMenu_Full_Script(taskId, Debug_Follower_NPC_Not_Enabled);
    }
}

// *******************************
// Actions Utilities

static void DebugAction_Util_Fly(u8 taskId)
{
    Debug_DestroyMenu_Full(taskId);
    SetMainCallback2(CB2_OpenFlyMap);
}

#define tMapGroup  data[5]
#define tMapNum    data[6]
#define tWarp      data[7]

#define LAST_MAP_GROUP (MAP_GROUPS_COUNT - 1)

static void DebugAction_Util_Warp_Warp(u8 taskId)
{
    u8 windowId;

    ClearStdWindowAndFrame(gTasks[taskId].tWindowId, TRUE);
    RemoveWindow(gTasks[taskId].tWindowId);

    HideMapNamePopUpWindow();
    LoadMessageBoxAndBorderGfx();
    windowId = AddWindow(&sDebugMenuWindowTemplateExtra);
    DrawStdWindowFrame(windowId, FALSE);

    CopyWindowToVram(windowId, COPYWIN_FULL);

    ConvertIntToDecimalStringN(gStringVar1, gTasks[taskId].tInput, STR_CONV_MODE_LEADING_ZEROS, 3);
    ConvertIntToDecimalStringN(gStringVar2, LAST_MAP_GROUP, STR_CONV_MODE_LEADING_ZEROS, 3);
    StringExpandPlaceholders(gStringVar1, sDebugText_Util_WarpToMap_SelMax);
    StringCopy(gStringVar3, gText_DigitIndicator[0]);
    StringExpandPlaceholders(gStringVar4, sDebugText_Util_WarpToMap_SelectMapGroup);
    AddTextPrinterParameterized(windowId, DEBUG_MENU_FONT, gStringVar4, 0, 0, 0, NULL);

    gTasks[taskId].func = DebugAction_Util_Warp_SelectMapGroup;
    gTasks[taskId].tSubWindowId = windowId;
    gTasks[taskId].tInput = 0;
    gTasks[taskId].tDigit = 0;
    gTasks[taskId].tMapGroup = 0;
    gTasks[taskId].tMapNum = 0;
    gTasks[taskId].tWarp = 0;
}

static void DebugAction_Util_Warp_SelectMapGroup(u8 taskId)
{
    if (JOY_NEW(DPAD_ANY))
    {
        PlaySE(SE_SELECT);
        Debug_HandleInput_Numeric(taskId, 0, LAST_MAP_GROUP, 3);

        ConvertIntToDecimalStringN(gStringVar1, gTasks[taskId].tInput, STR_CONV_MODE_LEADING_ZEROS, 3);
        ConvertIntToDecimalStringN(gStringVar2, LAST_MAP_GROUP, STR_CONV_MODE_LEADING_ZEROS, 3);
        StringExpandPlaceholders(gStringVar1, sDebugText_Util_WarpToMap_SelMax);
        StringCopy(gStringVar3, gText_DigitIndicator[gTasks[taskId].tDigit]);
        StringExpandPlaceholders(gStringVar4, sDebugText_Util_WarpToMap_SelectMapGroup);
        AddTextPrinterParameterized(gTasks[taskId].tSubWindowId, DEBUG_MENU_FONT, gStringVar4, 0, 0, 0, NULL);
    }

    if (JOY_NEW(A_BUTTON))
    {
        gTasks[taskId].tMapGroup = gTasks[taskId].tInput;
        gTasks[taskId].tInput = 0;
        gTasks[taskId].tDigit = 0;

        ConvertIntToDecimalStringN(gStringVar1, gTasks[taskId].tInput, STR_CONV_MODE_LEADING_ZEROS, (MAP_GROUP_COUNT[gTasks[taskId].tMapGroup] - 1 >= 100) ? 3 : 2);
        ConvertIntToDecimalStringN(gStringVar2, MAP_GROUP_COUNT[gTasks[taskId].tMapGroup] - 1, STR_CONV_MODE_LEADING_ZEROS, (MAP_GROUP_COUNT[gTasks[taskId].tMapGroup] - 1 >= 100) ? 3 : 2);
        StringExpandPlaceholders(gStringVar1, sDebugText_Util_WarpToMap_SelMax);
        GetMapName(gStringVar2, Overworld_GetMapHeaderByGroupAndId(gTasks[taskId].tMapGroup, gTasks[taskId].tInput)->regionMapSectionId, 0);
        StringCopy(gStringVar3, gText_DigitIndicator[gTasks[taskId].tDigit]);
        StringExpandPlaceholders(gStringVar4, sDebugText_Util_WarpToMap_SelectMap);
        AddTextPrinterParameterized(gTasks[taskId].tSubWindowId, DEBUG_MENU_FONT, gStringVar4, 0, 0, 0, NULL);

        gTasks[taskId].func = DebugAction_Util_Warp_SelectMap;
    }
    else if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        DebugAction_DestroyExtraWindow(taskId);
    }
}

static void DebugAction_Util_Warp_SelectMap(u8 taskId)
{
    u8 max_value = MAP_GROUP_COUNT[gTasks[taskId].tMapGroup]; //maps in the selected map group

    if (JOY_NEW(DPAD_ANY))
    {
        PlaySE(SE_SELECT);
        Debug_HandleInput_Numeric(taskId, 0, max_value - 1, 3);

        ConvertIntToDecimalStringN(gStringVar1, gTasks[taskId].tInput, STR_CONV_MODE_LEADING_ZEROS, (max_value >= 100) ? 3 : 2);
        ConvertIntToDecimalStringN(gStringVar2, MAP_GROUP_COUNT[gTasks[taskId].tMapGroup] - 1, STR_CONV_MODE_LEADING_ZEROS, (max_value >= 100) ? 3 : 2);
        StringExpandPlaceholders(gStringVar1, sDebugText_Util_WarpToMap_SelMax);
        GetMapName(gStringVar2, Overworld_GetMapHeaderByGroupAndId(gTasks[taskId].tMapGroup, gTasks[taskId].tInput)->regionMapSectionId, 0);
        StringCopy(gStringVar3, gText_DigitIndicator[gTasks[taskId].tDigit]);
        StringExpandPlaceholders(gStringVar4, sDebugText_Util_WarpToMap_SelectMap);
        AddTextPrinterParameterized(gTasks[taskId].tSubWindowId, DEBUG_MENU_FONT, gStringVar4, 0, 0, 0, NULL);
    }

    if (JOY_NEW(A_BUTTON))
    {
        gTasks[taskId].tMapNum = gTasks[taskId].tInput;
        gTasks[taskId].tInput = 0;
        gTasks[taskId].tDigit = 0;

        StringCopy(gStringVar3, gText_DigitIndicator[gTasks[taskId].tDigit]);
        ConvertIntToDecimalStringN(gStringVar1, gTasks[taskId].tInput, STR_CONV_MODE_LEADING_ZEROS, 3);
        StringExpandPlaceholders(gStringVar4, sDebugText_Util_WarpToMap_SelectWarp);
        AddTextPrinterParameterized(gTasks[taskId].tSubWindowId, DEBUG_MENU_FONT, gStringVar4, 0, 0, 0, NULL);
        gTasks[taskId].func = DebugAction_Util_Warp_SelectWarp;
    }
    else if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        DebugAction_DestroyExtraWindow(taskId);
    }
}

static void DebugAction_Util_Warp_SelectWarp(u8 taskId)
{
    if (JOY_NEW(DPAD_ANY))
    {
        PlaySE(SE_SELECT);
        if (JOY_NEW(DPAD_UP))
        {
            gTasks[taskId].tInput += sPowersOfTen[gTasks[taskId].tDigit];
            if (gTasks[taskId].tInput > 10)
                gTasks[taskId].tInput = 10;
        }
        if (JOY_NEW(DPAD_DOWN))
        {
            gTasks[taskId].tInput -= sPowersOfTen[gTasks[taskId].tDigit];
            if (gTasks[taskId].tInput < 0)
                gTasks[taskId].tInput = 0;
        }

        StringCopy(gStringVar3, gText_DigitIndicator[gTasks[taskId].tDigit]);
        ConvertIntToDecimalStringN(gStringVar1, gTasks[taskId].tInput, STR_CONV_MODE_LEADING_ZEROS, 3);
        StringExpandPlaceholders(gStringVar4, sDebugText_Util_WarpToMap_SelectWarp);
        AddTextPrinterParameterized(gTasks[taskId].tSubWindowId, DEBUG_MENU_FONT, gStringVar4, 0, 0, 0, NULL);
    }

    if (JOY_NEW(A_BUTTON))
    {
        gTasks[taskId].tWarp = gTasks[taskId].tInput;
        //If there's no warp with the number available, warp to the center of the map.
        SetWarpDestinationToMapWarp(gTasks[taskId].tMapGroup, gTasks[taskId].tMapNum, gTasks[taskId].tWarp);
        DoWarp();
        ResetInitialPlayerAvatarState();
        DebugAction_DestroyExtraWindow(taskId);
    }
    else if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        DebugAction_DestroyExtraWindow(taskId);
    }
}

#undef tMapGroup
#undef tMapNum
#undef tWarp

void CheckSaveBlock1Size(struct ScriptContext *ctx)
{
    u32 currSb1Size = sizeof(struct SaveBlock1);
    u32 maxSb1Size = SECTOR_DATA_SIZE * (SECTOR_ID_SAVEBLOCK1_END - SECTOR_ID_SAVEBLOCK1_START + 1);
    ConvertIntToDecimalStringN(gStringVar1, currSb1Size, STR_CONV_MODE_LEFT_ALIGN, 6);
    ConvertIntToDecimalStringN(gStringVar2, maxSb1Size, STR_CONV_MODE_LEFT_ALIGN, 6);
    ConvertIntToDecimalStringN(gStringVar3, maxSb1Size - currSb1Size, STR_CONV_MODE_LEFT_ALIGN, 6);
    ConvertIntToDecimalStringN(gStringVar4, 1, STR_CONV_MODE_LEFT_ALIGN, 6);
}

void CheckSaveBlock2Size(struct ScriptContext *ctx)
{
    u32 currSb2Size = (sizeof(struct SaveBlock2));
    u32 maxSb2Size = SECTOR_DATA_SIZE;
    ConvertIntToDecimalStringN(gStringVar1, currSb2Size, STR_CONV_MODE_LEFT_ALIGN, 6);
    ConvertIntToDecimalStringN(gStringVar2, maxSb2Size, STR_CONV_MODE_LEFT_ALIGN, 6);
    ConvertIntToDecimalStringN(gStringVar3, maxSb2Size - currSb2Size, STR_CONV_MODE_LEFT_ALIGN, 6);
}

void CheckSaveBlock3Size(struct ScriptContext *ctx)
{
    u32 currSb3Size = (sizeof(struct SaveBlock3));
    u32 maxSb3Size = SAVE_BLOCK_3_CHUNK_SIZE * NUM_SECTORS_PER_SLOT;
    ConvertIntToDecimalStringN(gStringVar1, currSb3Size, STR_CONV_MODE_LEFT_ALIGN, 6);
    ConvertIntToDecimalStringN(gStringVar2, maxSb3Size, STR_CONV_MODE_LEFT_ALIGN, 6);
    ConvertIntToDecimalStringN(gStringVar3, maxSb3Size - currSb3Size, STR_CONV_MODE_LEFT_ALIGN, 6);
}

void CheckPokemonStorageSize(struct ScriptContext *ctx)
{
    u32 currPkmnStorageSize = sizeof(struct PokemonStorage);
    u32 maxPkmnStorageSize = SECTOR_DATA_SIZE * (SECTOR_ID_PKMN_STORAGE_END - SECTOR_ID_PKMN_STORAGE_START + 1);
    ConvertIntToDecimalStringN(gStringVar1, currPkmnStorageSize, STR_CONV_MODE_LEFT_ALIGN, 6);
    ConvertIntToDecimalStringN(gStringVar2, maxPkmnStorageSize, STR_CONV_MODE_LEFT_ALIGN, 6);
    ConvertIntToDecimalStringN(gStringVar3, maxPkmnStorageSize - currPkmnStorageSize, STR_CONV_MODE_LEFT_ALIGN, 6);
}

enum RoundMode
{
    ROUND_CEILING,
    ROUND_NEAREST,
    ROUND_FLOOR,
};

static u8 *ConvertQ22_10ToDecimalString(u8 *string, u32 q22_10, u32 decimalDigits, enum RoundMode roundMode)
{
    string = ConvertIntToDecimalStringN(string, q22_10 >> 10, STR_CONV_MODE_LEFT_ALIGN, 10);

    if (decimalDigits == 0)
        return string;

    *string++ = CHAR_PERIOD;

    q22_10 &= (1 << 10) - 1;
    while (decimalDigits-- > 1)
    {
        q22_10 *= 10;
        *string++ = CHAR_0 + (q22_10 >> 10);
        q22_10 &= (1 << 10) - 1;
    }

    q22_10 *= 10;
    switch (roundMode)
    {
    case ROUND_CEILING: q22_10 += (1 << 10) - 1; break;
    case ROUND_NEAREST: q22_10 += 1 << (10 - 1); break;
    case ROUND_FLOOR:                            break;
    }
    *string++ = CHAR_0 + (q22_10 >> 10);

    *string++ = EOS;

    return string;
}

void CheckROMSize(struct ScriptContext *ctx)
{
    extern u8 __rom_end[];
    u32 currROMSizeB = __rom_end - (const u8 *)ROM_START;
    u32 currROMSizeKB = (currROMSizeB + 1023) / 1024;
    u32 currROMFreeKB = ((const u8 *)ROM_END - __rom_end) / 1024;
    ConvertQ22_10ToDecimalString(gStringVar1, currROMSizeKB, 2, ROUND_CEILING);
    ConvertQ22_10ToDecimalString(gStringVar2, currROMFreeKB, 2, ROUND_FLOOR);
}

static void DebugAction_Util_Weather(u8 taskId)
{
    u8 windowId;

    ClearStdWindowAndFrame(gTasks[taskId].tWindowId, TRUE);
    RemoveWindow(gTasks[taskId].tWindowId);

    HideMapNamePopUpWindow();
    LoadMessageBoxAndBorderGfx();
    windowId = AddWindow(&sDebugMenuWindowTemplateWeather);
    DrawStdWindowFrame(windowId, FALSE);

    CopyWindowToVram(windowId, COPYWIN_FULL);

    //Display initial ID
    StringCopy(gStringVar2, gText_DigitIndicator[0]);
    ConvertIntToDecimalStringN(gStringVar3, 1, STR_CONV_MODE_LEADING_ZEROS, 2);
    StringCopyPadded(gStringVar1, GetWeatherName(0), CHAR_SPACE, 30);
    StringExpandPlaceholders(gStringVar4, sDebugText_Util_Weather_ID);
    AddTextPrinterParameterized(windowId, DEBUG_MENU_FONT, gStringVar4, 0, 0, 0, NULL);

    gTasks[taskId].func = DebugAction_Util_Weather_SelectId;
    gTasks[taskId].tSubWindowId = windowId;
    gTasks[taskId].tInput = 0;
    gTasks[taskId].tDigit = 0;
}

static void DebugAction_Util_Weather_SelectId(u8 taskId)
{
    if (JOY_NEW(DPAD_ANY))
    {
        PlaySE(SE_SELECT);
        Debug_HandleInput_Numeric(taskId, WEATHER_NONE, WEATHER_COUNT - 1, 3);

        StringCopy(gStringVar2, gText_DigitIndicator[gTasks[taskId].tDigit]);
        ConvertIntToDecimalStringN(gStringVar3, gTasks[taskId].tInput, STR_CONV_MODE_LEADING_ZEROS, 2);

        StringCopyPadded(gStringVar1, GetWeatherName(gTasks[taskId].tInput), CHAR_SPACE, 30);

        StringExpandPlaceholders(gStringVar4, sDebugText_Util_Weather_ID);
        AddTextPrinterParameterized(gTasks[taskId].tSubWindowId, DEBUG_MENU_FONT, gStringVar4, 0, 0, 0, NULL);
    }

    if (JOY_NEW(A_BUTTON))
    {
        if (gTasks[taskId].tInput <= 14 || gTasks[taskId].tInput >= 20)
        {
            gTasks[taskId].data[5] = gTasks[taskId].tInput;
            SetWeather(gTasks[taskId].data[5]);
        }
    }
    else if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        DebugAction_DestroyExtraWindow(taskId);
    }
}

static void DebugAction_Util_WatchCredits(u8 taskId)
{
    Debug_DestroyMenu_Full(taskId);
    SetMainCallback2(CB2_StartCreditsSequence);
}

static void DebugAction_Player_Name(u8 taskId)
{
    DoNamingScreen(NAMING_SCREEN_PLAYER, gSaveBlock2Ptr->playerName, gSaveBlock2Ptr->playerGender, 0, 0, CB2_ReturnToFieldContinueScript);
}

static void DebugAction_Player_Gender(u8 taskId)
{
    if (gSaveBlock2Ptr->playerGender == MALE)
        gSaveBlock2Ptr->playerGender = FEMALE;
    else
        gSaveBlock2Ptr->playerGender = MALE;
    Debug_DestroyMenu_Full(taskId);
    ScriptContext_Enable();
}

static void DebugAction_Player_Id(u8 taskId)
{
    u32 trainerId = Random32();
    SetTrainerId(trainerId, gSaveBlock2Ptr->playerTrainerId);
    Debug_DestroyMenu_Full(taskId);
    ScriptContext_Enable();
}

static void DebugAction_Util_CheatStart(u8 taskId)
{
    if (!FlagGet(FLAG_SYS_CLOCK_SET))
        RtcInitLocalTimeOffset(0, 0);

    InitTimeBasedEvents();
    Debug_DestroyMenu_Full_Script(taskId, Debug_CheatStart);
}

void BufferExpansionVersion(struct ScriptContext *ctx)
{
    static const u8 sText_Released[] = _("\nRelease Build");
    static const u8 sText_Unreleased[] = _("\nDevelopment Build");
    u8 *string = gStringVar1;
    *string++ = CHAR_v;
    string = ConvertIntToDecimalStringN(string, EXPANSION_VERSION_MAJOR, STR_CONV_MODE_LEFT_ALIGN, 3);
    *string++ = CHAR_PERIOD;
    string = ConvertIntToDecimalStringN(string, EXPANSION_VERSION_MINOR, STR_CONV_MODE_LEFT_ALIGN, 3);
    *string++ = CHAR_PERIOD;
    string = ConvertIntToDecimalStringN(string, EXPANSION_VERSION_PATCH, STR_CONV_MODE_LEFT_ALIGN, 3);
    if (EXPANSION_TAGGED_RELEASE)
        string = StringCopy(string, sText_Released);
    else
        string = StringCopy(string, sText_Unreleased);
}

void DebugMenu_CalculateTime(struct ScriptContext *ctx)
{
    if (OW_USE_FAKE_RTC)
    {
        struct SiiRtcInfo *rtc = FakeRtc_GetCurrentTime();
        StringExpandPlaceholders(gStringVar1, gDayNameStringsTable[rtc->dayOfWeek]);
        ConvertIntToDecimalStringN(gStringVar2, rtc->hour, STR_CONV_MODE_LEFT_ALIGN, 3);
        ConvertIntToDecimalStringN(gStringVar3, rtc->minute, STR_CONV_MODE_LEADING_ZEROS, 2);
    }
    else
    {
        u32 day = ((gLocalTime.days - 1) + 6) % 7 ;
        RtcCalcLocalTime();
        StringExpandPlaceholders(gStringVar1, gDayNameStringsTable[day]);
        ConvertIntToDecimalStringN(gStringVar2, gLocalTime.hours, STR_CONV_MODE_LEFT_ALIGN, 3);
        ConvertIntToDecimalStringN(gStringVar3, gLocalTime.minutes, STR_CONV_MODE_LEADING_ZEROS, 2);
    }
}

void DebugMenu_CalculateTimeOfDay(struct ScriptContext *ctx)
{
    enum TimeOfDay timeOfDay = GetTimeOfDay();
    switch (timeOfDay)
    {
        case TIME_MORNING:
        case TIME_DAY:
        case TIME_EVENING:
        case TIME_NIGHT:
            StringExpandPlaceholders(gStringVar1, gTimeOfDayStringsTable[timeOfDay]);
            break;
        case TIMES_OF_DAY_COUNT:
            break;
    }
}

// *******************************
// Actions Flags and Vars
static void Debug_Display_FlagInfo(u32 flag, u32 digit, u8 windowId)
{
    ConvertIntToDecimalStringN(gStringVar1, flag, STR_CONV_MODE_LEADING_ZEROS, DEBUG_NUMBER_DIGITS_FLAGS);
    ConvertIntToHexStringN(gStringVar2, flag, STR_CONV_MODE_LEFT_ALIGN, 3);
    StringExpandPlaceholders(gStringVar1, COMPOUND_STRING("{STR_VAR_1}{CLEAR_TO 90}\n0x{STR_VAR_2}{CLEAR_TO 90}"));
    if (FlagGet(flag))
        StringCopyPadded(gStringVar2, sDebugText_True, CHAR_SPACE, 15);
    else
        StringCopyPadded(gStringVar2, sDebugText_False, CHAR_SPACE, 15);
    StringCopy(gStringVar3, gText_DigitIndicator[digit]);
    StringExpandPlaceholders(gStringVar4, COMPOUND_STRING("Flag: {STR_VAR_1}{CLEAR_TO 90}\n{STR_VAR_2}{CLEAR_TO 90}\n{STR_VAR_3}"));
    AddTextPrinterParameterized(windowId, DEBUG_MENU_FONT, gStringVar4, 0, 0, 0, NULL);
}

static void DebugAction_FlagsVars_Flags(u8 taskId)
{
    u8 windowId;

    ClearStdWindowAndFrame(gTasks[taskId].tWindowId, TRUE);
    RemoveWindow(gTasks[taskId].tWindowId);

    HideMapNamePopUpWindow();
    LoadMessageBoxAndBorderGfx();
    windowId = AddWindow(&sDebugMenuWindowTemplateExtra);
    DrawStdWindowFrame(windowId, FALSE);

    CopyWindowToVram(windowId, COPYWIN_FULL);

    // Display initial flag
    Debug_Display_FlagInfo(FLAG_TEMP_1, 0, windowId);

    gTasks[taskId].func = DebugAction_FlagsVars_FlagsSelect;
    gTasks[taskId].tSubWindowId = windowId;
    gTasks[taskId].tInput = FLAG_TEMP_1;
    gTasks[taskId].tDigit = 0;
}

static void DebugAction_FlagsVars_FlagsSelect(u8 taskId)
{
    if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SELECT);
        FlagToggle(gTasks[taskId].tInput);
    }
    else if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        DebugAction_DestroyExtraWindow(taskId);
        return;
    }

    Debug_HandleInput_Numeric(taskId, 1, FLAGS_COUNT - 1, DEBUG_NUMBER_DIGITS_FLAGS);

    if (JOY_NEW(DPAD_ANY) || JOY_NEW(A_BUTTON))
    {
        Debug_Display_FlagInfo(gTasks[taskId].tInput, gTasks[taskId].tDigit, gTasks[taskId].tSubWindowId);
    }
}

#define tVarValue  data[5]

static void DebugAction_FlagsVars_Vars(u8 taskId)
{
    u8 windowId;

    ClearStdWindowAndFrame(gTasks[taskId].tWindowId, TRUE);
    RemoveWindow(gTasks[taskId].tWindowId);

    HideMapNamePopUpWindow();
    LoadMessageBoxAndBorderGfx();
    windowId = AddWindow(&sDebugMenuWindowTemplateExtra);
    DrawStdWindowFrame(windowId, FALSE);

    CopyWindowToVram(windowId, COPYWIN_FULL);

    // Display initial var
    ConvertIntToDecimalStringN(gStringVar1, VARS_START, STR_CONV_MODE_LEADING_ZEROS, DEBUG_NUMBER_DIGITS_VARIABLES);
    ConvertIntToHexStringN(gStringVar2, VARS_START, STR_CONV_MODE_LEFT_ALIGN, 4);
    StringExpandPlaceholders(gStringVar1, sDebugText_FlagsVars_VariableHex);
    ConvertIntToDecimalStringN(gStringVar3, 0, STR_CONV_MODE_LEADING_ZEROS, DEBUG_NUMBER_DIGITS_VARIABLES);
    StringCopyPadded(gStringVar3, gStringVar3, CHAR_SPACE, 15);
    StringCopy(gStringVar2, gText_DigitIndicator[0]);
    StringExpandPlaceholders(gStringVar4, sDebugText_FlagsVars_Variable);
    AddTextPrinterParameterized(windowId, DEBUG_MENU_FONT, gStringVar4, 0, 0, 0, NULL);

    gTasks[taskId].func = DebugAction_FlagsVars_Select;
    gTasks[taskId].tSubWindowId = windowId;
    gTasks[taskId].tInput = VARS_START;
    gTasks[taskId].tDigit = 0;
    gTasks[taskId].tVarValue = 0;
}

static void DebugAction_FlagsVars_Select(u8 taskId)
{
    Debug_HandleInput_Numeric(taskId, VARS_START, VARS_END, DEBUG_NUMBER_DIGITS_VARIABLES);

    if (JOY_NEW(DPAD_ANY))
    {
        PlaySE(SE_SELECT);

        ConvertIntToDecimalStringN(gStringVar1, gTasks[taskId].tInput, STR_CONV_MODE_LEADING_ZEROS, DEBUG_NUMBER_DIGITS_VARIABLES);
        ConvertIntToHexStringN(gStringVar2, gTasks[taskId].tInput, STR_CONV_MODE_LEFT_ALIGN, 4);
        StringExpandPlaceholders(gStringVar1, sDebugText_FlagsVars_VariableHex);
        if (VarGetIfExist(gTasks[taskId].tInput) == 0xFFFF)
            gTasks[taskId].tVarValue = 0;
        else
            gTasks[taskId].tVarValue = VarGet(gTasks[taskId].tInput);
        ConvertIntToDecimalStringN(gStringVar3, gTasks[taskId].tVarValue, STR_CONV_MODE_LEADING_ZEROS, DEBUG_NUMBER_DIGITS_VARIABLES);
        StringCopy(gStringVar2, gText_DigitIndicator[gTasks[taskId].tDigit]);

        //Combine str's to full window string
        StringExpandPlaceholders(gStringVar4, sDebugText_FlagsVars_Variable);
        AddTextPrinterParameterized(gTasks[taskId].tSubWindowId, DEBUG_MENU_FONT, gStringVar4, 0, 0, 0, NULL);
    }

    if (JOY_NEW(A_BUTTON))
    {
        gTasks[taskId].tDigit = 0;

        PlaySE(SE_SELECT);

        ConvertIntToDecimalStringN(gStringVar1, gTasks[taskId].tInput, STR_CONV_MODE_LEADING_ZEROS, DEBUG_NUMBER_DIGITS_VARIABLES);
        ConvertIntToHexStringN(gStringVar2, gTasks[taskId].tInput, STR_CONV_MODE_LEFT_ALIGN, 4);
        StringExpandPlaceholders(gStringVar1, sDebugText_FlagsVars_VariableHex);
        if (VarGetIfExist(gTasks[taskId].tInput) == 0xFFFF)
            gTasks[taskId].tVarValue = 0;
        else
            gTasks[taskId].tVarValue = VarGet(gTasks[taskId].tInput);
        ConvertIntToDecimalStringN(gStringVar3, gTasks[taskId].tVarValue, STR_CONV_MODE_LEADING_ZEROS, DEBUG_NUMBER_DIGITS_VARIABLES);
        StringCopyPadded(gStringVar3, gStringVar3, CHAR_SPACE, 15);
        StringCopy(gStringVar2, gText_DigitIndicator[gTasks[taskId].tDigit]);
        StringExpandPlaceholders(gStringVar4, sDebugText_FlagsVars_VariableValueSet);
        AddTextPrinterParameterized(gTasks[taskId].tSubWindowId, DEBUG_MENU_FONT, gStringVar4, 0, 0, 0, NULL);

        gTasks[taskId].data[6] = gTasks[taskId].data[5]; //New value selector
        gTasks[taskId].func = DebugAction_FlagsVars_SetValue;
    }
    else if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        DebugAction_DestroyExtraWindow(taskId);
        return;
    }
}

static void DebugAction_FlagsVars_SetValue(u8 taskId)
{
    if (JOY_NEW(DPAD_UP))
    {
        if (gTasks[taskId].data[6] + sPowersOfTen[gTasks[taskId].tDigit] <= 32000)
            gTasks[taskId].data[6] += sPowersOfTen[gTasks[taskId].tDigit];
        else
            gTasks[taskId].data[6] = 32000 - 1;

        if (gTasks[taskId].data[6] >= 32000)
            gTasks[taskId].data[6] = 32000 - 1;
    }
    if (JOY_NEW(DPAD_DOWN))
    {
        gTasks[taskId].data[6] -= sPowersOfTen[gTasks[taskId].tDigit];
        if (gTasks[taskId].data[6] < 0)
            gTasks[taskId].data[6] = 0;
    }
    if (JOY_NEW(DPAD_LEFT))
    {
        gTasks[taskId].tDigit -= 1;
        if (gTasks[taskId].tDigit < 0)
            gTasks[taskId].tDigit = 0;
    }
    if (JOY_NEW(DPAD_RIGHT))
    {
        gTasks[taskId].tDigit += 1;
        if (gTasks[taskId].tDigit > 4)
            gTasks[taskId].tDigit = 4;
    }

    if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SELECT);
        VarSet(gTasks[taskId].tInput, gTasks[taskId].data[6]);
    }
    else if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        DebugAction_DestroyExtraWindow(taskId);
        return;
    }

    if (JOY_NEW(DPAD_ANY) || JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SELECT);

        ConvertIntToDecimalStringN(gStringVar1, gTasks[taskId].tInput, STR_CONV_MODE_LEADING_ZEROS, DEBUG_NUMBER_DIGITS_VARIABLES);
        ConvertIntToHexStringN(gStringVar2, gTasks[taskId].tInput, STR_CONV_MODE_LEFT_ALIGN, 4);
        StringExpandPlaceholders(gStringVar1, sDebugText_FlagsVars_VariableHex);
        StringCopyPadded(gStringVar1, gStringVar1, CHAR_SPACE, 15);
        ConvertIntToDecimalStringN(gStringVar3, gTasks[taskId].data[6], STR_CONV_MODE_LEADING_ZEROS, DEBUG_NUMBER_DIGITS_VARIABLES);
        StringCopyPadded(gStringVar3, gStringVar3, CHAR_SPACE, 15);
        StringCopy(gStringVar2, gText_DigitIndicator[gTasks[taskId].tDigit]);
        StringExpandPlaceholders(gStringVar4, sDebugText_FlagsVars_VariableValueSet);
        AddTextPrinterParameterized(gTasks[taskId].tSubWindowId, DEBUG_MENU_FONT, gStringVar4, 0, 0, 0, NULL);
    }
}

#undef tVarValue

static void DebugAction_FlagsVars_PokedexFlags_All(u8 taskId)
{
    u16 i;
    for (i = 0; i < NATIONAL_DEX_COUNT; i++)
    {
        GetSetPokedexFlag(i + 1, FLAG_SET_CAUGHT);
        GetSetPokedexFlag(i + 1, FLAG_SET_SEEN);
    }
    Debug_DestroyMenu_Full(taskId);
    ScriptContext_Enable();
}

static void DebugAction_FlagsVars_PokedexFlags_Reset(u8 taskId)
{
    int boxId, boxPosition, partyId;
    u16 species;

    // Reset Pokedex to emtpy
    memset(&gSaveBlock1Ptr->dexCaught, 0, sizeof(gSaveBlock1Ptr->dexCaught));
    memset(&gSaveBlock1Ptr->dexSeen, 0, sizeof(gSaveBlock1Ptr->dexSeen));

    // Add party Pokemon to Pokedex
    for (partyId = 0; partyId < PARTY_SIZE; partyId++)
    {
        if (GetMonData(&gPlayerParty[partyId], MON_DATA_SANITY_HAS_SPECIES))
        {
            species = GetMonData(&gPlayerParty[partyId], MON_DATA_SPECIES);
            GetSetPokedexFlag(SpeciesToNationalPokedexNum(species), FLAG_SET_CAUGHT);
            GetSetPokedexFlag(SpeciesToNationalPokedexNum(species), FLAG_SET_SEEN);
        }
    }

    // Add box Pokemon to Pokedex
    for (boxId = 0; boxId < TOTAL_BOXES_COUNT; boxId++)
    {
        for (boxPosition = 0; boxPosition < IN_BOX_COUNT; boxPosition++)
        {
            if (GetBoxMonData(&gPokemonStoragePtr->boxes[boxId][boxPosition], MON_DATA_SANITY_HAS_SPECIES))
            {
                species = GetBoxMonData(&gPokemonStoragePtr->boxes[boxId][boxPosition], MON_DATA_SPECIES);
                GetSetPokedexFlag(SpeciesToNationalPokedexNum(species), FLAG_SET_CAUGHT);
                GetSetPokedexFlag(SpeciesToNationalPokedexNum(species), FLAG_SET_SEEN);
            }
        }
    }
    Debug_DestroyMenu_Full(taskId);
    ScriptContext_Enable();
}

static void DebugAction_FlagsVars_SwitchDex(u8 taskId)
{
    if (FlagGet(FLAG_SYS_POKEDEX_GET))
        PlaySE(SE_PC_OFF);
    else
        PlaySE(SE_PC_LOGIN);
    FlagToggle(FLAG_SYS_POKEDEX_GET);
}

static void DebugAction_FlagsVars_SwitchNatDex(u8 taskId)
{
    if (IsNationalPokedexEnabled())
    {
        DisableNationalPokedex();
        PlaySE(SE_PC_OFF);
    }
    else
    {
        EnableNationalPokedex();
        PlaySE(SE_PC_LOGIN);
    }
}

static void DebugAction_FlagsVars_SwitchPokeNav(u8 taskId)
{
    if (FlagGet(FLAG_SYS_POKENAV_GET))
        PlaySE(SE_PC_OFF);
    else
        PlaySE(SE_PC_LOGIN);
    FlagToggle(FLAG_SYS_POKENAV_GET);
}

static void DebugAction_FlagsVars_SwitchMatchCall(u8 taskId)
{
    if (FlagGet(FLAG_ADDED_MATCH_CALL_TO_POKENAV))
    {
        PlaySE(SE_PC_OFF);
        FlagClear(FLAG_ADDED_MATCH_CALL_TO_POKENAV);
        FlagClear(FLAG_HAS_MATCH_CALL);
    }
    else
    {
        PlaySE(SE_PC_LOGIN);
        FlagSet(FLAG_ADDED_MATCH_CALL_TO_POKENAV);
        FlagSet(FLAG_HAS_MATCH_CALL);
    }
}

static void DebugAction_FlagsVars_RunningShoes(u8 taskId)
{
    if (FlagGet(FLAG_SYS_B_DASH))
        PlaySE(SE_PC_OFF);
    else
        PlaySE(SE_PC_LOGIN);
    FlagToggle(FLAG_SYS_B_DASH);
}

static void DebugAction_FlagsVars_ToggleFlyFlags(u8 taskId)
{
    if (FlagGet(sLocationFlags[ARRAY_COUNT(sLocationFlags) - 1]))
    {
        PlaySE(SE_PC_OFF);
        for (u32 i = 0; i < ARRAY_COUNT(sLocationFlags); i++)
            FlagClear(sLocationFlags[i]);
    }
    else
    {
        PlaySE(SE_PC_LOGIN);
        for (u32 i = 0; i < ARRAY_COUNT(sLocationFlags); i++)
            FlagSet(sLocationFlags[i]);
    }
}

static void DebugAction_FlagsVars_ToggleBadgeFlags(u8 taskId)
{
    if (FlagGet(gBadgeFlags[ARRAY_COUNT(gBadgeFlags) - 1]))
    {
        PlaySE(SE_PC_OFF);
        for (u32 i = 0; i < ARRAY_COUNT(gBadgeFlags); i++)
            FlagClear(gBadgeFlags[i]);
    }
    else
    {
        PlaySE(SE_PC_LOGIN);
        for (u32 i = 0; i < ARRAY_COUNT(gBadgeFlags); i++)
            FlagSet(gBadgeFlags[i]);
    }
}

static void DebugAction_FlagsVars_ToggleGameClear(u8 taskId)
{
    // Sound effect
    if (FlagGet(FLAG_SYS_GAME_CLEAR))
        PlaySE(SE_PC_OFF);
    else
        PlaySE(SE_PC_LOGIN);
    FlagToggle(FLAG_SYS_GAME_CLEAR);
}

static void DebugAction_FlagsVars_ToggleFrontierPass(u8 taskId)
{
    // Sound effect
    if (FlagGet(FLAG_SYS_FRONTIER_PASS))
        PlaySE(SE_PC_OFF);
    else
        PlaySE(SE_PC_LOGIN);
    FlagToggle(FLAG_SYS_FRONTIER_PASS);
}

static void DebugAction_FlagsVars_CollisionOnOff(u8 taskId)
{
#if OW_FLAG_NO_COLLISION == 0
    Debug_DestroyMenu_Full_Script(taskId, Debug_FlagsNotSetOverworldConfigMessage);
#else
    if (FlagGet(OW_FLAG_NO_COLLISION))
        PlaySE(SE_PC_OFF);
    else
        PlaySE(SE_PC_LOGIN);
    FlagToggle(OW_FLAG_NO_COLLISION);
#endif
}

static void DebugAction_FlagsVars_EncounterOnOff(u8 taskId)
{
#if OW_FLAG_NO_ENCOUNTER == 0
    Debug_DestroyMenu_Full_Script(taskId, Debug_FlagsNotSetOverworldConfigMessage);
#else
    if (FlagGet(OW_FLAG_NO_ENCOUNTER))
        PlaySE(SE_PC_OFF);
    else
        PlaySE(SE_PC_LOGIN);
    FlagToggle(OW_FLAG_NO_ENCOUNTER);
#endif
}

static void DebugAction_FlagsVars_TrainerSeeOnOff(u8 taskId)
{
#if OW_FLAG_NO_TRAINER_SEE == 0
    Debug_DestroyMenu_Full_Script(taskId, Debug_FlagsNotSetOverworldConfigMessage);
#else
    if (FlagGet(OW_FLAG_NO_TRAINER_SEE))
        PlaySE(SE_PC_OFF);
    else
        PlaySE(SE_PC_LOGIN);
    FlagToggle(OW_FLAG_NO_TRAINER_SEE);
#endif
}

static void DebugAction_FlagsVars_BagUseOnOff(u8 taskId)
{
#if B_FLAG_NO_BAG_USE == 0
    Debug_DestroyMenu_Full_Script(taskId, Debug_FlagsNotSetBattleConfigMessage);
#else
    if (FlagGet(B_FLAG_NO_BAG_USE))
        PlaySE(SE_PC_OFF);
    else
        PlaySE(SE_PC_LOGIN);
    FlagToggle(B_FLAG_NO_BAG_USE);
#endif
}

static void DebugAction_FlagsVars_CatchingOnOff(u8 taskId)
{
#if B_FLAG_NO_CATCHING == 0
    Debug_DestroyMenu_Full_Script(taskId, Debug_FlagsNotSetBattleConfigMessage);
#else
    if (FlagGet(B_FLAG_NO_CATCHING))
        PlaySE(SE_PC_OFF);
    else
        PlaySE(SE_PC_LOGIN);
    FlagToggle(B_FLAG_NO_CATCHING);
#endif
}

// *******************************
// Actions Give
#define ITEM_TAG 0xFDF3
#define tItemId    data[5]
#define tSpriteId  data[6]

static void Debug_Display_ItemInfo(u32 itemId, u32 digit, u8 windowId)
{
    StringCopy(gStringVar2, gText_DigitIndicator[digit]);
    u8* end = CopyItemName(itemId, gStringVar1);
    WrapFontIdToFit(gStringVar1, end, DEBUG_MENU_FONT, WindowWidthPx(windowId));
    StringCopyPadded(gStringVar1, gStringVar1, CHAR_SPACE, 15);
    ConvertIntToDecimalStringN(gStringVar3, itemId, STR_CONV_MODE_LEADING_ZEROS, DEBUG_NUMBER_DIGITS_ITEMS);
    StringExpandPlaceholders(gStringVar4, COMPOUND_STRING("Item ID: {STR_VAR_3}\n{STR_VAR_1}{CLEAR_TO 90}\n\n{STR_VAR_2}"));
    AddTextPrinterParameterized(windowId, DEBUG_MENU_FONT, gStringVar4, 0, 0, 0, NULL);
}

static void DebugAction_Give_Item(u8 taskId)
{
    u8 windowId;

    ClearStdWindowAndFrame(gTasks[taskId].tWindowId, TRUE);
    RemoveWindow(gTasks[taskId].tWindowId);

    HideMapNamePopUpWindow();
    LoadMessageBoxAndBorderGfx();
    windowId = AddWindow(&sDebugMenuWindowTemplateExtra);
    DrawStdWindowFrame(windowId, FALSE);

    CopyWindowToVram(windowId, COPYWIN_FULL);

    // Display initial item
    Debug_Display_ItemInfo(1, 0, windowId);

    gTasks[taskId].func = DebugAction_Give_Item_SelectId;
    gTasks[taskId].tSubWindowId = windowId;
    gTasks[taskId].tInput = 1;
    gTasks[taskId].tDigit = 0;
    gTasks[taskId].tSpriteId = AddItemIconSprite(ITEM_TAG, ITEM_TAG, gTasks[taskId].tInput);
    gSprites[gTasks[taskId].tSpriteId].x2 = DEBUG_NUMBER_ICON_X+10;
    gSprites[gTasks[taskId].tSpriteId].y2 = DEBUG_NUMBER_ICON_Y+10;
    gSprites[gTasks[taskId].tSpriteId].oam.priority = 0;
}

static void DestroyItemIcon(u8 taskId)
{
    FreeSpriteTilesByTag(ITEM_TAG);
    FreeSpritePaletteByTag(ITEM_TAG);
    FreeSpriteOamMatrix(&gSprites[gTasks[taskId].tSpriteId]);
    DestroySprite(&gSprites[gTasks[taskId].tSpriteId]);
}

static void Debug_Display_ItemQuantity(u32 quantity, u32 digit, u8 windowId)
{
    StringCopy(gStringVar2, gText_DigitIndicator[digit]);
    ConvertIntToDecimalStringN(gStringVar1, quantity, STR_CONV_MODE_LEADING_ZEROS, DEBUG_NUMBER_DIGITS_ITEM_QUANTITY);
    StringCopyPadded(gStringVar1, gStringVar1, CHAR_SPACE, 15);
    StringExpandPlaceholders(gStringVar4, COMPOUND_STRING("Quantity:{CLEAR_TO 90}\n{STR_VAR_1}{CLEAR_TO 90}\n\n{STR_VAR_2}"));
    AddTextPrinterParameterized(windowId, DEBUG_MENU_FONT, gStringVar4, 0, 0, 0, NULL);
}

static void DebugAction_Give_Item_SelectId(u8 taskId)
{
    if (JOY_NEW(DPAD_ANY))
    {
        PlaySE(SE_SELECT);
        Debug_HandleInput_Numeric(taskId, 1, ITEMS_COUNT - 1, DEBUG_NUMBER_DIGITS_ITEMS);
        Debug_Display_ItemInfo(gTasks[taskId].tInput, gTasks[taskId].tDigit, gTasks[taskId].tSubWindowId);
        DestroyItemIcon(taskId);
        gTasks[taskId].tSpriteId = AddItemIconSprite(ITEM_TAG, ITEM_TAG, gTasks[taskId].tInput);
        gSprites[gTasks[taskId].tSpriteId].x2 = DEBUG_NUMBER_ICON_X+10;
        gSprites[gTasks[taskId].tSpriteId].y2 = DEBUG_NUMBER_ICON_Y+10;
        gSprites[gTasks[taskId].tSpriteId].oam.priority = 0;
    }

    if (JOY_NEW(A_BUTTON))
    {
        gTasks[taskId].tItemId = gTasks[taskId].tInput;
        gTasks[taskId].tInput = 1;
        gTasks[taskId].tDigit = 0;
        Debug_Display_ItemQuantity(gTasks[taskId].tInput, gTasks[taskId].tDigit, gTasks[taskId].tSubWindowId);
        gTasks[taskId].func = DebugAction_Give_Item_SelectQuantity;
    }
    else if (JOY_NEW(B_BUTTON))
    {
        DestroyItemIcon(taskId);

        PlaySE(SE_SELECT);
        DebugAction_DestroyExtraWindow(taskId);
    }
}

static void DebugAction_Give_Item_SelectQuantity(u8 taskId)
{
    u32 itemId = gTasks[taskId].tItemId;

    if (JOY_NEW(DPAD_ANY))
    {
        PlaySE(SE_SELECT);
        Debug_HandleInput_Numeric(taskId, 1, MAX_BAG_ITEM_CAPACITY, MAX_ITEM_DIGITS);
        Debug_Display_ItemQuantity(gTasks[taskId].tInput, gTasks[taskId].tDigit, gTasks[taskId].tSubWindowId);
    }

    if (JOY_NEW(A_BUTTON))
    {
        DestroyItemIcon(taskId);

        PlaySE(MUS_LEVEL_UP);
        AddBagItem(itemId, gTasks[taskId].tInput);
        DebugAction_DestroyExtraWindow(taskId);
    }
    else if (JOY_NEW(B_BUTTON))
    {
        DestroyItemIcon(taskId);

        PlaySE(SE_SELECT);
        DebugAction_DestroyExtraWindow(taskId);
    }
}

#undef tItemId
#undef tSpriteId

//Pokemon
static void ResetMonDataStruct(struct DebugMonData *sDebugMonData)
{
    sDebugMonData->species          = 1;
    sDebugMonData->level            = MIN_LEVEL;
    sDebugMonData->isShiny          = FALSE;
    sDebugMonData->nature           = 0;
    sDebugMonData->abilityNum       = 0;
    sDebugMonData->teraType         = TYPE_NONE;
    sDebugMonData->dynamaxLevel     = 0;
    sDebugMonData->gmaxFactor       = FALSE;
    for (u32 i = 0; i < NUM_STATS; i++)
    {
        sDebugMonData->monIVs[i] = 0;
        sDebugMonData->monEVs[i] = 0;
    }
}

#define tIsComplex  data[5]
#define tSpriteId   data[6]
#define tIterator   data[7]

static void Debug_Display_SpeciesInfo(u32 species, u32 digit, u8 windowId)
{
    StringCopy(gStringVar2, gText_DigitIndicator[digit]);
    u8 *end = StringCopy(gStringVar1, GetSpeciesName(species));
    WrapFontIdToFit(gStringVar1, end, DEBUG_MENU_FONT, WindowWidthPx(windowId));
    StringCopyPadded(gStringVar1, gStringVar1, CHAR_SPACE, 15);
    ConvertIntToDecimalStringN(gStringVar3, species, STR_CONV_MODE_LEADING_ZEROS, DEBUG_NUMBER_DIGITS_ITEMS);
    StringExpandPlaceholders(gStringVar4, COMPOUND_STRING("Species: {STR_VAR_3}\n{STR_VAR_1}{CLEAR_TO 90}\n\n{STR_VAR_2}{CLEAR_TO 90}"));
    AddTextPrinterParameterized(windowId, DEBUG_MENU_FONT, gStringVar4, 0, 0, 0, NULL);
}

static void DebugAction_Give_PokemonSimple(u8 taskId)
{
    u8 windowId;

    //Mon data struct
    sDebugMonData = AllocZeroed(sizeof(struct DebugMonData));
    ResetMonDataStruct(sDebugMonData);

    //Window initialization
    ClearStdWindowAndFrame(gTasks[taskId].tWindowId, TRUE);
    RemoveWindow(gTasks[taskId].tWindowId);

    HideMapNamePopUpWindow();
    LoadMessageBoxAndBorderGfx();
    windowId = AddWindow(&sDebugMenuWindowTemplateExtra);
    DrawStdWindowFrame(windowId, FALSE);

    CopyWindowToVram(windowId, COPYWIN_FULL);

    // Display initial Pokémon
    Debug_Display_SpeciesInfo(sDebugMonData->species, 0, windowId);

    //Set task data
    gTasks[taskId].func = DebugAction_Give_Pokemon_SelectId;
    gTasks[taskId].tSubWindowId = windowId;
    gTasks[taskId].tInput = sDebugMonData->species;
    gTasks[taskId].tDigit = 0;
    gTasks[taskId].tIsComplex = FALSE;

    FreeMonIconPalettes();
    LoadMonIconPalette(gTasks[taskId].tInput);
    gTasks[taskId].tSpriteId = CreateMonIcon(gTasks[taskId].tInput, SpriteCB_MonIcon, DEBUG_NUMBER_ICON_X, DEBUG_NUMBER_ICON_Y, 4, 0);
    gSprites[gTasks[taskId].tSpriteId].oam.priority = 0;
}

static void DebugAction_Give_PokemonComplex(u8 taskId)
{
    u8 windowId;

    //Mon data struct
    sDebugMonData = AllocZeroed(sizeof(struct DebugMonData));
    ResetMonDataStruct(sDebugMonData);

    //Window initialization
    ClearStdWindowAndFrame(gTasks[taskId].tWindowId, TRUE);
    RemoveWindow(gTasks[taskId].tWindowId);

    HideMapNamePopUpWindow();
    LoadMessageBoxAndBorderGfx();
    windowId = AddWindow(&sDebugMenuWindowTemplateExtra);
    DrawStdWindowFrame(windowId, FALSE);

    CopyWindowToVram(windowId, COPYWIN_FULL);

    // Display initial Pokémon
    Debug_Display_SpeciesInfo(sDebugMonData->species, 0, windowId);

    gTasks[taskId].func = DebugAction_Give_Pokemon_SelectId;
    gTasks[taskId].tSubWindowId = windowId;
    gTasks[taskId].tInput = 1;
    gTasks[taskId].tDigit = 0;
    gTasks[taskId].tIsComplex = TRUE;

    FreeMonIconPalettes();
    LoadMonIconPalette(gTasks[taskId].tInput);
    gTasks[taskId].tSpriteId = CreateMonIcon(gTasks[taskId].tInput, SpriteCB_MonIcon, DEBUG_NUMBER_ICON_X, DEBUG_NUMBER_ICON_Y, 4, 0);
    gSprites[gTasks[taskId].tSpriteId].oam.priority = 0;
    gTasks[taskId].tIterator = 0;
}

static void Debug_Display_Level(u32 level, u32 digit, u8 windowId)
{
    StringCopy(gStringVar2, gText_DigitIndicator[digit]);
    ConvertIntToDecimalStringN(gStringVar1, level, STR_CONV_MODE_LEADING_ZEROS, 3);
    StringCopyPadded(gStringVar1, gStringVar1, CHAR_SPACE, 15);
    StringExpandPlaceholders(gStringVar4, COMPOUND_STRING("Level:{CLEAR_TO 90}\n{STR_VAR_1}{CLEAR_TO 90}\n{CLEAR_TO 90}\n{STR_VAR_2}{CLEAR_TO 90}"));
    AddTextPrinterParameterized(windowId, DEBUG_MENU_FONT, gStringVar4, 0, 0, 0, NULL);
}

static void DebugAction_Give_Pokemon_SelectId(u8 taskId)
{
    if (JOY_NEW(DPAD_ANY))
    {
        PlaySE(SE_SELECT);
        Debug_HandleInput_Numeric(taskId, 1, NUM_SPECIES - 1, DEBUG_NUMBER_DIGITS_ITEMS);
        Debug_Display_SpeciesInfo(gTasks[taskId].tInput, gTasks[taskId].tDigit, gTasks[taskId].tSubWindowId);
        FreeAndDestroyMonIconSprite(&gSprites[gTasks[taskId].tSpriteId]);
        FreeMonIconPalettes();
        LoadMonIconPalette(gTasks[taskId].tInput);
        gTasks[taskId].tSpriteId = CreateMonIcon(gTasks[taskId].tInput, SpriteCB_MonIcon, DEBUG_NUMBER_ICON_X, DEBUG_NUMBER_ICON_Y, 4, 0);
        gSprites[gTasks[taskId].tSpriteId].oam.priority = 0;
    }

    if (JOY_NEW(A_BUTTON))
    {
        sDebugMonData->species = gTasks[taskId].tInput;
        gTasks[taskId].tInput = 1;
        gTasks[taskId].tDigit = 0;

        Debug_Display_Level(gTasks[taskId].tInput, gTasks[taskId].tDigit, gTasks[taskId].tSubWindowId);

        gTasks[taskId].func = DebugAction_Give_Pokemon_SelectLevel;
    }
    else if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        Free(sDebugMonData);
        FreeMonIconPalettes();
        FreeAndDestroyMonIconSprite(&gSprites[gTasks[taskId].tSpriteId]);
        DebugAction_DestroyExtraWindow(taskId);
    }
}

static void Debug_Display_TrueFalse(bool32 value, u8 windowId, const u8 *titleStr)
{
    static const u8 *txtStr;
    txtStr = value ? sDebugText_True : sDebugText_False;
    StringCopyPadded(gStringVar2, txtStr, CHAR_SPACE, 15);
    ConvertIntToDecimalStringN(gStringVar3, value, STR_CONV_MODE_LEADING_ZEROS, 0);
    StringCopyPadded(gStringVar3, gStringVar3, CHAR_SPACE, 15);
    StringExpandPlaceholders(gStringVar4, titleStr);
    AddTextPrinterParameterized(windowId, DEBUG_MENU_FONT, gStringVar4, 0, 0, 0, NULL);
}

static void DebugAction_Give_Pokemon_SelectLevel(u8 taskId)
{
    if (JOY_NEW(DPAD_ANY))
    {
        PlaySE(SE_SELECT);
        Debug_HandleInput_Numeric(taskId, 1, MAX_LEVEL, 3);
        Debug_Display_Level(gTasks[taskId].tInput, gTasks[taskId].tDigit, gTasks[taskId].tSubWindowId);
    }

    if (JOY_NEW(A_BUTTON))
    {
        FreeMonIconPalettes();
        FreeAndDestroyMonIconSprite(&gSprites[gTasks[taskId].tSpriteId]);
        if (gTasks[taskId].tIsComplex == FALSE)
        {
            PlaySE(MUS_LEVEL_UP);
            ScriptGiveMon(sDebugMonData->species, gTasks[taskId].tInput, ITEM_NONE);
            // Set flag for user convenience
            FlagSet(FLAG_SYS_POKEMON_GET);
            Free(sDebugMonData);
            DebugAction_DestroyExtraWindow(taskId);
        }
        else
        {
            sDebugMonData->level = gTasks[taskId].tInput;
            gTasks[taskId].tInput = 0;
            gTasks[taskId].tDigit = 0;
            Debug_Display_TrueFalse(gTasks[taskId].tInput, gTasks[taskId].tSubWindowId, sDebugText_PokemonShiny);
            gTasks[taskId].func = DebugAction_Give_Pokemon_SelectShiny;
        }
    }
    else if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        Free(sDebugMonData);
        FreeMonIconPalettes();
        FreeAndDestroyMonIconSprite(&gSprites[gTasks[taskId].tSpriteId]);
        DebugAction_DestroyExtraWindow(taskId);
    }
}

static void Debug_Display_Nature(u32 natureId, u32 digit, u8 windowId)
{
    StringCopy(gStringVar2, gText_DigitIndicator[digit]);
    ConvertIntToDecimalStringN(gStringVar3, natureId, STR_CONV_MODE_LEADING_ZEROS, 2);
    StringCopyPadded(gStringVar3, gStringVar3, CHAR_SPACE, 15);
    StringCopy(gStringVar1, gNaturesInfo[natureId].name);
    StringExpandPlaceholders(gStringVar4, COMPOUND_STRING("Nature ID: {STR_VAR_3}{CLEAR_TO 90}\n{STR_VAR_1}{CLEAR_TO 90}\n{CLEAR_TO 90}\n{STR_VAR_2}{CLEAR_TO 90}"));
    AddTextPrinterParameterized(windowId, DEBUG_MENU_FONT, gStringVar4, 0, 0, 0, NULL);
}

static void DebugAction_Give_Pokemon_SelectShiny(u8 taskId)
{
    if (JOY_NEW(DPAD_ANY))
    {
        PlaySE(SE_SELECT);
        gTasks[taskId].tInput ^= JOY_NEW(DPAD_UP | DPAD_DOWN) > 0;
        Debug_Display_TrueFalse(gTasks[taskId].tInput, gTasks[taskId].tSubWindowId, sDebugText_PokemonShiny);
    }

    if (JOY_NEW(A_BUTTON))
    {
        sDebugMonData->isShiny = gTasks[taskId].tInput;
        gTasks[taskId].tInput = 0;
        gTasks[taskId].tDigit = 0;
        Debug_Display_Nature(gTasks[taskId].tInput, gTasks[taskId].tDigit, gTasks[taskId].tSubWindowId);
        gTasks[taskId].func = DebugAction_Give_Pokemon_SelectNature;
    }
    else if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        Free(sDebugMonData);
        DebugAction_DestroyExtraWindow(taskId);
    }
}

static void Debug_Display_Ability(u32 abilityId, u32 digit, u8 windowId)//(u32 natureId, u32 digit, u8 windowId)
{
    StringCopy(gStringVar2, gText_DigitIndicator[digit]);
    ConvertIntToDecimalStringN(gStringVar3, abilityId, STR_CONV_MODE_LEADING_ZEROS, 2);
    StringCopyPadded(gStringVar3, gStringVar3, CHAR_SPACE, 15);
    u8 *end = StringCopy(gStringVar1, gAbilitiesInfo[abilityId].name);
    WrapFontIdToFit(gStringVar1, end, DEBUG_MENU_FONT, WindowWidthPx(windowId));
    StringExpandPlaceholders(gStringVar4, COMPOUND_STRING("Ability Num: {STR_VAR_3}{CLEAR_TO 90}\n{STR_VAR_1}{CLEAR_TO 90}\n{CLEAR_TO 90}\n{STR_VAR_2}{CLEAR_TO 90}"));
    AddTextPrinterParameterized(windowId, DEBUG_MENU_FONT, gStringVar4, 0, 0, 0, NULL);
}

static void DebugAction_Give_Pokemon_SelectNature(u8 taskId)
{
    if (JOY_NEW(DPAD_ANY))
    {
        PlaySE(SE_SELECT);

        if (JOY_NEW(DPAD_UP))
        {
            gTasks[taskId].tInput += sPowersOfTen[gTasks[taskId].tDigit];
            if (gTasks[taskId].tInput > NUM_NATURES - 1)
                gTasks[taskId].tInput = NUM_NATURES - 1;
        }
        if (JOY_NEW(DPAD_DOWN))
        {
            gTasks[taskId].tInput -= sPowersOfTen[gTasks[taskId].tDigit];
            if (gTasks[taskId].tInput < 0)
                gTasks[taskId].tInput = 0;
        }

        Debug_Display_Nature(gTasks[taskId].tInput, gTasks[taskId].tDigit, gTasks[taskId].tSubWindowId);
    }

    if (JOY_NEW(A_BUTTON))
    {
        sDebugMonData->nature = gTasks[taskId].tInput;
        gTasks[taskId].tInput = 0;
        gTasks[taskId].tDigit = 0;

        u32 abilityId = GetAbilityBySpecies(sDebugMonData->species, 0);
        Debug_Display_Ability(abilityId, gTasks[taskId].tDigit, gTasks[taskId].tSubWindowId);

        gTasks[taskId].func = DebugAction_Give_Pokemon_SelectAbility;
    }
    else if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        Free(sDebugMonData);
        DebugAction_DestroyExtraWindow(taskId);
    }
}

static void Debug_Display_TeraType(u32 typeId, u32 digit, u8 windowId)
{
    StringCopy(gStringVar2, gText_DigitIndicator[digit]);
    ConvertIntToDecimalStringN(gStringVar3, typeId, STR_CONV_MODE_LEADING_ZEROS, 2);
    StringCopyPadded(gStringVar3, gStringVar3, CHAR_SPACE, 15);
    StringCopy(gStringVar1, gTypesInfo[typeId].name);
    StringExpandPlaceholders(gStringVar4, COMPOUND_STRING("Tera Type: {STR_VAR_3}{CLEAR_TO 90}\n{STR_VAR_1}{CLEAR_TO 90}\n{CLEAR_TO 90}\n{STR_VAR_2}{CLEAR_TO 90}"));
    AddTextPrinterParameterized(windowId, DEBUG_MENU_FONT, gStringVar4, 0, 0, 0, NULL);
}

static void DebugAction_Give_Pokemon_SelectAbility(u8 taskId)
{
    u8 abilityCount = NUM_ABILITY_SLOTS - 1; //-1 for proper iteration
    u8 i = 0;

    if (JOY_NEW(DPAD_ANY))
    {
        PlaySE(SE_SELECT);

        if (JOY_NEW(DPAD_UP))
        {
            gTasks[taskId].tInput += sPowersOfTen[gTasks[taskId].tDigit];
            if (gTasks[taskId].tInput > abilityCount)
                gTasks[taskId].tInput = abilityCount;
        }
        if (JOY_NEW(DPAD_DOWN))
        {
            gTasks[taskId].tInput -= sPowersOfTen[gTasks[taskId].tDigit];
            if (gTasks[taskId].tInput < 0)
                gTasks[taskId].tInput = 0;
        }

        while (GetAbilityBySpecies(sDebugMonData->species, gTasks[taskId].tInput - i) == ABILITY_NONE && gTasks[taskId].tInput - i < NUM_ABILITY_SLOTS)
        {
            i++;
        }
        u32 abilityId = GetAbilityBySpecies(sDebugMonData->species, gTasks[taskId].tInput - i);
        Debug_Display_Ability(abilityId, gTasks[taskId].tDigit, gTasks[taskId].tSubWindowId);
    }

    if (JOY_NEW(A_BUTTON))
    {
        sDebugMonData->abilityNum = gTasks[taskId].tInput - i;
        gTasks[taskId].tInput = 0;
        gTasks[taskId].tDigit = 0;

        Debug_Display_TeraType(gTasks[taskId].tInput, gTasks[taskId].tDigit, gTasks[taskId].tSubWindowId);

        gTasks[taskId].func = DebugAction_Give_Pokemon_SelectTeraType;
    }
    else if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        Free(sDebugMonData);
        DebugAction_DestroyExtraWindow(taskId);
    }
}

static void Debug_Display_DynamaxLevel(u32 level, u32 digit, u8 windowId)
{
    StringCopy(gStringVar2, gText_DigitIndicator[digit]);
    ConvertIntToDecimalStringN(gStringVar1, level, STR_CONV_MODE_LEADING_ZEROS, 2);
    StringCopyPadded(gStringVar1, gStringVar1, CHAR_SPACE, 15);
    StringExpandPlaceholders(gStringVar4, COMPOUND_STRING("Dmax Lvl:{CLEAR_TO 90}\n{STR_VAR_1}{CLEAR_TO 90}\n{CLEAR_TO 90}\n{STR_VAR_2}{CLEAR_TO 90}"));
    AddTextPrinterParameterized(windowId, DEBUG_MENU_FONT, gStringVar4, 0, 0, 0, NULL);
}

static void DebugAction_Give_Pokemon_SelectTeraType(u8 taskId)
{
    if (JOY_NEW(DPAD_ANY))
    {
        PlaySE(SE_SELECT);

        if (JOY_NEW(DPAD_UP))
        {
            gTasks[taskId].tInput += sPowersOfTen[gTasks[taskId].tDigit];
            if (gTasks[taskId].tInput > NUMBER_OF_MON_TYPES - 1)
                gTasks[taskId].tInput = NUMBER_OF_MON_TYPES - 1;
        }
        if (JOY_NEW(DPAD_DOWN))
        {
            gTasks[taskId].tInput -= sPowersOfTen[gTasks[taskId].tDigit];
            if (gTasks[taskId].tInput < 0)
                gTasks[taskId].tInput = 0;
        }

        Debug_Display_TeraType(gTasks[taskId].tInput, gTasks[taskId].tDigit, gTasks[taskId].tSubWindowId);
    }

    if (JOY_NEW(A_BUTTON))
    {
        sDebugMonData->teraType = gTasks[taskId].tInput;
        gTasks[taskId].tInput = 0;
        gTasks[taskId].tDigit = 0;

        Debug_Display_DynamaxLevel(gTasks[taskId].tInput, gTasks[taskId].tDigit, gTasks[taskId].tSubWindowId);

        gTasks[taskId].func = DebugAction_Give_Pokemon_SelectDynamaxLevel;
    }
    else if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        Free(sDebugMonData);
        DebugAction_DestroyExtraWindow(taskId);
    }
}

static void Debug_Display_GigantamaxFactor(u32 input, u8 windowId)
{
    Debug_Display_TrueFalse(input, windowId, COMPOUND_STRING("Gmax Factor:{CLEAR_TO 90}\n   {STR_VAR_2}{CLEAR_TO 90}\n{CLEAR_TO 90}\n{CLEAR_TO 90}"));
}

static void DebugAction_Give_Pokemon_SelectDynamaxLevel(u8 taskId)
{
    if (JOY_NEW(DPAD_ANY))
    {
        PlaySE(SE_SELECT);
        Debug_HandleInput_Numeric(taskId, 0, MAX_DYNAMAX_LEVEL, 2);
        Debug_Display_DynamaxLevel(gTasks[taskId].tInput, gTasks[taskId].tDigit, gTasks[taskId].tSubWindowId);
    }

    if (JOY_NEW(A_BUTTON))
    {
        sDebugMonData->dynamaxLevel = gTasks[taskId].tInput;
        gTasks[taskId].tInput = 0;
        gTasks[taskId].tDigit = 0;
        Debug_Display_GigantamaxFactor(gTasks[taskId].tInput, gTasks[taskId].tSubWindowId);
        gTasks[taskId].func = DebugAction_Give_Pokemon_SelectGigantamaxFactor;
    }
    else if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        Free(sDebugMonData);
        FreeMonIconPalettes();
        FreeAndDestroyMonIconSprite(&gSprites[gTasks[taskId].tSpriteId]);
        DebugAction_DestroyExtraWindow(taskId);
    }
}

static void Debug_Display_StatInfo(const u8* text, u32 stat, u32 value, u32 digit, u8 windowId, u32 maxValue)
{
    StringCopy(gStringVar1, gStatNamesTable[stat]);
    StringCopy(gStringVar2, gText_DigitIndicator[digit]);
    ConvertIntToDecimalStringN(gStringVar3, value, STR_CONV_MODE_LEADING_ZEROS, CountDigits(maxValue));
    StringCopyPadded(gStringVar3, gStringVar3, CHAR_SPACE, 15);
    StringExpandPlaceholders(gStringVar4, text);
    AddTextPrinterParameterized(windowId, DEBUG_MENU_FONT, gStringVar4, 0, 0, 0, NULL);
}

static void DebugAction_Give_Pokemon_SelectGigantamaxFactor(u8 taskId)
{
    if (JOY_NEW(DPAD_ANY))
    {
        PlaySE(SE_SELECT);
        gTasks[taskId].tInput ^= JOY_NEW(DPAD_UP | DPAD_DOWN) > 0;
        Debug_Display_GigantamaxFactor(gTasks[taskId].tInput, gTasks[taskId].tSubWindowId);
    }

    if (JOY_NEW(A_BUTTON))
    {
        sDebugMonData->gmaxFactor = gTasks[taskId].tInput;
        gTasks[taskId].tInput = 0;
        gTasks[taskId].tDigit = 0;
        Debug_Display_StatInfo(sDebugText_IVs, gTasks[taskId].tIterator, gTasks[taskId].tInput, gTasks[taskId].tDigit, gTasks[taskId].tSubWindowId, MAX_PER_STAT_IVS);
        gTasks[taskId].func = DebugAction_Give_Pokemon_SelectIVs;
    }
    else if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        Free(sDebugMonData);
        DebugAction_DestroyExtraWindow(taskId);
    }
}

static void DebugAction_Give_Pokemon_SelectIVs(u8 taskId)
{
    if (JOY_NEW(DPAD_ANY))
    {
        PlaySE(SE_SELECT);
        Debug_HandleInput_Numeric(taskId, 0, MAX_PER_STAT_IVS, 3);
        Debug_Display_StatInfo(sDebugText_IVs, gTasks[taskId].tIterator, gTasks[taskId].tInput, gTasks[taskId].tDigit, gTasks[taskId].tSubWindowId, MAX_PER_STAT_IVS);
    }

    //If A or B button
    if (JOY_NEW(A_BUTTON))
    {
        // Set IVs for stat
        sDebugMonData->monIVs[gTasks[taskId].tIterator] = gTasks[taskId].tInput;

        //Check if all IVs set
        if (gTasks[taskId].tIterator != NUM_STATS - 1)
        {
            gTasks[taskId].tIterator++;
            gTasks[taskId].tInput = 0;
            gTasks[taskId].tDigit = 0;

            Debug_Display_StatInfo(sDebugText_IVs, gTasks[taskId].tIterator, gTasks[taskId].tInput, gTasks[taskId].tDigit, gTasks[taskId].tSubWindowId, MAX_PER_STAT_IVS);
            gTasks[taskId].func = DebugAction_Give_Pokemon_SelectIVs;
        }
        else
        {
            gTasks[taskId].tInput = 0;
            gTasks[taskId].tDigit = 0;
            gTasks[taskId].tIterator = 0;

            Debug_Display_StatInfo(sDebugText_EVs, gTasks[taskId].tIterator, gTasks[taskId].tInput, gTasks[taskId].tDigit, gTasks[taskId].tSubWindowId, MAX_PER_STAT_EVS);
            gTasks[taskId].func = DebugAction_Give_Pokemon_SelectEVs;
        }
    }
    else if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        Free(sDebugMonData);
        DebugAction_DestroyExtraWindow(taskId);
    }
}

static u32 GetDebugPokemonTotalEV(void)
{
    u32 totalEVs = 0;
    for (u32 i = 0; i < NUM_STATS; i++)
        totalEVs += sDebugMonData->monEVs[i];
    return totalEVs;
}

static void Debug_Display_MoveInfo(u32 moveId, u32 iteration, u32 digit, u8 windowId)
{
    // Doesn't expand placeholdes so a 4th dynamic value can be shown.
    u8 *end = StringCopy(gStringVar1, GetMoveName(moveId));
    WrapFontIdToFit(gStringVar1, end, DEBUG_MENU_FONT, WindowWidthPx(windowId));
    StringCopyPadded(gStringVar1, gStringVar1, CHAR_SPACE, 15);
    StringCopy(gStringVar4, COMPOUND_STRING("Move "));
    ConvertIntToDecimalStringN(gStringVar3, iteration, STR_CONV_MODE_LEADING_ZEROS, 1);
    StringAppend(gStringVar4, gStringVar3);
    StringAppend(gStringVar4, COMPOUND_STRING(": "));
    ConvertIntToDecimalStringN(gStringVar3, moveId, STR_CONV_MODE_LEADING_ZEROS, 3);
    StringAppend(gStringVar4, gStringVar3);
    StringAppend(gStringVar4, COMPOUND_STRING("{CLEAR_TO 90}\n"));
    StringAppend(gStringVar4, gStringVar1);
    StringAppend(gStringVar4, COMPOUND_STRING("{CLEAR_TO 90}\n{CLEAR_TO 90}\n"));
    StringAppend(gStringVar4, gText_DigitIndicator[digit]);
    StringAppend(gStringVar4, COMPOUND_STRING("{CLEAR_TO 90}"));
    AddTextPrinterParameterized(windowId, DEBUG_MENU_FONT, gStringVar4, 0, 0, 0, NULL);
}

static void DebugAction_Give_Pokemon_SelectEVs(u8 taskId)
{
    u16 totalEV = GetDebugPokemonTotalEV();

    if (JOY_NEW(DPAD_ANY))
    {
        PlaySE(SE_SELECT);
        Debug_HandleInput_Numeric(taskId, 0, MAX_PER_STAT_EVS, 4);
        Debug_Display_StatInfo(sDebugText_EVs, gTasks[taskId].tIterator, gTasks[taskId].tInput, gTasks[taskId].tDigit, gTasks[taskId].tSubWindowId, MAX_PER_STAT_EVS);
    }

    //If A or B button
    if (JOY_NEW(A_BUTTON))
    {
        // Set EVs for stat
        sDebugMonData->monEVs[gTasks[taskId].tIterator] = gTasks[taskId].tInput;

        //Check if all EVs set
        if (gTasks[taskId].tIterator != NUM_STATS - 1)
        {
            gTasks[taskId].tIterator++;
            gTasks[taskId].tInput = 0;
            gTasks[taskId].tDigit = 0;
            Debug_Display_StatInfo(sDebugText_EVs, gTasks[taskId].tIterator, gTasks[taskId].tInput, gTasks[taskId].tDigit, gTasks[taskId].tSubWindowId, MAX_PER_STAT_EVS);
            gTasks[taskId].func = DebugAction_Give_Pokemon_SelectEVs;
        }
        else
        {
            gTasks[taskId].tInput = 0;
            gTasks[taskId].tDigit = 0;
            gTasks[taskId].tIterator = 0;

            if (totalEV > MAX_TOTAL_EVS)
            {
                for (u32 i = 0; i < NUM_STATS; i++)
                {
                    sDebugMonData->monEVs[i] = 0;
                }

                PlaySE(SE_FAILURE);
                Debug_Display_StatInfo(sDebugText_EVs, gTasks[taskId].tIterator, gTasks[taskId].tInput, gTasks[taskId].tDigit, gTasks[taskId].tSubWindowId, MAX_PER_STAT_EVS);
                gTasks[taskId].func = DebugAction_Give_Pokemon_SelectEVs;
            }
            else
            {
                Debug_Display_MoveInfo(gTasks[taskId].tInput, gTasks[taskId].tIterator, gTasks[taskId].tDigit, gTasks[taskId].tSubWindowId);
                gTasks[taskId].func = DebugAction_Give_Pokemon_Move;
            }
        }
    }
    else if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        Free(sDebugMonData);
        DebugAction_DestroyExtraWindow(taskId);
    }
}

static void DebugAction_Give_Pokemon_Move(u8 taskId)
{
    if (JOY_NEW(DPAD_ANY))
    {
        PlaySE(SE_SELECT);
        Debug_HandleInput_Numeric(taskId, 0, MOVES_COUNT - 1, 4);

        Debug_Display_MoveInfo(gTasks[taskId].tInput, gTasks[taskId].tIterator, gTasks[taskId].tDigit, gTasks[taskId].tSubWindowId);
    }

    if (JOY_NEW(A_BUTTON))
    {
        // Set current value
        sDebugMonData->monMoves[gTasks[taskId].tIterator] = gTasks[taskId].tInput;

        // If MOVE_NONE selected, stop asking for additional moves
        if (gTasks[taskId].tInput == MOVE_NONE)
            gTasks[taskId].tIterator = MAX_MON_MOVES;

        //If NOT last move or selected MOVE_NONE ask for next move, else make mon
        if (gTasks[taskId].tIterator < MAX_MON_MOVES - 1)
        {
            gTasks[taskId].tIterator++;
            gTasks[taskId].tInput = 0;
            gTasks[taskId].tDigit = 0;

            Debug_Display_MoveInfo(gTasks[taskId].tInput, gTasks[taskId].tIterator, gTasks[taskId].tDigit, gTasks[taskId].tSubWindowId);
            gTasks[taskId].func = DebugAction_Give_Pokemon_Move;
        }
        else
        {
            gTasks[taskId].tInput = 0;
            gTasks[taskId].tDigit = 0;

            PlaySE(MUS_LEVEL_UP);
            gTasks[taskId].func = DebugAction_Give_Pokemon_ComplexCreateMon;
        }
    }
    else if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        Free(sDebugMonData);
        DebugAction_DestroyExtraWindow(taskId);
    }
}

static void DebugAction_Give_Pokemon_ComplexCreateMon(u8 taskId) //https://github.com/ghoulslash/pokeemerald/tree/custom-givemon
{
    enum NationalDexOrder nationalDexNum;
    int sentToPc;
    struct Pokemon mon;
    u8 i;
    u16 moves[MAX_MON_MOVES];
    u8 IVs[NUM_STATS];
    u8 iv_val;
    u8 EVs[NUM_STATS];
    u8 ev_val;
    u16 species     = sDebugMonData->species;
    u8 level        = sDebugMonData->level;
    bool8 isShiny   = sDebugMonData->isShiny;
    u8 nature       = sDebugMonData->nature;
    u8 abilityNum   = sDebugMonData->abilityNum;
    u32 teraType    = sDebugMonData->teraType;
    u32 dmaxLevel   = sDebugMonData->dynamaxLevel;
    u32 gmaxFactor  = sDebugMonData->gmaxFactor;
    for (u32 i = 0; i < MAX_MON_MOVES; i++)
    {
        moves[i] = sDebugMonData->monMoves[i];
    }
    for (u32 i = 0; i < NUM_STATS; i++)
    {
        EVs[i] = sDebugMonData->monEVs[i];
        IVs[i] = sDebugMonData->monIVs[i];
    }

    //Nature
    if (nature == NUM_NATURES || nature == 0xFF)
        nature = Random() % NUM_NATURES;
    CreateMonWithNature(&mon, species, level, USE_RANDOM_IVS, nature);

    //Shininess
    SetMonData(&mon, MON_DATA_IS_SHINY, &isShiny);

    // Gigantamax factor
    SetMonData(&mon, MON_DATA_GIGANTAMAX_FACTOR, &gmaxFactor);

    // Dynamax Level
    SetMonData(&mon, MON_DATA_DYNAMAX_LEVEL, &dmaxLevel);

    // tera type
    if (teraType == TYPE_NONE || teraType == TYPE_MYSTERY || teraType >= NUMBER_OF_MON_TYPES)
        teraType = GetTeraTypeFromPersonality(&mon);
    SetMonData(&mon, MON_DATA_TERA_TYPE, &teraType);

    //IVs
    for (i = 0; i < NUM_STATS; i++)
    {
        iv_val = IVs[i];
        if (iv_val != USE_RANDOM_IVS && iv_val != 0xFF)
            SetMonData(&mon, MON_DATA_HP_IV + i, &iv_val);
    }

    //EVs
    for (i = 0; i < NUM_STATS; i++)
    {
        ev_val = EVs[i];
        if (ev_val)
            SetMonData(&mon, MON_DATA_HP_EV + i, &ev_val);
    }

    //Moves
    for (i = 0; i < MAX_MON_MOVES; i++)
    {
        // Non-default moveset chosen. Reset moves before setting the chosen moves.
        if (moves[0] != MOVE_NONE)
            SetMonMoveSlot(&mon, MOVE_NONE, i);

        if (moves[i] == MOVE_NONE || moves[i] >= MOVES_COUNT)
            continue;

        SetMonMoveSlot(&mon, moves[i], i);
    }

    //Ability
    if (abilityNum == 0xFF || GetAbilityBySpecies(species, abilityNum) == ABILITY_NONE)
    {
        do {
            abilityNum = Random() % NUM_ABILITY_SLOTS;  // includes hidden abilities
        } while (GetAbilityBySpecies(species, abilityNum) == ABILITY_NONE);
    }

    SetMonData(&mon, MON_DATA_ABILITY_NUM, &abilityNum);

    //Update mon stats before giving it to the player
    CalculateMonStats(&mon);

    // give player the mon
    SetMonData(&mon, MON_DATA_OT_NAME, gSaveBlock2Ptr->playerName);
    SetMonData(&mon, MON_DATA_OT_GENDER, &gSaveBlock2Ptr->playerGender);
    for (i = 0; i < PARTY_SIZE; i++)
    {
        if (GetMonData(&gPlayerParty[i], MON_DATA_SPECIES, NULL) == SPECIES_NONE)
            break;
    }

    if (i >= PARTY_SIZE)
    {
        sentToPc = CopyMonToPC(&mon);
    }
    else
    {
        sentToPc = MON_GIVEN_TO_PARTY;
        CopyMon(&gPlayerParty[i], &mon, sizeof(mon));
        gPlayerPartyCount = i + 1;
    }

    //Pokedex entry
    nationalDexNum = SpeciesToNationalPokedexNum(species);
    switch(sentToPc)
    {
    case MON_GIVEN_TO_PARTY:
    case MON_GIVEN_TO_PC:
        GetSetPokedexFlag(nationalDexNum, FLAG_SET_SEEN);
        GetSetPokedexFlag(nationalDexNum, FLAG_SET_CAUGHT);
        break;
    case MON_CANT_GIVE:
        break;
    }

    // Set flag for user convenience
    FlagSet(FLAG_SYS_POKEMON_GET);

    Free(sDebugMonData);
    DebugAction_DestroyExtraWindow(taskId); //return sentToPc;
}

#undef tIsComplex
#undef tSpriteId
#undef tIterator

//Decoration
#define tSpriteId  data[6]

static void Debug_Display_DecorationInfo(u32 itemId, u32 digit, u8 windowId)
{
    StringCopy(gStringVar2, gText_DigitIndicator[digit]);
    u8* end = StringCopy(gStringVar1, gDecorations[itemId].name);
    WrapFontIdToFit(gStringVar1, end, DEBUG_MENU_FONT, WindowWidthPx(windowId));
    StringCopyPadded(gStringVar1, gStringVar1, CHAR_SPACE, 15);
    ConvertIntToDecimalStringN(gStringVar3, itemId, STR_CONV_MODE_LEADING_ZEROS, DEBUG_NUMBER_DIGITS_ITEMS);
    StringExpandPlaceholders(gStringVar4, COMPOUND_STRING("Decor ID: {STR_VAR_3}\n{STR_VAR_1}{CLEAR_TO 90}\n\n{STR_VAR_2}"));
    AddTextPrinterParameterized(windowId, DEBUG_MENU_FONT, gStringVar4, 0, 0, 0, NULL);
}

static void DebugAction_Give_Decoration(u8 taskId)
{
    u8 windowId;

    ClearStdWindowAndFrame(gTasks[taskId].tWindowId, TRUE);
    RemoveWindow(gTasks[taskId].tWindowId);

    HideMapNamePopUpWindow();
    LoadMessageBoxAndBorderGfx();
    windowId = AddWindow(&sDebugMenuWindowTemplateExtra);
    DrawStdWindowFrame(windowId, FALSE);

    CopyWindowToVram(windowId, COPYWIN_FULL);

    // Display initial decoration
    Debug_Display_DecorationInfo(1, 0, windowId);

    gTasks[taskId].func = DebugAction_Give_Decoration_SelectId;
    gTasks[taskId].tSubWindowId = windowId;
    gTasks[taskId].tInput = 1;
    gTasks[taskId].tDigit = 0;
    gTasks[taskId].tSpriteId = AddDecorationIconObject(gTasks[taskId].tInput, DEBUG_NUMBER_ICON_X+8, DEBUG_NUMBER_ICON_Y+10, 0, ITEM_TAG, ITEM_TAG);
}

static void DestroyDecorationIcon(u8 taskId)
{
    FreeSpriteTilesByTag(ITEM_TAG);
    FreeSpritePaletteByTag(ITEM_TAG);
    FreeSpriteOamMatrix(&gSprites[gTasks[taskId].tSpriteId]);
    DestroySprite(&gSprites[gTasks[taskId].tSpriteId]);
}

static void DebugAction_Give_Decoration_SelectId(u8 taskId)
{
    if (JOY_NEW(DPAD_ANY))
    {
        PlaySE(SE_SELECT);
        Debug_HandleInput_Numeric(taskId, 1, NUM_DECORATIONS, DEBUG_NUMBER_DIGITS_ITEMS);
        Debug_Display_DecorationInfo(gTasks[taskId].tInput, gTasks[taskId].tDigit, gTasks[taskId].tSubWindowId);
        DestroyDecorationIcon(taskId);
        gTasks[taskId].tSpriteId = AddDecorationIconObject(gTasks[taskId].tInput, DEBUG_NUMBER_ICON_X+8, DEBUG_NUMBER_ICON_Y+10, 0, ITEM_TAG, ITEM_TAG);
    }

    if (JOY_NEW(A_BUTTON))
    {
        DestroyItemIcon(taskId);

        PlaySE(MUS_LEVEL_UP);
        DecorationAdd(gTasks[taskId].tInput);
        DebugAction_DestroyExtraWindow(taskId);
    }
    else if (JOY_NEW(B_BUTTON))
    {
        DestroyDecorationIcon(taskId);

        PlaySE(SE_SELECT);
        DebugAction_DestroyExtraWindow(taskId);
    }
}

#undef tSpriteId

static void DebugAction_Give_MaxMoney(u8 taskId)
{
    SetMoney(&gSaveBlock1Ptr->money, MAX_MONEY);
}

static void DebugAction_Give_MaxCoins(u8 taskId)
{
    SetCoins(MAX_COINS);
}

static void DebugAction_Give_MaxBattlePoints(u8 taskId)
{
    gSaveBlock2Ptr->frontier.battlePoints = MAX_BATTLE_FRONTIER_POINTS;
}

static void DebugAction_Give_DayCareEgg(u8 taskId)
{
    s32 emptySlot = Daycare_FindEmptySpot(&gSaveBlock1Ptr->daycare);
    if (emptySlot == 0) // no daycare mons
        Debug_DestroyMenu_Full_Script(taskId, DebugScript_ZeroDaycareMons);
    else if (emptySlot == 1) // 1 daycare mon
        Debug_DestroyMenu_Full_Script(taskId, DebugScript_OneDaycareMons);
    else if (GetDaycareCompatibilityScore(&gSaveBlock1Ptr->daycare) == PARENTS_INCOMPATIBLE) // not compatible parents
        Debug_DestroyMenu_Full_Script(taskId, DebugScript_DaycareMonsNotCompatible);
    else // 2 pokemon which can have a pokemon baby together
        TriggerPendingDaycareEgg();
}

// *******************************
// Actions TimeMenu

static void DebugAction_TimeMenu_ChangeTimeOfDay(u8 taskId)
{
    u32 input = ListMenu_ProcessInput(gTasks[taskId].tMenuTaskId);

    DebugAction_DestroyExtraWindow(taskId);
    switch (input)
    {
        case TIME_MORNING:
            FakeRtc_ForwardTimeTo(MORNING_HOUR_BEGIN, 0, 0);
            break;
        case TIME_DAY:
            FakeRtc_ForwardTimeTo(DAY_HOUR_BEGIN, 0, 0);
            break;
        case TIME_EVENING:
            FakeRtc_ForwardTimeTo(EVENING_HOUR_BEGIN, 0, 0);
            break;
        case TIME_NIGHT:
            FakeRtc_ForwardTimeTo(NIGHT_HOUR_BEGIN, 0, 0);
            break;
    }
    Debug_DestroyMenu_Full(taskId);
    SetMainCallback2(CB2_LoadMap);
}

static void DebugAction_TimeMenu_ChangeWeekdays(u8 taskId)
{
    u32 input = ListMenu_ProcessInput(gTasks[taskId].tMenuTaskId);
    struct SiiRtcInfo *rtc = FakeRtc_GetCurrentTime();
    u32 daysToAdd = 0;

    DebugAction_DestroyExtraWindow(taskId);
    daysToAdd = ((input - rtc->dayOfWeek) + WEEKDAY_COUNT) % WEEKDAY_COUNT;
    FakeRtc_AdvanceTimeBy(daysToAdd, 0, 0, 0);
    Debug_DestroyMenu_Full(taskId);
    SetMainCallback2(CB2_LoadMap);
}

// *******************************
// Actions PCBag

static void DebugAction_PCBag_Fill_PCBoxes_Fast(u8 taskId) //Credit: Sierraffinity
{
    int boxId, boxPosition;
    u32 personality;
    struct BoxPokemon boxMon;
    u16 species = SPECIES_BULBASAUR;
    u8 speciesName[POKEMON_NAME_LENGTH + 1];

    personality = Random32();

    CreateBoxMon(&boxMon, species, 100, USE_RANDOM_IVS, FALSE, personality, OT_ID_PLAYER_ID, 0);

    for (boxId = 0; boxId < TOTAL_BOXES_COUNT; boxId++)
    {
        for (boxPosition = 0; boxPosition < IN_BOX_COUNT; boxPosition++, species++)
        {
            if (!GetBoxMonData(&gPokemonStoragePtr->boxes[boxId][boxPosition], MON_DATA_SANITY_HAS_SPECIES))
            {
                StringCopy(speciesName, GetSpeciesName(species));
                SetBoxMonData(&boxMon, MON_DATA_NICKNAME, &speciesName);
                SetBoxMonData(&boxMon, MON_DATA_SPECIES, &species);
                GiveBoxMonInitialMoveset(&boxMon);
                gPokemonStoragePtr->boxes[boxId][boxPosition] = boxMon;
            }
        }
    }

    // Set flag for user convenience
    FlagSet(FLAG_SYS_POKEMON_GET);
    Debug_DestroyMenu_Full(taskId);
    ScriptContext_Enable();
}

static void DebugAction_PCBag_Fill_PCBoxes_Slow(u8 taskId)
{
    int boxId, boxPosition;
    struct BoxPokemon boxMon;
    u32 species = SPECIES_BULBASAUR;
    bool8 spaceAvailable = FALSE;

    for (boxId = 0; boxId < TOTAL_BOXES_COUNT; boxId++)
    {
        for (boxPosition = 0; boxPosition < IN_BOX_COUNT; boxPosition++)
        {
            if (!GetBoxMonData(&gPokemonStoragePtr->boxes[boxId][boxPosition], MON_DATA_SANITY_HAS_SPECIES))
            {
                if (!spaceAvailable)
                    PlayBGM(MUS_RG_MYSTERY_GIFT);
                CreateBoxMon(&boxMon, species, 100, USE_RANDOM_IVS, FALSE, 0, OT_ID_PLAYER_ID, 0);
                gPokemonStoragePtr->boxes[boxId][boxPosition] = boxMon;
                species = (species < NUM_SPECIES - 1) ? species + 1 : 1;
                spaceAvailable = TRUE;
            }
        }
    }

    // Set flag for user convenience
    FlagSet(FLAG_SYS_POKEMON_GET);
    if (spaceAvailable)
        PlayBGM(GetCurrentMapMusic());

    Debug_DestroyMenu_Full_Script(taskId, Debug_BoxFilledMessage);
}

static void DebugAction_PCBag_Fill_PCItemStorage(u8 taskId)
{
    u16 itemId;

    for (itemId = 1; itemId < ITEMS_COUNT; itemId++)
    {
        if (!CheckPCHasItem(itemId, MAX_PC_ITEM_CAPACITY))
            AddPCItem(itemId, MAX_PC_ITEM_CAPACITY);
    }
}

static void DebugAction_PCBag_Fill_PocketItems(u8 taskId)
{
    u16 itemId;

    for (itemId = 1; itemId < ITEMS_COUNT; itemId++)
    {
        if (GetItemPocket(itemId) == POCKET_ITEMS && CheckBagHasSpace(itemId, MAX_BAG_ITEM_CAPACITY))
            AddBagItem(itemId, MAX_BAG_ITEM_CAPACITY);
    }
}

static void DebugAction_PCBag_Fill_PocketPokeBalls(u8 taskId)
{
    for (enum PokeBall ballId = BALL_STRANGE; ballId < POKEBALL_COUNT; ballId++)
    {
        if (CheckBagHasSpace(ballId, MAX_BAG_ITEM_CAPACITY))
            AddBagItem(gBallItemIds[ballId], MAX_BAG_ITEM_CAPACITY);
    }
}

static void DebugAction_PCBag_Fill_PocketTMHM(u8 taskId)
{
    u16 index, itemId;

    for (index = 0; index < NUM_ALL_MACHINES; index++)
    {
        itemId = GetTMHMItemId(index + 1);
        if (CheckBagHasSpace(itemId, 1) && ItemIdToBattleMoveId(itemId) != MOVE_NONE)
            AddBagItem(itemId, 1);
    }
}

static void DebugAction_PCBag_Fill_PocketBerries(u8 taskId)
{
    u16 itemId;

    for (itemId = FIRST_BERRY_INDEX; itemId < LAST_BERRY_INDEX; itemId++)
    {
        if (CheckBagHasSpace(itemId, MAX_BAG_ITEM_CAPACITY))
            AddBagItem(itemId, MAX_BAG_ITEM_CAPACITY);
    }
}

static void DebugAction_PCBag_Fill_PocketKeyItems(u8 taskId)
{
    u16 itemId;

    for (itemId = 1; itemId < ITEMS_COUNT; itemId++)
    {
        if (GetItemPocket(itemId) == POCKET_KEY_ITEMS && CheckBagHasSpace(itemId, 1))
            AddBagItem(itemId, 1);
    }
}

static void DebugAction_PCBag_ClearBag(u8 taskId)
{
    PlaySE(MUS_LEVEL_UP);
    ClearBag();
}

static void DebugAction_PCBag_ClearBoxes(u8 taskId)
{
    ResetPokemonStorageSystem();
    Debug_DestroyMenu_Full(taskId);
    ScriptContext_Enable();
}

// *******************************
// Actions Sound
static const u8 *const sBGMNames[END_MUS - START_MUS + 1];
static const u8 *const sSENames[END_SE + 1];

#define tCurrentSong  data[5]

static void DebugAction_Sound_SE(u8 taskId)
{
    u8 windowId;

    ClearStdWindowAndFrame(gTasks[taskId].tWindowId, TRUE);
    RemoveWindow(gTasks[taskId].tWindowId);

    HideMapNamePopUpWindow();
    LoadMessageBoxAndBorderGfx();
    windowId = AddWindow(&sDebugMenuWindowTemplateSound);
    DrawStdWindowFrame(windowId, FALSE);

    CopyWindowToVram(windowId, COPYWIN_FULL);

    // Display initial sound effect
    StringCopy(gStringVar2, gText_DigitIndicator[0]);
    ConvertIntToDecimalStringN(gStringVar3, 1, STR_CONV_MODE_LEADING_ZEROS, DEBUG_NUMBER_DIGITS_ITEMS);
    StringCopyPadded(gStringVar1, sSENames[0], CHAR_SPACE, 35);
    StringExpandPlaceholders(gStringVar4, sDebugText_Sound_SFX_ID);
    AddTextPrinterParameterized(windowId, DEBUG_MENU_FONT, gStringVar4, 0, 0, 0, NULL);

    StopMapMusic(); //Stop map music to better hear sounds

    gTasks[taskId].func = DebugAction_Sound_SE_SelectId;
    gTasks[taskId].tSubWindowId = windowId;
    gTasks[taskId].tInput = 1;
    gTasks[taskId].tDigit = 0;
    gTasks[taskId].tCurrentSong = gTasks[taskId].tInput;
}

static void DebugAction_Sound_SE_SelectId(u8 taskId)
{
    if (JOY_NEW(DPAD_ANY))
    {
        const u8 *seName;
        Debug_HandleInput_Numeric(taskId, 1, END_SE, DEBUG_NUMBER_DIGITS_ITEMS);

        StringCopy(gStringVar2, gText_DigitIndicator[gTasks[taskId].tDigit]);
        seName = sSENames[gTasks[taskId].tInput - 1];
        if (seName == NULL)
            seName = sDebugText_Dashes;
        StringCopyPadded(gStringVar1, seName, CHAR_SPACE, 35);
        ConvertIntToDecimalStringN(gStringVar3, gTasks[taskId].tInput, STR_CONV_MODE_LEADING_ZEROS, DEBUG_NUMBER_DIGITS_ITEMS);
        StringExpandPlaceholders(gStringVar4, sDebugText_Sound_SFX_ID);
        AddTextPrinterParameterized(gTasks[taskId].tSubWindowId, DEBUG_MENU_FONT, gStringVar4, 0, 0, 0, NULL);
    }

    if (JOY_NEW(A_BUTTON))
    {
        m4aSongNumStop(gTasks[taskId].tCurrentSong);
        gTasks[taskId].tCurrentSong = gTasks[taskId].tInput;
        m4aSongNumStart(gTasks[taskId].tInput);
    }
    else if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        m4aSongNumStop(gTasks[taskId].tCurrentSong);
        DebugAction_DestroyExtraWindow(taskId);
    }
    else if (JOY_NEW(START_BUTTON))
    {
        m4aSongNumStop(gTasks[taskId].tCurrentSong);
    }
}

static void DebugAction_Sound_MUS(u8 taskId)
{
    u8 windowId;

    ClearStdWindowAndFrame(gTasks[taskId].tWindowId, TRUE);
    RemoveWindow(gTasks[taskId].tWindowId);

    HideMapNamePopUpWindow();
    LoadMessageBoxAndBorderGfx();
    windowId = AddWindow(&sDebugMenuWindowTemplateSound);
    DrawStdWindowFrame(windowId, FALSE);

    CopyWindowToVram(windowId, COPYWIN_FULL);

    // Display initial song
    StringCopy(gStringVar2, gText_DigitIndicator[0]);
    ConvertIntToDecimalStringN(gStringVar3, START_MUS, STR_CONV_MODE_LEADING_ZEROS, DEBUG_NUMBER_DIGITS_ITEMS);
    StringCopyPadded(gStringVar1, sBGMNames[0], CHAR_SPACE, 35);
    StringExpandPlaceholders(gStringVar4, sDebugText_Sound_Music_ID);
    AddTextPrinterParameterized(windowId, DEBUG_MENU_FONT, gStringVar4, 0, 0, 0, NULL);

    StopMapMusic(); //Stop map music to better hear new music

    gTasks[taskId].func = DebugAction_Sound_MUS_SelectId;
    gTasks[taskId].tSubWindowId = windowId;
    gTasks[taskId].tInput = START_MUS;
    gTasks[taskId].tDigit = 0;
    gTasks[taskId].tCurrentSong = gTasks[taskId].tInput;
}

static void DebugAction_Sound_MUS_SelectId(u8 taskId)
{
    if (JOY_NEW(DPAD_ANY))
    {
        const u8 *bgmName;
        Debug_HandleInput_Numeric(taskId, START_MUS, END_MUS, DEBUG_NUMBER_DIGITS_ITEMS);

        StringCopy(gStringVar2, gText_DigitIndicator[gTasks[taskId].tDigit]);
        bgmName = sBGMNames[gTasks[taskId].tInput - START_MUS];
        if (bgmName == NULL)
            bgmName = sDebugText_Dashes;
        StringCopyPadded(gStringVar1, bgmName, CHAR_SPACE, 35);
        ConvertIntToDecimalStringN(gStringVar3, gTasks[taskId].tInput, STR_CONV_MODE_LEADING_ZEROS, DEBUG_NUMBER_DIGITS_ITEMS);
        StringExpandPlaceholders(gStringVar4, sDebugText_Sound_Music_ID);
        AddTextPrinterParameterized(gTasks[taskId].tSubWindowId, DEBUG_MENU_FONT, gStringVar4, 0, 0, 0, NULL);
    }

    if (JOY_NEW(A_BUTTON))
    {
        m4aSongNumStop(gTasks[taskId].tCurrentSong);
        gTasks[taskId].tCurrentSong = gTasks[taskId].tInput;
        m4aSongNumStart(gTasks[taskId].tInput);
    }
    else if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        // m4aSongNumStop(gTasks[taskId].tCurrentSong);   //Uncomment if music should stop after leaving menu
        DebugAction_DestroyExtraWindow(taskId);
    }
    else if (JOY_NEW(START_BUTTON))
    {
        m4aSongNumStop(gTasks[taskId].tCurrentSong);
    }
}

static const u32 gDebugFollowerNPCGraphics[] =
{
    OBJ_EVENT_GFX_RIVAL_BRENDAN_NORMAL,
    OBJ_EVENT_GFX_RIVAL_MAY_NORMAL,
    OBJ_EVENT_GFX_STEVEN,
    OBJ_EVENT_GFX_WALLY,
    OBJ_EVENT_GFX_RED,
    OBJ_EVENT_GFX_LEAF,
};

static void DebugAction_CreateFollowerNPC(u8 taskId)
{
    u32 input = ListMenu_ProcessInput(gTasks[taskId].tMenuTaskId);
    u32 gfx = gDebugFollowerNPCGraphics[input];

    Debug_DestroyMenu_Full(taskId);
    LockPlayerFieldControls();
    DestroyFollowerNPC();
    SetFollowerNPCData(FNPC_DATA_BATTLE_PARTNER, PARTNER_STEVEN);
    CreateFollowerNPC(gfx, FNPC_ALL, Debug_Follower_NPC_Event_Script);
    UnlockPlayerFieldControls();
}

static void DebugAction_DestroyFollowerNPC(u8 taskId)
{
    if (FNPC_ENABLE_NPC_FOLLOWERS)
    {
        Debug_DestroyMenu_Full(taskId);
        LockPlayerFieldControls();
        DestroyFollowerNPC();
        UnlockPlayerFieldControls();
    }
    else
    {
        Debug_DestroyMenu_Full_Script(taskId, Debug_Follower_NPC_Not_Enabled);
    }
}

#undef tCurrentSong

#undef tMenuTaskId
#undef tWindowId
#undef tSubWindowId
#undef tInput
#undef tDigit

#define SOUND_LIST_BGM \
    X(MUS_LITTLEROOT_TEST             , "MUS-LITTLEROOT-TEST"             ) \
    X(MUS_GSC_ROUTE38                 , "MUS-GSC-ROUTE38"                 ) \
    X(MUS_CAUGHT                      , "MUS-CAUGHT"                      ) \
    X(MUS_VICTORY_WILD                , "MUS-VICTORY-WILD"                ) \
    X(MUS_VICTORY_GYM_LEADER          , "MUS-VICTORY-GYM-LEADER"          ) \
    X(MUS_VICTORY_LEAGUE              , "MUS-VICTORY-LEAGUE"              ) \
    X(MUS_C_COMM_CENTER               , "MUS-C-COMM-CENTER"               ) \
    X(MUS_GSC_PEWTER                  , "MUS-GSC-PEWTER"                  ) \
    X(MUS_C_VS_LEGEND_BEAST           , "MUS-C-VS-LEGEND-BEAST"           ) \
    X(MUS_ROUTE101                    , "MUS-ROUTE101"                    ) \
    X(MUS_ROUTE110                    , "MUS-ROUTE110"                    ) \
    X(MUS_ROUTE120                    , "MUS-ROUTE120"                    ) \
    X(MUS_PETALBURG                   , "MUS-PETALBURG"                   ) \
    X(MUS_OLDALE                      , "MUS-OLDALE"                      ) \
    X(MUS_GYM                         , "MUS-GYM"                         ) \
    X(MUS_SURF                        , "MUS-SURF"                        ) \
    X(MUS_PETALBURG_WOODS             , "MUS-PETALBURG-WOODS"             ) \
    X(MUS_LEVEL_UP                    , "MUS-LEVEL-UP"                    ) \
    X(MUS_HEAL                        , "MUS-HEAL"                        ) \
    X(MUS_OBTAIN_BADGE                , "MUS-OBTAIN-BADGE"                ) \
    X(MUS_OBTAIN_ITEM                 , "MUS-OBTAIN-ITEM"                 ) \
    X(MUS_EVOLVED                     , "MUS-EVOLVED"                     ) \
    X(MUS_OBTAIN_TMHM                 , "MUS-OBTAIN-TMHM"                 ) \
    X(MUS_LILYCOVE_MUSEUM             , "MUS-LILYCOVE-MUSEUM"             ) \
    X(MUS_ROUTE122                    , "MUS-ROUTE122"                    ) \
    X(MUS_OCEANIC_MUSEUM              , "MUS-OCEANIC-MUSEUM"              ) \
    X(MUS_EVOLUTION_INTRO             , "MUS-EVOLUTION-INTRO"             ) \
    X(MUS_EVOLUTION                   , "MUS-EVOLUTION"                   ) \
    X(MUS_MOVE_DELETED                , "MUS-MOVE-DELETED"                ) \
    X(MUS_ENCOUNTER_GIRL              , "MUS-ENCOUNTER-GIRL"              ) \
    X(MUS_ENCOUNTER_MALE              , "MUS-ENCOUNTER-MALE"              ) \
    X(MUS_ABANDONED_SHIP              , "MUS-ABANDONED-SHIP"              ) \
    X(MUS_FORTREE                     , "MUS-FORTREE"                     ) \
    X(MUS_BIRCH_LAB                   , "MUS-BIRCH-LAB"                   ) \
    X(MUS_B_TOWER_RS                  , "MUS-B-TOWER-RS"                  ) \
    X(MUS_ENCOUNTER_SWIMMER           , "MUS-ENCOUNTER-SWIMMER"           ) \
    X(MUS_CAVE_OF_ORIGIN              , "MUS-CAVE-OF-ORIGIN"              ) \
    X(MUS_OBTAIN_BERRY                , "MUS-OBTAIN-BERRY"                ) \
    X(MUS_AWAKEN_LEGEND               , "MUS-AWAKEN-LEGEND"               ) \
    X(MUS_SLOTS_JACKPOT               , "MUS-SLOTS-JACKPOT"               ) \
    X(MUS_SLOTS_WIN                   , "MUS-SLOTS-WIN"                   ) \
    X(MUS_TOO_BAD                     , "MUS-TOO-BAD"                     ) \
    X(MUS_ROULETTE                    , "MUS-ROULETTE"                    ) \
    X(MUS_LINK_CONTEST_P1             , "MUS-LINK-CONTEST-P1"             ) \
    X(MUS_LINK_CONTEST_P2             , "MUS-LINK-CONTEST-P2"             ) \
    X(MUS_LINK_CONTEST_P3             , "MUS-LINK-CONTEST-P3"             ) \
    X(MUS_LINK_CONTEST_P4             , "MUS-LINK-CONTEST-P4"             ) \
    X(MUS_ENCOUNTER_RICH              , "MUS-ENCOUNTER-RICH"              ) \
    X(MUS_VERDANTURF                  , "MUS-VERDANTURF"                  ) \
    X(MUS_RUSTBORO                    , "MUS-RUSTBORO"                    ) \
    X(MUS_POKE_CENTER                 , "MUS-POKE-CENTER"                 ) \
    X(MUS_ROUTE104                    , "MUS-ROUTE104"                    ) \
    X(MUS_ROUTE119                    , "MUS-ROUTE119"                    ) \
    X(MUS_CYCLING                     , "MUS-CYCLING"                     ) \
    X(MUS_POKE_MART                   , "MUS-POKE-MART"                   ) \
    X(MUS_LITTLEROOT                  , "MUS-LITTLEROOT"                  ) \
    X(MUS_MT_CHIMNEY                  , "MUS-MT-CHIMNEY"                  ) \
    X(MUS_ENCOUNTER_FEMALE            , "MUS-ENCOUNTER-FEMALE"            ) \
    X(MUS_LILYCOVE                    , "MUS-LILYCOVE"                    ) \
    X(MUS_ROUTE111                    , "MUS-ROUTE111"                    ) \
    X(MUS_HELP                        , "MUS-HELP"                        ) \
    X(MUS_UNDERWATER                  , "MUS-UNDERWATER"                  ) \
    X(MUS_VICTORY_TRAINER             , "MUS-VICTORY-TRAINER"             ) \
    X(MUS_TITLE                       , "MUS-TITLE"                       ) \
    X(MUS_INTRO                       , "MUS-INTRO"                       ) \
    X(MUS_ENCOUNTER_MAY               , "MUS-ENCOUNTER-MAY"               ) \
    X(MUS_ENCOUNTER_INTENSE           , "MUS-ENCOUNTER-INTENSE"           ) \
    X(MUS_ENCOUNTER_COOL              , "MUS-ENCOUNTER-COOL"              ) \
    X(MUS_ROUTE113                    , "MUS-ROUTE113"                    ) \
    X(MUS_ENCOUNTER_AQUA              , "MUS-ENCOUNTER-AQUA"              ) \
    X(MUS_FOLLOW_ME                   , "MUS-FOLLOW-ME"                   ) \
    X(MUS_ENCOUNTER_BRENDAN           , "MUS-ENCOUNTER-BRENDAN"           ) \
    X(MUS_EVER_GRANDE                 , "MUS-EVER-GRANDE"                 ) \
    X(MUS_ENCOUNTER_SUSPICIOUS        , "MUS-ENCOUNTER-SUSPICIOUS"        ) \
    X(MUS_VICTORY_AQUA_MAGMA          , "MUS-VICTORY-AQUA-MAGMA"          ) \
    X(MUS_CABLE_CAR                   , "MUS-CABLE-CAR"                   ) \
    X(MUS_GAME_CORNER                 , "MUS-GAME-CORNER"                 ) \
    X(MUS_DEWFORD                     , "MUS-DEWFORD"                     ) \
    X(MUS_SAFARI_ZONE                 , "MUS-SAFARI-ZONE"                 ) \
    X(MUS_VICTORY_ROAD                , "MUS-VICTORY-ROAD"                ) \
    X(MUS_AQUA_MAGMA_HIDEOUT          , "MUS-AQUA-MAGMA-HIDEOUT"          ) \
    X(MUS_SAILING                     , "MUS-SAILING"                     ) \
    X(MUS_MT_PYRE                     , "MUS-MT-PYRE"                     ) \
    X(MUS_SLATEPORT                   , "MUS-SLATEPORT"                   ) \
    X(MUS_MT_PYRE_EXTERIOR            , "MUS-MT-PYRE-EXTERIOR"            ) \
    X(MUS_SCHOOL                      , "MUS-SCHOOL"                      ) \
    X(MUS_HALL_OF_FAME                , "MUS-HALL-OF-FAME"                ) \
    X(MUS_FALLARBOR                   , "MUS-FALLARBOR"                   ) \
    X(MUS_SEALED_CHAMBER              , "MUS-SEALED-CHAMBER"              ) \
    X(MUS_CONTEST_WINNER              , "MUS-CONTEST-WINNER"              ) \
    X(MUS_CONTEST                     , "MUS-CONTEST"                     ) \
    X(MUS_ENCOUNTER_MAGMA             , "MUS-ENCOUNTER-MAGMA"             ) \
    X(MUS_INTRO_BATTLE                , "MUS-INTRO-BATTLE"                ) \
    X(MUS_WEATHER_KYOGRE              , "MUS-WEATHER-KYOGRE"              ) \
    X(MUS_WEATHER_GROUDON             , "MUS-WEATHER-GROUDON"             ) \
    X(MUS_SOOTOPOLIS                  , "MUS-SOOTOPOLIS"                  ) \
    X(MUS_CONTEST_RESULTS             , "MUS-CONTEST-RESULTS"             ) \
    X(MUS_HALL_OF_FAME_ROOM           , "MUS-HALL-OF-FAME-ROOM"           ) \
    X(MUS_TRICK_HOUSE                 , "MUS-TRICK-HOUSE"                 ) \
    X(MUS_ENCOUNTER_TWINS             , "MUS-ENCOUNTER-TWINS"             ) \
    X(MUS_ENCOUNTER_ELITE_FOUR        , "MUS-ENCOUNTER-ELITE-FOUR"        ) \
    X(MUS_ENCOUNTER_HIKER             , "MUS-ENCOUNTER-HIKER"             ) \
    X(MUS_CONTEST_LOBBY               , "MUS-CONTEST-LOBBY"               ) \
    X(MUS_ENCOUNTER_INTERVIEWER       , "MUS-ENCOUNTER-INTERVIEWER"       ) \
    X(MUS_ENCOUNTER_CHAMPION          , "MUS-ENCOUNTER-CHAMPION"          ) \
    X(MUS_CREDITS                     , "MUS-CREDITS"                     ) \
    X(MUS_END                         , "MUS-END"                         ) \
    X(MUS_VS_WILD                     , "MUS-VS-WILD"                     ) \
    X(MUS_VS_AQUA_MAGMA               , "MUS-VS-AQUA-MAGMA"               ) \
    X(MUS_VS_TRAINER                  , "MUS-VS-TRAINER"                  ) \
    X(MUS_VS_GYM_LEADER               , "MUS-VS-GYM-LEADER"               ) \
    X(MUS_VS_CHAMPION                 , "MUS-VS-CHAMPION"                 ) \
    X(MUS_VS_REGI                     , "MUS-VS-REGI"                     ) \
    X(MUS_VS_KYOGRE_GROUDON           , "MUS-VS-KYOGRE-GROUDON"           ) \
    X(MUS_VS_RIVAL                    , "MUS-VS-RIVAL"                    ) \
    X(MUS_VS_ELITE_FOUR               , "MUS-VS-ELITE-FOUR"               ) \
    X(MUS_VS_AQUA_MAGMA_LEADER        , "MUS-VS-AQUA-MAGMA-LEADER"        ) \
    X(MUS_RG_FOLLOW_ME                , "MUS-RG-FOLLOW-ME"                ) \
    X(MUS_RG_GAME_CORNER              , "MUS-RG-GAME-CORNER"              ) \
    X(MUS_RG_ROCKET_HIDEOUT           , "MUS-RG-ROCKET-HIDEOUT"           ) \
    X(MUS_RG_GYM                      , "MUS-RG-GYM"                      ) \
    X(MUS_RG_JIGGLYPUFF               , "MUS-RG-JIGGLYPUFF"               ) \
    X(MUS_RG_INTRO_FIGHT              , "MUS-RG-INTRO-FIGHT"              ) \
    X(MUS_RG_TITLE                    , "MUS-RG-TITLE"                    ) \
    X(MUS_RG_CINNABAR                 , "MUS-RG-CINNABAR"                 ) \
    X(MUS_RG_LAVENDER                 , "MUS-RG-LAVENDER"                 ) \
    X(MUS_RG_HEAL                     , "MUS-RG-HEAL"                     ) \
    X(MUS_RG_CYCLING                  , "MUS-RG-CYCLING"                  ) \
    X(MUS_RG_ENCOUNTER_ROCKET         , "MUS-RG-ENCOUNTER-ROCKET"         ) \
    X(MUS_RG_ENCOUNTER_GIRL           , "MUS-RG-ENCOUNTER-GIRL"           ) \
    X(MUS_RG_ENCOUNTER_BOY            , "MUS-RG-ENCOUNTER-BOY"            ) \
    X(MUS_RG_HALL_OF_FAME             , "MUS-RG-HALL-OF-FAME"             ) \
    X(MUS_RG_VIRIDIAN_FOREST          , "MUS-RG-VIRIDIAN-FOREST"          ) \
    X(MUS_RG_MT_MOON                  , "MUS-RG-MT-MOON"                  ) \
    X(MUS_RG_POKE_MANSION             , "MUS-RG-POKE-MANSION"             ) \
    X(MUS_RG_CREDITS                  , "MUS-RG-CREDITS"                  ) \
    X(MUS_RG_ROUTE1                   , "MUS-RG-ROUTE1"                   ) \
    X(MUS_RG_ROUTE24                  , "MUS-RG-ROUTE24"                  ) \
    X(MUS_RG_ROUTE3                   , "MUS-RG-ROUTE3"                   ) \
    X(MUS_RG_ROUTE11                  , "MUS-RG-ROUTE11"                  ) \
    X(MUS_RG_VICTORY_ROAD             , "MUS-RG-VICTORY-ROAD"             ) \
    X(MUS_RG_VS_GYM_LEADER            , "MUS-RG-VS-GYM-LEADER"            ) \
    X(MUS_RG_VS_TRAINER               , "MUS-RG-VS-TRAINER"               ) \
    X(MUS_RG_VS_WILD                  , "MUS-RG-VS-WILD"                  ) \
    X(MUS_RG_VS_CHAMPION              , "MUS-RG-VS-CHAMPION"              ) \
    X(MUS_RG_PALLET                   , "MUS-RG-PALLET"                   ) \
    X(MUS_RG_OAK_LAB                  , "MUS-RG-OAK-LAB"                  ) \
    X(MUS_RG_OAK                      , "MUS-RG-OAK"                      ) \
    X(MUS_RG_POKE_CENTER              , "MUS-RG-POKE-CENTER"              ) \
    X(MUS_RG_SS_ANNE                  , "MUS-RG-SS-ANNE"                  ) \
    X(MUS_RG_SURF                     , "MUS-RG-SURF"                     ) \
    X(MUS_RG_POKE_TOWER               , "MUS-RG-POKE-TOWER"               ) \
    X(MUS_RG_SILPH                    , "MUS-RG-SILPH"                    ) \
    X(MUS_RG_FUCHSIA                  , "MUS-RG-FUCHSIA"                  ) \
    X(MUS_RG_CELADON                  , "MUS-RG-CELADON"                  ) \
    X(MUS_RG_VICTORY_TRAINER          , "MUS-RG-VICTORY-TRAINER"          ) \
    X(MUS_RG_VICTORY_WILD             , "MUS-RG-VICTORY-WILD"             ) \
    X(MUS_RG_VICTORY_GYM_LEADER       , "MUS-RG-VICTORY-GYM-LEADER"       ) \
    X(MUS_RG_VERMILION               , "MUS-RG-VERMILION"               ) \
    X(MUS_RG_PEWTER                   , "MUS-RG-PEWTER"                   ) \
    X(MUS_RG_ENCOUNTER_RIVAL          , "MUS-RG-ENCOUNTER-RIVAL"          ) \
    X(MUS_RG_RIVAL_EXIT               , "MUS-RG-RIVAL-EXIT"               ) \
    X(MUS_RG_DEX_RATING               , "MUS-RG-DEX-RATING"               ) \
    X(MUS_RG_OBTAIN_KEY_ITEM          , "MUS-RG-OBTAIN-KEY-ITEM"          ) \
    X(MUS_RG_CAUGHT_INTRO             , "MUS-RG-CAUGHT-INTRO"             ) \
    X(MUS_RG_PHOTO                    , "MUS-RG-PHOTO"                    ) \
    X(MUS_RG_GAME_FREAK               , "MUS-RG-GAME-FREAK"               ) \
    X(MUS_RG_CAUGHT                   , "MUS-RG-CAUGHT"                   ) \
    X(MUS_RG_NEW_GAME_INSTRUCT        , "MUS-RG-NEW-GAME-INSTRUCT"        ) \
    X(MUS_RG_NEW_GAME_INTRO           , "MUS-RG-NEW-GAME-INTRO"           ) \
    X(MUS_RG_NEW_GAME_EXIT            , "MUS-RG-NEW-GAME-EXIT"            ) \
    X(MUS_RG_POKE_JUMP                , "MUS-RG-POKE-JUMP"                ) \
    X(MUS_RG_UNION_ROOM               , "MUS-RG-UNION-ROOM"               ) \
    X(MUS_RG_NET_CENTER               , "MUS-RG-NET-CENTER"               ) \
    X(MUS_RG_MYSTERY_GIFT             , "MUS-RG-MYSTERY-GIFT"             ) \
    X(MUS_RG_BERRY_PICK               , "MUS-RG-BERRY-PICK"               ) \
    X(MUS_RG_SEVII_CAVE               , "MUS-RG-SEVII-CAVE"               ) \
    X(MUS_RG_TEACHY_TV_SHOW           , "MUS-RG-TEACHY-TV-SHOW"           ) \
    X(MUS_RG_SEVII_ROUTE              , "MUS-RG-SEVII-ROUTE"              ) \
    X(MUS_RG_SEVII_DUNGEON            , "MUS-RG-SEVII-DUNGEON"            ) \
    X(MUS_RG_SEVII_123                , "MUS-RG-SEVII-123"                ) \
    X(MUS_RG_SEVII_45                 , "MUS-RG-SEVII-45"                 ) \
    X(MUS_RG_SEVII_67                 , "MUS-RG-SEVII-67"                 ) \
    X(MUS_RG_POKE_FLUTE               , "MUS-RG-POKE-FLUTE"               ) \
    X(MUS_RG_VS_DEOXYS                , "MUS-RG-VS-DEOXYS"                ) \
    X(MUS_RG_VS_MEWTWO                , "MUS-RG-VS-MEWTWO"                ) \
    X(MUS_RG_VS_LEGEND                , "MUS-RG-VS-LEGEND"                ) \
    X(MUS_RG_ENCOUNTER_GYM_LEADER     , "MUS-RG-ENCOUNTER-GYM-LEADER"     ) \
    X(MUS_RG_ENCOUNTER_DEOXYS         , "MUS-RG-ENCOUNTER-DEOXYS"         ) \
    X(MUS_RG_TRAINER_TOWER            , "MUS-RG-TRAINER-TOWER"            ) \
    X(MUS_RG_SLOW_PALLET              , "MUS-RG-SLOW-PALLET"              ) \
    X(MUS_RG_TEACHY_TV_MENU           , "MUS-RG-TEACHY-TV-MENU"           ) \
    X(MUS_ABNORMAL_WEATHER            , "MUS-ABNORMAL-WEATHER"            ) \
    X(MUS_B_FRONTIER                  , "MUS-B-FRONTIER"                  ) \
    X(MUS_B_ARENA                     , "MUS-B-ARENA"                     ) \
    X(MUS_OBTAIN_B_POINTS             , "MUS-OBTAIN-B-POINTS"             ) \
    X(MUS_REGISTER_MATCH_CALL         , "MUS-REGISTER-MATCH-CALL"         ) \
    X(MUS_B_PYRAMID                   , "MUS-B-PYRAMID"                   ) \
    X(MUS_B_PYRAMID_TOP               , "MUS-B-PYRAMID-TOP"               ) \
    X(MUS_B_PALACE                    , "MUS-B-PALACE"                    ) \
    X(MUS_RAYQUAZA_APPEARS            , "MUS-RAYQUAZA-APPEARS"            ) \
    X(MUS_B_TOWER                     , "MUS-B-TOWER"                     ) \
    X(MUS_OBTAIN_SYMBOL               , "MUS-OBTAIN-SYMBOL"               ) \
    X(MUS_B_DOME                      , "MUS-B-DOME"                      ) \
    X(MUS_B_PIKE                      , "MUS-B-PIKE"                      ) \
    X(MUS_B_FACTORY                   , "MUS-B-FACTORY"                   ) \
    X(MUS_VS_RAYQUAZA                 , "MUS-VS-RAYQUAZA"                 ) \
    X(MUS_VS_FRONTIER_BRAIN           , "MUS-VS-FRONTIER-BRAIN"           ) \
    X(MUS_VS_MEW                      , "MUS-VS-MEW"                      ) \
    X(MUS_B_DOME_LOBBY                , "MUS-B-DOME-LOBBY"                ) \
    X(MUS_DP_TWINLEAF_DAY             , "MUS-DP-TWINLEAF-DAY"             ) \
    X(MUS_DP_SANDGEM_DAY              , "MUS-DP-SANDGEM-DAY"              ) \
    X(MUS_DP_FLOAROMA_DAY             , "MUS-DP-FLOAROMA-DAY"             ) \
    X(MUS_DP_SOLACEON_DAY             , "MUS-DP-SOLACEON-DAY"             ) \
    X(MUS_DP_ROUTE225_DAY             , "MUS-DP-ROUTE225-DAY"             ) \
    X(MUS_DP_VALOR_LAKEFRONT_DAY      , "MUS-DP-VALOR-LAKEFRONT-DAY"      ) \
    X(MUS_DP_JUBILIFE_DAY             , "MUS-DP-JUBILIFE-DAY"             ) \
    X(MUS_DP_CANALAVE_DAY             , "MUS-DP-CANALAVE-DAY"             ) \
    X(MUS_DP_OREBURGH_DAY             , "MUS-DP-OREBURGH-DAY"             ) \
    X(MUS_DP_ETERNA_DAY               , "MUS-DP-ETERNA-DAY"               ) \
    X(MUS_DP_HEARTHOME_DAY            , "MUS-DP-HEARTHOME-DAY"            ) \
    X(MUS_DP_VEILSTONE_DAY            , "MUS-DP-VEILSTONE-DAY"            ) \
    X(MUS_DP_SUNYSHORE_DAY            , "MUS-DP-SUNYSHORE-DAY"            ) \
    X(MUS_DP_SNOWPOINT_DAY            , "MUS-DP-SNOWPOINT-DAY"            ) \
    X(MUS_DP_POKEMON_LEAGUE_DAY       , "MUS-DP-POKEMON-LEAGUE-DAY"       ) \
    X(MUS_DP_FIGHT_AREA_DAY           , "MUS-DP-FIGHT-AREA-DAY"           ) \
    X(MUS_DP_ROUTE201_DAY             , "MUS-DP-ROUTE201-DAY"             ) \
    X(MUS_DP_ROUTE203_DAY             , "MUS-DP-ROUTE203-DAY"             ) \
    X(MUS_DP_ROUTE205_DAY             , "MUS-DP-ROUTE205-DAY"             ) \
    X(MUS_DP_ROUTE206_DAY             , "MUS-DP-ROUTE206-DAY"             ) \
    X(MUS_DP_ROUTE209_DAY             , "MUS-DP-ROUTE209-DAY"             ) \
    X(MUS_DP_ROUTE210_DAY             , "MUS-DP-ROUTE210-DAY"             ) \
    X(MUS_DP_ROUTE216_DAY             , "MUS-DP-ROUTE216-DAY"             ) \
    X(MUS_DP_ROUTE228_DAY             , "MUS-DP-ROUTE228-DAY"             ) \
    X(MUS_DP_ROWAN                    , "MUS-DP-ROWAN"                    ) \
    X(MUS_DP_TV_BROADCAST             , "MUS-DP-TV-BROADCAST"             ) \
    X(MUS_DP_TWINLEAF_NIGHT           , "MUS-DP-TWINLEAF-NIGHT"           ) \
    X(MUS_DP_SANDGEM_NIGHT            , "MUS-DP-SANDGEM-NIGHT"            ) \
    X(MUS_DP_FLOAROMA_NIGHT           , "MUS-DP-FLOAROMA-NIGHT"           ) \
    X(MUS_DP_SOLACEON_NIGHT           , "MUS-DP-SOLACEON-NIGHT"           ) \
    X(MUS_DP_ROUTE225_NIGHT           , "MUS-DP-ROUTE225-NIGHT"           ) \
    X(MUS_DP_VALOR_LAKEFRONT_NIGHT    , "MUS-DP-VALOR-LAKEFRONT-NIGHT"    ) \
    X(MUS_DP_JUBILIFE_NIGHT           , "MUS-DP-JUBILIFE-NIGHT"           ) \
    X(MUS_DP_CANALAVE_NIGHT           , "MUS-DP-CANALAVE-NIGHT"           ) \
    X(MUS_DP_OREBURGH_NIGHT           , "MUS-DP-OREBURGH-NIGHT"           ) \
    X(MUS_DP_ETERNA_NIGHT             , "MUS-DP-ETERNA-NIGHT"             ) \
    X(MUS_DP_HEARTHOME_NIGHT          , "MUS-DP-HEARTHOME-NIGHT"          ) \
    X(MUS_DP_VEILSTONE_NIGHT          , "MUS-DP-VEILSTONE-NIGHT"          ) \
    X(MUS_DP_SUNYSHORE_NIGHT          , "MUS-DP-SUNYSHORE-NIGHT"          ) \
    X(MUS_DP_SNOWPOINT_NIGHT          , "MUS-DP-SNOWPOINT-NIGHT"          ) \
    X(MUS_DP_POKEMON_LEAGUE_NIGHT     , "MUS-DP-POKEMON-LEAGUE-NIGHT"     ) \
    X(MUS_DP_FIGHT_AREA_NIGHT         , "MUS-DP-FIGHT-AREA-NIGHT"         ) \
    X(MUS_DP_ROUTE201_NIGHT           , "MUS-DP-ROUTE201-NIGHT"           ) \
    X(MUS_DP_ROUTE203_NIGHT           , "MUS-DP-ROUTE203-NIGHT"           ) \
    X(MUS_DP_ROUTE205_NIGHT           , "MUS-DP-ROUTE205-NIGHT"           ) \
    X(MUS_DP_ROUTE206_NIGHT           , "MUS-DP-ROUTE206-NIGHT"           ) \
    X(MUS_DP_ROUTE209_NIGHT           , "MUS-DP-ROUTE209-NIGHT"           ) \
    X(MUS_DP_ROUTE210_NIGHT           , "MUS-DP-ROUTE210-NIGHT"           ) \
    X(MUS_DP_ROUTE216_NIGHT           , "MUS-DP-ROUTE216-NIGHT"           ) \
    X(MUS_DP_ROUTE228_NIGHT           , "MUS-DP-ROUTE228-NIGHT"           ) \
    X(MUS_DP_UNDERGROUND              , "MUS-DP-UNDERGROUND"              ) \
    X(MUS_DP_FLAG_CAPTURED            , "MUS-DP-FLAG-CAPTURED"            ) \
    X(MUS_DP_VICTORY_ROAD             , "MUS-DP-VICTORY-ROAD"             ) \
    X(MUS_DP_ETERNA_FOREST            , "MUS-DP-ETERNA-FOREST"            ) \
    X(MUS_DP_OLD_CHATEAU              , "MUS-DP-OLD-CHATEAU"              ) \
    X(MUS_DP_LAKE_CAVERNS             , "MUS-DP-LAKE-CAVERNS"             ) \
    X(MUS_DP_AMITY_SQUARE             , "MUS-DP-AMITY-SQUARE"             ) \
    X(MUS_DP_GALACTIC_HQ              , "MUS-DP-GALACTIC-HQ"              ) \
    X(MUS_DP_GALACTIC_ETERNA_BUILDING , "MUS-DP-GALACTIC-ETERNA-BUILDING" ) \
    X(MUS_DP_GREAT_MARSH              , "MUS-DP-GREAT-MARSH"              ) \
    X(MUS_DP_LAKE                     , "MUS-DP-LAKE"                     ) \
    X(MUS_DP_MT_CORONET               , "MUS-DP-MT-CORONET"               ) \
    X(MUS_DP_SPEAR_PILLAR             , "MUS-DP-SPEAR-PILLAR"             ) \
    X(MUS_DP_STARK_MOUNTAIN           , "MUS-DP-STARK-MOUNTAIN"           ) \
    X(MUS_DP_OREBURGH_GATE            , "MUS-DP-OREBURGH-GATE"            ) \
    X(MUS_DP_OREBURGH_MINE            , "MUS-DP-OREBURGH-MINE"            ) \
    X(MUS_DP_INSIDE_POKEMON_LEAGUE    , "MUS-DP-INSIDE-POKEMON-LEAGUE"    ) \
    X(MUS_DP_HALL_OF_FAME_ROOM        , "MUS-DP-HALL-OF-FAME-ROOM"        ) \
    X(MUS_DP_POKE_CENTER_DAY          , "MUS-DP-POKE-CENTER-DAY"          ) \
    X(MUS_DP_POKE_CENTER_NIGHT        , "MUS-DP-POKE-CENTER-NIGHT"        ) \
    X(MUS_DP_GYM                      , "MUS-DP-GYM"                      ) \
    X(MUS_DP_ROWAN_LAB                , "MUS-DP-ROWAN-LAB"                ) \
    X(MUS_DP_CONTEST_LOBBY            , "MUS-DP-CONTEST-LOBBY"            ) \
    X(MUS_DP_POKE_MART                , "MUS-DP-POKE-MART"                ) \
    X(MUS_DP_GAME_CORNER              , "MUS-DP-GAME-CORNER"              ) \
    X(MUS_DP_B_TOWER                  , "MUS-DP-B-TOWER"                  ) \
    X(MUS_DP_TV_STATION               , "MUS-DP-TV-STATION"               ) \
    X(MUS_DP_GALACTIC_HQ_BASEMENT     , "MUS-DP-GALACTIC-HQ-BASEMENT"     ) \
    X(MUS_DP_AZURE_FLUTE              , "MUS-DP-AZURE-FLUTE"              ) \
    X(MUS_DP_HALL_OF_ORIGIN           , "MUS-DP-HALL-OF-ORIGIN"           ) \
    X(MUS_DP_GTS                      , "MUS-DP-GTS"                      ) \
    X(MUS_DP_ENCOUNTER_BOY            , "MUS-DP-ENCOUNTER-BOY"            ) \
    X(MUS_DP_ENCOUNTER_TWINS          , "MUS-DP-ENCOUNTER-TWINS"          ) \
    X(MUS_DP_ENCOUNTER_INTENSE        , "MUS-DP-ENCOUNTER-INTENSE"        ) \
    X(MUS_DP_ENCOUNTER_GALACTIC       , "MUS-DP-ENCOUNTER-GALACTIC"       ) \
    X(MUS_DP_ENCOUNTER_LADY           , "MUS-DP-ENCOUNTER-LADY"           ) \
    X(MUS_DP_ENCOUNTER_HIKER          , "MUS-DP-ENCOUNTER-HIKER"          ) \
    X(MUS_DP_ENCOUNTER_RICH           , "MUS-DP-ENCOUNTER-RICH"           ) \
    X(MUS_DP_ENCOUNTER_SAILOR         , "MUS-DP-ENCOUNTER-SAILOR"         ) \
    X(MUS_DP_ENCOUNTER_SUSPICIOUS     , "MUS-DP-ENCOUNTER-SUSPICIOUS"     ) \
    X(MUS_DP_ENCOUNTER_ACE_TRAINER    , "MUS-DP-ENCOUNTER-ACE-TRAINER"    ) \
    X(MUS_DP_ENCOUNTER_GIRL           , "MUS-DP-ENCOUNTER-GIRL"           ) \
    X(MUS_DP_ENCOUNTER_CYCLIST        , "MUS-DP-ENCOUNTER-CYCLIST"        ) \
    X(MUS_DP_ENCOUNTER_ARTIST         , "MUS-DP-ENCOUNTER-ARTIST"         ) \
    X(MUS_DP_ENCOUNTER_ELITE_FOUR     , "MUS-DP-ENCOUNTER-ELITE-FOUR"     ) \
    X(MUS_DP_ENCOUNTER_CHAMPION       , "MUS-DP-ENCOUNTER-CHAMPION"       ) \
    X(MUS_DP_VS_WILD                  , "MUS-DP-VS-WILD"                  ) \
    X(MUS_DP_VS_GYM_LEADER            , "MUS-DP-VS-GYM-LEADER"            ) \
    X(MUS_DP_VS_UXIE_MESPRIT_AZELF    , "MUS-DP-VS-UXIE-MESPRIT-AZELF"    ) \
    X(MUS_DP_VS_TRAINER               , "MUS-DP-VS-TRAINER"               ) \
    X(MUS_DP_VS_GALACTIC_BOSS         , "MUS-DP-VS-GALACTIC-BOSS"         ) \
    X(MUS_DP_VS_DIALGA_PALKIA         , "MUS-DP-VS-DIALGA-PALKIA"         ) \
    X(MUS_DP_VS_CHAMPION              , "MUS-DP-VS-CHAMPION"              ) \
    X(MUS_DP_VS_GALACTIC              , "MUS-DP-VS-GALACTIC"              ) \
    X(MUS_DP_VS_RIVAL                 , "MUS-DP-VS-RIVAL"                 ) \
    X(MUS_DP_VS_ARCEUS                , "MUS-DP-VS-ARCEUS"                ) \
    X(MUS_DP_VS_LEGEND                , "MUS-DP-VS-LEGEND"                ) \
    X(MUS_DP_VICTORY_WILD             , "MUS-DP-VICTORY-WILD"             ) \
    X(MUS_DP_VICTORY_TRAINER          , "MUS-DP-VICTORY-TRAINER"          ) \
    X(MUS_DP_VICTORY_GYM_LEADER       , "MUS-DP-VICTORY-GYM-LEADER"       ) \
    X(MUS_DP_VICTORY_CHAMPION         , "MUS-DP-VICTORY-CHAMPION"         ) \
    X(MUS_DP_VICTORY_GALACTIC         , "MUS-DP-VICTORY-GALACTIC"         ) \
    X(MUS_DP_VICTORY_ELITE_FOUR       , "MUS-DP-VICTORY-ELITE-FOUR"       ) \
    X(MUS_DP_VS_GALACTIC_COMMANDER    , "MUS-DP-VS-GALACTIC-COMMANDER"    ) \
    X(MUS_DP_CONTEST                  , "MUS-DP-CONTEST"                  ) \
    X(MUS_DP_VS_ELITE_FOUR            , "MUS-DP-VS-ELITE-FOUR"            ) \
    X(MUS_DP_FOLLOW_ME                , "MUS-DP-FOLLOW-ME"                ) \
    X(MUS_DP_RIVAL                    , "MUS-DP-RIVAL"                    ) \
    X(MUS_DP_LAKE_EVENT               , "MUS-DP-LAKE-EVENT"               ) \
    X(MUS_DP_EVOLUTION                , "MUS-DP-EVOLUTION"                ) \
    X(MUS_DP_LUCAS                    , "MUS-DP-LUCAS"                    ) \
    X(MUS_DP_DAWN                     , "MUS-DP-DAWN"                     ) \
    X(MUS_DP_LEGEND_APPEARS           , "MUS-DP-LEGEND-APPEARS"           ) \
    X(MUS_DP_CATASTROPHE              , "MUS-DP-CATASTROPHE"              ) \
    X(MUS_DP_POKE_RADAR               , "MUS-DP-POKE-RADAR"               ) \
    X(MUS_DP_SURF                     , "MUS-DP-SURF"                     ) \
    X(MUS_DP_CYCLING                  , "MUS-DP-CYCLING"                  ) \
    X(MUS_DP_LETS_GO_TOGETHER         , "MUS-DP-LETS-GO-TOGETHER"         ) \
    X(MUS_DP_TV_END                   , "MUS-DP-TV-END"                   ) \
    X(MUS_DP_LEVEL_UP                 , "MUS-DP-LEVEL-UP"                 ) \
    X(MUS_DP_EVOLVED                  , "MUS-DP-EVOLVED"                  ) \
    X(MUS_DP_OBTAIN_KEY_ITEM          , "MUS-DP-OBTAIN-KEY-ITEM"          ) \
    X(MUS_DP_OBTAIN_ITEM              , "MUS-DP-OBTAIN-ITEM"              ) \
    X(MUS_DP_CAUGHT_INTRO             , "MUS-DP-CAUGHT-INTRO"             ) \
    X(MUS_DP_DEX_RATING               , "MUS-DP-DEX-RATING"               ) \
    X(MUS_DP_OBTAIN_BADGE             , "MUS-DP-OBTAIN-BADGE"             ) \
    X(MUS_DP_POKETCH                  , "MUS-DP-POKETCH"                  ) \
    X(MUS_DP_OBTAIN_TMHM              , "MUS-DP-OBTAIN-TMHM"              ) \
    X(MUS_DP_OBTAIN_ACCESSORY         , "MUS-DP-OBTAIN-ACCESSORY"         ) \
    X(MUS_DP_MOVE_DELETED             , "MUS-DP-MOVE-DELETED"             ) \
    X(MUS_DP_HEAL                     , "MUS-DP-HEAL"                     ) \
    X(MUS_DP_OBTAIN_BERRY             , "MUS-DP-OBTAIN-BERRY"             ) \
    X(MUS_DP_CONTEST_DRESS_UP         , "MUS-DP-CONTEST-DRESS-UP"         ) \
    X(MUS_DP_HALL_OF_FAME             , "MUS-DP-HALL-OF-FAME"             ) \
    X(MUS_DP_INTRO                    , "MUS-DP-INTRO"                    ) \
    X(MUS_DP_TITLE                    , "MUS-DP-TITLE"                    ) \
    X(MUS_DP_MYSTERY_GIFT             , "MUS-DP-MYSTERY-GIFT"             ) \
    X(MUS_DP_WFC                      , "MUS-DP-WFC"                      ) \
    X(MUS_DP_DANCE_EASY               , "MUS-DP-DANCE-EASY"               ) \
    X(MUS_DP_DANCE_DIFFICULT          , "MUS-DP-DANCE-DIFFICULT"          ) \
    X(MUS_DP_CONTEST_RESULTS          , "MUS-DP-CONTEST-RESULTS"          ) \
    X(MUS_DP_CONTEST_WINNER           , "MUS-DP-CONTEST-WINNER"           ) \
    X(MUS_DP_POFFINS                  , "MUS-DP-POFFINS"                  ) \
    X(MUS_DP_SLOTS_WIN                , "MUS-DP-SLOTS-WIN"                ) \
    X(MUS_DP_SLOTS_JACKPOT            , "MUS-DP-SLOTS-JACKPOT"            ) \
    X(MUS_DP_CREDITS                  , "MUS-DP-CREDITS"                  ) \
    X(MUS_DP_SLOTS_UNUSED             , "MUS-DP-SLOTS-UNUSED"             ) \
    X(MUS_PL_FIGHT_AREA_DAY           , "MUS-PL-FIGHT-AREA-DAY"           ) \
    X(MUS_PL_TV_BROADCAST             , "MUS-PL-TV-BROADCAST"             ) \
    X(MUS_PL_TV_END                   , "MUS-PL-TV-END"                   ) \
    X(MUS_PL_INTRO                    , "MUS-PL-INTRO"                    ) \
    X(MUS_PL_TITLE                    , "MUS-PL-TITLE"                    ) \
    X(MUS_PL_DISTORTION_WORLD         , "MUS-PL-DISTORTION-WORLD"         ) \
    X(MUS_PL_B_ARCADE                 , "MUS-PL-B-ARCADE"                 ) \
    X(MUS_PL_B_HALL                   , "MUS-PL-B-HALL"                   ) \
    X(MUS_PL_B_CASTLE                 , "MUS-PL-B-CASTLE"                 ) \
    X(MUS_PL_B_FACTORY                , "MUS-PL-B-FACTORY"                ) \
    X(MUS_PL_GLOBAL_TERMINAL          , "MUS-PL-GLOBAL-TERMINAL"          ) \
    X(MUS_PL_LILYCOVE_BOSSA_NOVA      , "MUS-PL-LILYCOVE-BOSSA-NOVA"      ) \
    X(MUS_PL_LOOKER                   , "MUS-PL-LOOKER"                   ) \
    X(MUS_PL_VS_GIRATINA              , "MUS-PL-VS-GIRATINA"              ) \
    X(MUS_PL_VS_FRONTIER_BRAIN        , "MUS-PL-VS-FRONTIER-BRAIN"        ) \
    X(MUS_PL_VICTORY_FRONTIER_BRAIN   , "MUS-PL-VICTORY-FRONTIER-BRAIN"   ) \
    X(MUS_PL_VS_REGI                  , "MUS-PL-VS-REGI"                  ) \
    X(MUS_PL_CONTEST_COOL             , "MUS-PL-CONTEST-COOL"             ) \
    X(MUS_PL_CONTEST_SMART            , "MUS-PL-CONTEST-SMART"            ) \
    X(MUS_PL_CONTEST_CUTE             , "MUS-PL-CONTEST-CUTE"             ) \
    X(MUS_PL_CONTEST_TOUGH            , "MUS-PL-CONTEST-TOUGH"            ) \
    X(MUS_PL_CONTEST_BEAUTY           , "MUS-PL-CONTEST-BEAUTY"           ) \
    X(MUS_PL_SPIN_TRADE               , "MUS-PL-SPIN-TRADE"               ) \
    X(MUS_PL_WIFI_MINIGAMES           , "MUS-PL-WIFI-MINIGAMES"           ) \
    X(MUS_PL_WIFI_PLAZA               , "MUS-PL-WIFI-PLAZA"               ) \
    X(MUS_PL_WIFI_PARADE              , "MUS-PL-WIFI-PARADE"              ) \
    X(MUS_PL_GIRATINA_APPEARS_1       , "MUS-PL-GIRATINA-APPEARS-1"       ) \
    X(MUS_PL_GIRATINA_APPEARS_2       , "MUS-PL-GIRATINA-APPEARS-2"       ) \
    X(MUS_PL_MYSTERY_GIFT             , "MUS-PL-MYSTERY-GIFT"             ) \
    X(MUS_PL_TWINLEAF_MUSIC_BOX       , "MUS-PL-TWINLEAF-MUSIC-BOX"       ) \
    X(MUS_PL_OBTAIN_ARCADE_POINTS     , "MUS-PL-OBTAIN-ARCADE-POINTS"     ) \
    X(MUS_PL_OBTAIN_CASTLE_POINTS     , "MUS-PL-OBTAIN-CASTLE-POINTS"     ) \
    X(MUS_PL_OBTAIN_B_POINTS          , "MUS-PL-OBTAIN-B-POINTS"          ) \
    X(MUS_PL_WIN_MINIGAME             , "MUS-PL-WIN-MINIGAME"             ) \
    X(MUS_HG_INTRO                    , "MUS-HG-INTRO"                    ) \
    X(MUS_HG_TITLE                    , "MUS-HG-TITLE"                    ) \
    X(MUS_HG_NEW_GAME                 , "MUS-HG-NEW-GAME"                 ) \
    X(MUS_HG_EVOLUTION                , "MUS-HG-EVOLUTION"                ) \
    X(MUS_HG_EVOLUTION_NO_INTRO       , "MUS-HG-EVOLUTION-NO-INTRO"       ) \
    X(MUS_HG_CYCLING                  , "MUS-HG-CYCLING"                  ) \
    X(MUS_HG_SURF                     , "MUS-HG-SURF"                     ) \
    X(MUS_HG_HALL_OF_FAME             , "MUS-HG-HALL-OF-FAME"             ) \
    X(MUS_HG_CREDITS                  , "MUS-HG-CREDITS"                  ) \
    X(MUS_HG_END                      , "MUS-HG-END"                      ) \
    X(MUS_HG_NEW_BARK                 , "MUS-HG-NEW-BARK"                 ) \
    X(MUS_HG_CHERRYGROVE              , "MUS-HG-CHERRYGROVE"              ) \
    X(MUS_HG_VIOLET                   , "MUS-HG-VIOLET"                   ) \
    X(MUS_HG_AZALEA                   , "MUS-HG-AZALEA"                   ) \
    X(MUS_HG_GOLDENROD                , "MUS-HG-GOLDENROD"                ) \
    X(MUS_HG_ECRUTEAK                 , "MUS-HG-ECRUTEAK"                 ) \
    X(MUS_HG_CIANWOOD                 , "MUS-HG-CIANWOOD"                 ) \
    X(MUS_HG_ROUTE29                  , "MUS-HG-ROUTE29"                  ) \
    X(MUS_HG_ROUTE30                  , "MUS-HG-ROUTE30"                  ) \
    X(MUS_HG_ROUTE34                  , "MUS-HG-ROUTE34"                  ) \
    X(MUS_HG_ROUTE38                  , "MUS-HG-ROUTE38"                  ) \
    X(MUS_HG_ROUTE42                  , "MUS-HG-ROUTE42"                  ) \
    X(MUS_HG_VERMILION                , "MUS-HG-VERMILION"                ) \
    X(MUS_HG_PEWTER                   , "MUS-HG-PEWTER"                   ) \
    X(MUS_HG_CERULEAN                 , "MUS-HG-CERULEAN"                 ) \
    X(MUS_HG_LAVENDER                 , "MUS-HG-LAVENDER"                 ) \
    X(MUS_HG_CELADON                  , "MUS-HG-CELADON"                  ) \
    X(MUS_HG_PALLET                   , "MUS-HG-PALLET"                   ) \
    X(MUS_HG_CINNABAR                 , "MUS-HG-CINNABAR"                 ) \
    X(MUS_HG_ROUTE1                   , "MUS-HG-ROUTE1"                   ) \
    X(MUS_HG_ROUTE3                   , "MUS-HG-ROUTE3"                   ) \
    X(MUS_HG_ROUTE11                  , "MUS-HG-ROUTE11"                  ) \
    X(MUS_HG_ROUTE24                  , "MUS-HG-ROUTE24"                  ) \
    X(MUS_HG_ROUTE26                  , "MUS-HG-ROUTE26"                  ) \
    X(MUS_HG_POKE_CENTER              , "MUS-HG-POKE-CENTER"              ) \
    X(MUS_HG_POKE_MART                , "MUS-HG-POKE-MART"                ) \
    X(MUS_HG_GYM                      , "MUS-HG-GYM"                      ) \
    X(MUS_HG_ELM_LAB                  , "MUS-HG-ELM-LAB"                  ) \
    X(MUS_HG_OAK                      , "MUS-HG-OAK"                      ) \
    X(MUS_HG_DANCE_THEATER            , "MUS-HG-DANCE-THEATER"            ) \
    X(MUS_HG_GAME_CORNER              , "MUS-HG-GAME-CORNER"              ) \
    X(MUS_HG_B_TOWER                  , "MUS-HG-B-TOWER"                  ) \
    X(MUS_HG_B_TOWER_RECEPTION        , "MUS-HG-B-TOWER-RECEPTION"        ) \
    X(MUS_HG_SPROUT_TOWER             , "MUS-HG-SPROUT-TOWER"             ) \
    X(MUS_HG_UNION_CAVE               , "MUS-HG-UNION-CAVE"               ) \
    X(MUS_HG_RUINS_OF_ALPH            , "MUS-HG-RUINS-OF-ALPH"            ) \
    X(MUS_HG_NATIONAL_PARK            , "MUS-HG-NATIONAL-PARK"            ) \
    X(MUS_HG_BURNED_TOWER             , "MUS-HG-BURNED-TOWER"             ) \
    X(MUS_HG_BELL_TOWER               , "MUS-HG-BELL-TOWER"               ) \
    X(MUS_HG_LIGHTHOUSE               , "MUS-HG-LIGHTHOUSE"               ) \
    X(MUS_HG_TEAM_ROCKET_HQ           , "MUS-HG-TEAM-ROCKET-HQ"           ) \
    X(MUS_HG_ICE_PATH                 , "MUS-HG-ICE-PATH"                 ) \
    X(MUS_HG_DRAGONS_DEN              , "MUS-HG-DRAGONS-DEN"              ) \
    X(MUS_HG_ROCK_TUNNEL              , "MUS-HG-ROCK-TUNNEL"              ) \
    X(MUS_HG_VIRIDIAN_FOREST          , "MUS-HG-VIRIDIAN-FOREST"          ) \
    X(MUS_HG_VICTORY_ROAD             , "MUS-HG-VICTORY-ROAD"             ) \
    X(MUS_HG_POKEMON_LEAGUE           , "MUS-HG-POKEMON-LEAGUE"           ) \
    X(MUS_HG_FOLLOW_ME_1              , "MUS-HG-FOLLOW-ME-1"              ) \
    X(MUS_HG_FOLLOW_ME_2              , "MUS-HG-FOLLOW-ME-2"              ) \
    X(MUS_HG_ENCOUNTER_RIVAL          , "MUS-HG-ENCOUNTER-RIVAL"          ) \
    X(MUS_HG_RIVAL_EXIT               , "MUS-HG-RIVAL-EXIT"               ) \
    X(MUS_HG_BUG_CONTEST_PREP         , "MUS-HG-BUG-CONTEST-PREP"         ) \
    X(MUS_HG_BUG_CATCHING_CONTEST     , "MUS-HG-BUG-CATCHING-CONTEST"     ) \
    X(MUS_HG_RADIO_ROCKET             , "MUS-HG-RADIO-ROCKET"             ) \
    X(MUS_HG_ROCKET_TAKEOVER          , "MUS-HG-ROCKET-TAKEOVER"          ) \
    X(MUS_HG_MAGNET_TRAIN             , "MUS-HG-MAGNET-TRAIN"             ) \
    X(MUS_HG_SS_AQUA                  , "MUS-HG-SS-AQUA"                  ) \
    X(MUS_HG_MT_MOON_SQUARE           , "MUS-HG-MT-MOON-SQUARE"           ) \
    X(MUS_HG_RADIO_JINGLE             , "MUS-HG-RADIO-JINGLE"             ) \
    X(MUS_HG_RADIO_LULLABY            , "MUS-HG-RADIO-LULLABY"            ) \
    X(MUS_HG_RADIO_MARCH              , "MUS-HG-RADIO-MARCH"              ) \
    X(MUS_HG_RADIO_UNOWN              , "MUS-HG-RADIO-UNOWN"              ) \
    X(MUS_HG_RADIO_POKE_FLUTE         , "MUS-HG-RADIO-POKE-FLUTE"         ) \
    X(MUS_HG_RADIO_OAK                , "MUS-HG-RADIO-OAK"                ) \
    X(MUS_HG_RADIO_BUENA              , "MUS-HG-RADIO-BUENA"              ) \
    X(MUS_HG_EUSINE                   , "MUS-HG-EUSINE"                   ) \
    X(MUS_HG_CLAIR                    , "MUS-HG-CLAIR"                    ) \
    X(MUS_HG_ENCOUNTER_GIRL_1         , "MUS-HG-ENCOUNTER-GIRL-1"         ) \
    X(MUS_HG_ENCOUNTER_BOY_1          , "MUS-HG-ENCOUNTER-BOY-1"          ) \
    X(MUS_HG_ENCOUNTER_SUSPICIOUS_1   , "MUS-HG-ENCOUNTER-SUSPICIOUS-1"   ) \
    X(MUS_HG_ENCOUNTER_SAGE           , "MUS-HG-ENCOUNTER-SAGE"           ) \
    X(MUS_HG_ENCOUNTER_KIMONO_GIRL    , "MUS-HG-ENCOUNTER-KIMONO-GIRL"    ) \
    X(MUS_HG_ENCOUNTER_ROCKET         , "MUS-HG-ENCOUNTER-ROCKET"         ) \
    X(MUS_HG_ENCOUNTER_GIRL_2         , "MUS-HG-ENCOUNTER-GIRL-2"         ) \
    X(MUS_HG_ENCOUNTER_BOY_2          , "MUS-HG-ENCOUNTER-BOY-2"          ) \
    X(MUS_HG_ENCOUNTER_SUSPICIOUS_2   , "MUS-HG-ENCOUNTER-SUSPICIOUS-2"   ) \
    X(MUS_HG_VS_WILD                  , "MUS-HG-VS-WILD"                  ) \
    X(MUS_HG_VS_TRAINER               , "MUS-HG-VS-TRAINER"               ) \
    X(MUS_HG_VS_GYM_LEADER            , "MUS-HG-VS-GYM-LEADER"            ) \
    X(MUS_HG_VS_RIVAL                 , "MUS-HG-VS-RIVAL"                 ) \
    X(MUS_HG_VS_ROCKET                , "MUS-HG-VS-ROCKET"                ) \
    X(MUS_HG_VS_SUICUNE               , "MUS-HG-VS-SUICUNE"               ) \
    X(MUS_HG_VS_ENTEI                 , "MUS-HG-VS-ENTEI"                 ) \
    X(MUS_HG_VS_RAIKOU                , "MUS-HG-VS-RAIKOU"                ) \
    X(MUS_HG_VS_CHAMPION              , "MUS-HG-VS-CHAMPION"              ) \
    X(MUS_HG_VS_WILD_KANTO            , "MUS-HG-VS-WILD-KANTO"            ) \
    X(MUS_HG_VS_TRAINER_KANTO         , "MUS-HG-VS-TRAINER-KANTO"         ) \
    X(MUS_HG_VS_GYM_LEADER_KANTO      , "MUS-HG-VS-GYM-LEADER-KANTO"      ) \
    X(MUS_HG_VICTORY_TRAINER          , "MUS-HG-VICTORY-TRAINER"          ) \
    X(MUS_HG_VICTORY_WILD             , "MUS-HG-VICTORY-WILD"             ) \
    X(MUS_HG_CAUGHT                   , "MUS-HG-CAUGHT"                   ) \
    X(MUS_HG_VICTORY_GYM_LEADER       , "MUS-HG-VICTORY-GYM-LEADER"       ) \
    X(MUS_HG_VS_HO_OH                 , "MUS-HG-VS-HO-OH"                 ) \
    X(MUS_HG_VS_LUGIA                 , "MUS-HG-VS-LUGIA"                 ) \
    X(MUS_HG_POKEATHLON_LOBBY         , "MUS-HG-POKEATHLON-LOBBY"         ) \
    X(MUS_HG_POKEATHLON_START         , "MUS-HG-POKEATHLON-START"         ) \
    X(MUS_HG_POKEATHLON_BEFORE        , "MUS-HG-POKEATHLON-BEFORE"        ) \
    X(MUS_HG_POKEATHLON_EVENT         , "MUS-HG-POKEATHLON-EVENT"         ) \
    X(MUS_HG_POKEATHLON_FINALS        , "MUS-HG-POKEATHLON-FINALS"        ) \
    X(MUS_HG_POKEATHLON_RESULTS       , "MUS-HG-POKEATHLON-RESULTS"       ) \
    X(MUS_HG_POKEATHLON_END           , "MUS-HG-POKEATHLON-END"           ) \
    X(MUS_HG_POKEATHLON_WINNER        , "MUS-HG-POKEATHLON-WINNER"        ) \
    X(MUS_HG_B_FACTORY                , "MUS-HG-B-FACTORY"                ) \
    X(MUS_HG_B_HALL                   , "MUS-HG-B-HALL"                   ) \
    X(MUS_HG_B_ARCADE                 , "MUS-HG-B-ARCADE"                 ) \
    X(MUS_HG_B_CASTLE                 , "MUS-HG-B-CASTLE"                 ) \
    X(MUS_HG_VS_FRONTIER_BRAIN        , "MUS-HG-VS-FRONTIER-BRAIN"        ) \
    X(MUS_HG_VICTORY_FRONTIER_BRAIN   , "MUS-HG-VICTORY-FRONTIER-BRAIN"   ) \
    X(MUS_HG_WFC                      , "MUS-HG-WFC"                      ) \
    X(MUS_HG_MYSTERY_GIFT             , "MUS-HG-MYSTERY-GIFT"             ) \
    X(MUS_HG_WIFI_PLAZA               , "MUS-HG-WIFI-PLAZA"               ) \
    X(MUS_HG_WIFI_MINIGAMES           , "MUS-HG-WIFI-MINIGAMES"           ) \
    X(MUS_HG_WIFI_PARADE              , "MUS-HG-WIFI-PARADE"              ) \
    X(MUS_HG_GLOBAL_TERMINAL          , "MUS-HG-GLOBAL-TERMINAL"          ) \
    X(MUS_HG_SPIN_TRADE               , "MUS-HG-SPIN-TRADE"               ) \
    X(MUS_HG_GTS                      , "MUS-HG-GTS"                      ) \
    X(MUS_HG_ROUTE47                  , "MUS-HG-ROUTE47"                  ) \
    X(MUS_HG_SAFARI_ZONE_GATE         , "MUS-HG-SAFARI-ZONE-GATE"         ) \
    X(MUS_HG_SAFARI_ZONE              , "MUS-HG-SAFARI-ZONE"              ) \
    X(MUS_HG_ETHAN                    , "MUS-HG-ETHAN"                    ) \
    X(MUS_HG_LYRA                     , "MUS-HG-LYRA"                     ) \
    X(MUS_HG_GAME_CORNER_WIN          , "MUS-HG-GAME-CORNER-WIN"          ) \
    X(MUS_HG_KIMONO_GIRL_DANCE        , "MUS-HG-KIMONO-GIRL-DANCE"        ) \
    X(MUS_HG_KIMONO_GIRL              , "MUS-HG-KIMONO-GIRL"              ) \
    X(MUS_HG_HO_OH_APPEARS            , "MUS-HG-HO-OH-APPEARS"            ) \
    X(MUS_HG_LUGIA_APPEARS            , "MUS-HG-LUGIA-APPEARS"            ) \
    X(MUS_HG_SPIKY_EARED_PICHU        , "MUS-HG-SPIKY-EARED-PICHU"        ) \
    X(MUS_HG_SINJOU_RUINS             , "MUS-HG-SINJOU-RUINS"             ) \
    X(MUS_HG_RADIO_ROUTE101           , "MUS-HG-RADIO-ROUTE101"           ) \
    X(MUS_HG_RADIO_ROUTE201           , "MUS-HG-RADIO-ROUTE201"           ) \
    X(MUS_HG_RADIO_TRAINER            , "MUS-HG-RADIO-TRAINER"            ) \
    X(MUS_HG_RADIO_VARIETY            , "MUS-HG-RADIO-VARIETY"            ) \
    X(MUS_HG_VS_KYOGRE_GROUDON        , "MUS-HG-VS-KYOGRE-GROUDON"        ) \
    X(MUS_HG_POKEWALKER               , "MUS-HG-POKEWALKER"               ) \
    X(MUS_HG_VS_ARCEUS                , "MUS-HG-VS-ARCEUS"                ) \
    X(MUS_HG_HEAL                     , "MUS-HG-HEAL"                     ) \
    X(MUS_HG_LEVEL_UP                 , "MUS-HG-LEVEL-UP"                 ) \
    X(MUS_HG_OBTAIN_ITEM              , "MUS-HG-OBTAIN-ITEM"              ) \
    X(MUS_HG_OBTAIN_KEY_ITEM          , "MUS-HG-OBTAIN-KEY-ITEM"          ) \
    X(MUS_HG_EVOLVED                  , "MUS-HG-EVOLVED"                  ) \
    X(MUS_HG_OBTAIN_BADGE             , "MUS-HG-OBTAIN-BADGE"             ) \
    X(MUS_HG_OBTAIN_TMHM              , "MUS-HG-OBTAIN-TMHM"              ) \
    X(MUS_HG_OBTAIN_ACCESSORY         , "MUS-HG-OBTAIN-ACCESSORY"         ) \
    X(MUS_HG_MOVE_DELETED             , "MUS-HG-MOVE-DELETED"             ) \
    X(MUS_HG_OBTAIN_BERRY             , "MUS-HG-OBTAIN-BERRY"             ) \
    X(MUS_HG_DEX_RATING_1             , "MUS-HG-DEX-RATING-1"             ) \
    X(MUS_HG_DEX_RATING_2             , "MUS-HG-DEX-RATING-2"             ) \
    X(MUS_HG_DEX_RATING_3             , "MUS-HG-DEX-RATING-3"             ) \
    X(MUS_HG_DEX_RATING_4             , "MUS-HG-DEX-RATING-4"             ) \
    X(MUS_HG_DEX_RATING_5             , "MUS-HG-DEX-RATING-5"             ) \
    X(MUS_HG_DEX_RATING_6             , "MUS-HG-DEX-RATING-6"             ) \
    X(MUS_HG_OBTAIN_EGG               , "MUS-HG-OBTAIN-EGG"               ) \
    X(MUS_HG_BUG_CONTEST_1ST_PLACE    , "MUS-HG-BUG-CONTEST-1ST-PLACE"    ) \
    X(MUS_HG_BUG_CONTEST_2ND_PLACE    , "MUS-HG-BUG-CONTEST-2ND-PLACE"    ) \
    X(MUS_HG_BUG_CONTEST_3RD_PLACE    , "MUS-HG-BUG-CONTEST-3RD-PLACE"    ) \
    X(MUS_HG_CARD_FLIP                , "MUS-HG-CARD-FLIP"                ) \
    X(MUS_HG_CARD_FLIP_GAME_OVER      , "MUS-HG-CARD-FLIP-GAME-OVER"      ) \
    X(MUS_HG_POKEGEAR_REGISTERED      , "MUS-HG-POKEGEAR-REGISTERED"      ) \
    X(MUS_HG_LETS_GO_TOGETHER         , "MUS-HG-LETS-GO-TOGETHER"         ) \
    X(MUS_HG_POKEATHLON_READY         , "MUS-HG-POKEATHLON-READY"         ) \
    X(MUS_HG_POKEATHLON_1ST_PLACE     , "MUS-HG-POKEATHLON-1ST-PLACE"     ) \
    X(MUS_HG_RECEIVE_POKEMON          , "MUS-HG-RECEIVE-POKEMON"          ) \
    X(MUS_HG_OBTAIN_ARCADE_POINTS     , "MUS-HG-OBTAIN-ARCADE-POINTS"     ) \
    X(MUS_HG_OBTAIN_CASTLE_POINTS     , "MUS-HG-OBTAIN-CASTLE-POINTS"     ) \
    X(MUS_HG_OBTAIN_B_POINTS          , "MUS-HG-OBTAIN-B-POINTS"          ) \
    X(MUS_HG_WIN_MINIGAME             , "MUS-HG-WIN-MINIGAME"             ) \

#define SOUND_LIST_SE \
    X(SE_USE_ITEM              , "SE-USE-ITEM"              ) \
    X(SE_PC_LOGIN              , "SE-PC-LOGIN"              ) \
    X(SE_PC_OFF                , "SE-PC-OFF"                ) \
    X(SE_PC_ON                 , "SE-PC-ON"                 ) \
    X(SE_SELECT                , "SE-SELECT"                ) \
    X(SE_WIN_OPEN              , "SE-WIN-OPEN"              ) \
    X(SE_WALL_HIT              , "SE-WALL-HIT"              ) \
    X(SE_DOOR                  , "SE-DOOR"                  ) \
    X(SE_EXIT                  , "SE-EXIT"                  ) \
    X(SE_LEDGE                 , "SE-LEDGE"                 ) \
    X(SE_BIKE_BELL             , "SE-BIKE-BELL"             ) \
    X(SE_NOT_EFFECTIVE         , "SE-NOT-EFFECTIVE"         ) \
    X(SE_EFFECTIVE             , "SE-EFFECTIVE"             ) \
    X(SE_SUPER_EFFECTIVE       , "SE-SUPER-EFFECTIVE"       ) \
    X(SE_BALL_OPEN             , "SE-BALL-OPEN"             ) \
    X(SE_FAINT                 , "SE-FAINT"                 ) \
    X(SE_FLEE                  , "SE-FLEE"                  ) \
    X(SE_SLIDING_DOOR          , "SE-SLIDING-DOOR"          ) \
    X(SE_SHIP                  , "SE-SHIP"                  ) \
    X(SE_BANG                  , "SE-BANG"                  ) \
    X(SE_PIN                   , "SE-PIN"                   ) \
    X(SE_BOO                   , "SE-BOO"                   ) \
    X(SE_BALL                  , "SE-BALL"                  ) \
    X(SE_CONTEST_PLACE         , "SE-CONTEST-PLACE"         ) \
    X(SE_A                     , "SE-A"                     ) \
    X(SE_I                     , "SE-I"                     ) \
    X(SE_U                     , "SE-U"                     ) \
    X(SE_E                     , "SE-E"                     ) \
    X(SE_O                     , "SE-O"                     ) \
    X(SE_N                     , "SE-N"                     ) \
    X(SE_SUCCESS               , "SE-SUCCESS"               ) \
    X(SE_FAILURE               , "SE-FAILURE"               ) \
    X(SE_EXP                   , "SE-EXP"                   ) \
    X(SE_BIKE_HOP              , "SE-BIKE-HOP"              ) \
    X(SE_SWITCH                , "SE-SWITCH"                ) \
    X(SE_CLICK                 , "SE-CLICK"                 ) \
    X(SE_FU_ZAKU               , "SE-FU-ZAKU"               ) \
    X(SE_CONTEST_CONDITION_LOSE, "SE-CONTEST-CONDITION-LOSE") \
    X(SE_LAVARIDGE_FALL_WARP   , "SE-LAVARIDGE-FALL-WARP"   ) \
    X(SE_ICE_STAIRS            , "SE-ICE-STAIRS"            ) \
    X(SE_ICE_BREAK             , "SE-ICE-BREAK"             ) \
    X(SE_ICE_CRACK             , "SE-ICE-CRACK"             ) \
    X(SE_FALL                  , "SE-FALL"                  ) \
    X(SE_UNLOCK                , "SE-UNLOCK"                ) \
    X(SE_WARP_IN               , "SE-WARP-IN"               ) \
    X(SE_WARP_OUT              , "SE-WARP-OUT"              ) \
    X(SE_REPEL                 , "SE-REPEL"                 ) \
    X(SE_ROTATING_GATE         , "SE-ROTATING-GATE"         ) \
    X(SE_TRUCK_MOVE            , "SE-TRUCK-MOVE"            ) \
    X(SE_TRUCK_STOP            , "SE-TRUCK-STOP"            ) \
    X(SE_TRUCK_UNLOAD          , "SE-TRUCK-UNLOAD"          ) \
    X(SE_TRUCK_DOOR            , "SE-TRUCK-DOOR"            ) \
    X(SE_BERRY_BLENDER         , "SE-BERRY-BLENDER"         ) \
    X(SE_CARD                  , "SE-CARD"                  ) \
    X(SE_SAVE                  , "SE-SAVE"                  ) \
    X(SE_BALL_BOUNCE_1         , "SE-BALL-BOUNCE-1"         ) \
    X(SE_BALL_BOUNCE_2         , "SE-BALL-BOUNCE-2"         ) \
    X(SE_BALL_BOUNCE_3         , "SE-BALL-BOUNCE-3"         ) \
    X(SE_BALL_BOUNCE_4         , "SE-BALL-BOUNCE-4"         ) \
    X(SE_BALL_TRADE            , "SE-BALL-TRADE"            ) \
    X(SE_BALL_THROW            , "SE-BALL-THROW"            ) \
    X(SE_NOTE_C                , "SE-NOTE-C"                ) \
    X(SE_NOTE_D                , "SE-NOTE-D"                ) \
    X(SE_NOTE_E                , "SE-NOTE-E"                ) \
    X(SE_NOTE_F                , "SE-NOTE-F"                ) \
    X(SE_NOTE_G                , "SE-NOTE-G"                ) \
    X(SE_NOTE_A                , "SE-NOTE-A"                ) \
    X(SE_NOTE_B                , "SE-NOTE-B"                ) \
    X(SE_NOTE_C_HIGH           , "SE-NOTE-C-HIGH"           ) \
    X(SE_PUDDLE                , "SE-PUDDLE"                ) \
    X(SE_BRIDGE_WALK           , "SE-BRIDGE-WALK"           ) \
    X(SE_ITEMFINDER            , "SE-ITEMFINDER"            ) \
    X(SE_DING_DONG             , "SE-DING-DONG"             ) \
    X(SE_BALLOON_RED           , "SE-BALLOON-RED"           ) \
    X(SE_BALLOON_BLUE          , "SE-BALLOON-BLUE"          ) \
    X(SE_BALLOON_YELLOW        , "SE-BALLOON-YELLOW"        ) \
    X(SE_BREAKABLE_DOOR        , "SE-BREAKABLE-DOOR"        ) \
    X(SE_MUD_BALL              , "SE-MUD-BALL"              ) \
    X(SE_FIELD_POISON          , "SE-FIELD-POISON"          ) \
    X(SE_ESCALATOR             , "SE-ESCALATOR"             ) \
    X(SE_THUNDERSTORM          , "SE-THUNDERSTORM"          ) \
    X(SE_THUNDERSTORM_STOP     , "SE-THUNDERSTORM-STOP"     ) \
    X(SE_DOWNPOUR              , "SE-DOWNPOUR"              ) \
    X(SE_DOWNPOUR_STOP         , "SE-DOWNPOUR-STOP"         ) \
    X(SE_RAIN                  , "SE-RAIN"                  ) \
    X(SE_RAIN_STOP             , "SE-RAIN-STOP"             ) \
    X(SE_THUNDER               , "SE-THUNDER"               ) \
    X(SE_THUNDER2              , "SE-THUNDER2"              ) \
    X(SE_ELEVATOR              , "SE-ELEVATOR"              ) \
    X(SE_LOW_HEALTH            , "SE-LOW-HEALTH"            ) \
    X(SE_EXP_MAX               , "SE-EXP-MAX"               ) \
    X(SE_ROULETTE_BALL         , "SE-ROULETTE-BALL"         ) \
    X(SE_ROULETTE_BALL2        , "SE-ROULETTE-BALL2"        ) \
    X(SE_TAILLOW_WING_FLAP     , "SE-TAILLOW-WING-FLAP"     ) \
    X(SE_SHOP                  , "SE-SHOP"                  ) \
    X(SE_CONTEST_HEART         , "SE-CONTEST-HEART"         ) \
    X(SE_CONTEST_CURTAIN_RISE  , "SE-CONTEST-CURTAIN-RISE"  ) \
    X(SE_CONTEST_CURTAIN_FALL  , "SE-CONTEST-CURTAIN-FALL"  ) \
    X(SE_CONTEST_ICON_CHANGE   , "SE-CONTEST-ICON-CHANGE"   ) \
    X(SE_CONTEST_ICON_CLEAR    , "SE-CONTEST-ICON-CLEAR"    ) \
    X(SE_CONTEST_MONS_TURN     , "SE-CONTEST-MONS-TURN"     ) \
    X(SE_SHINY                 , "SE-SHINY"                 ) \
    X(SE_INTRO_BLAST           , "SE-INTRO-BLAST"           ) \
    X(SE_MUGSHOT               , "SE-MUGSHOT"               ) \
    X(SE_APPLAUSE              , "SE-APPLAUSE"              ) \
    X(SE_VEND                  , "SE-VEND"                  ) \
    X(SE_ORB                   , "SE-ORB"                   ) \
    X(SE_DEX_SCROLL            , "SE-DEX-SCROLL"            ) \
    X(SE_DEX_PAGE              , "SE-DEX-PAGE"              ) \
    X(SE_POKENAV_ON            , "SE-POKENAV-ON"            ) \
    X(SE_POKENAV_OFF           , "SE-POKENAV-OFF"           ) \
    X(SE_DEX_SEARCH            , "SE-DEX-SEARCH"            ) \
    X(SE_EGG_HATCH             , "SE-EGG-HATCH"             ) \
    X(SE_BALL_TRAY_ENTER       , "SE-BALL-TRAY-ENTER"       ) \
    X(SE_BALL_TRAY_BALL        , "SE-BALL-TRAY-BALL"        ) \
    X(SE_BALL_TRAY_EXIT        , "SE-BALL-TRAY-EXIT"        ) \
    X(SE_GLASS_FLUTE           , "SE-GLASS-FLUTE"           ) \
    X(SE_M_THUNDERBOLT         , "SE-M-THUNDERBOLT"         ) \
    X(SE_M_THUNDERBOLT2        , "SE-M-THUNDERBOLT2"        ) \
    X(SE_M_HARDEN              , "SE-M-HARDEN"              ) \
    X(SE_M_NIGHTMARE           , "SE-M-NIGHTMARE"           ) \
    X(SE_M_VITAL_THROW         , "SE-M-VITAL-THROW"         ) \
    X(SE_M_VITAL_THROW2        , "SE-M-VITAL-THROW2"        ) \
    X(SE_M_BUBBLE              , "SE-M-BUBBLE"              ) \
    X(SE_M_BUBBLE2             , "SE-M-BUBBLE2"             ) \
    X(SE_M_BUBBLE3             , "SE-M-BUBBLE3"             ) \
    X(SE_M_RAIN_DANCE          , "SE-M-RAIN-DANCE"          ) \
    X(SE_M_CUT                 , "SE-M-CUT"                 ) \
    X(SE_M_STRING_SHOT         , "SE-M-STRING-SHOT"         ) \
    X(SE_M_STRING_SHOT2        , "SE-M-STRING-SHOT2"        ) \
    X(SE_M_ROCK_THROW          , "SE-M-ROCK-THROW"          ) \
    X(SE_M_GUST                , "SE-M-GUST"                ) \
    X(SE_M_GUST2               , "SE-M-GUST2"               ) \
    X(SE_M_DOUBLE_SLAP         , "SE-M-DOUBLE-SLAP"         ) \
    X(SE_M_DOUBLE_TEAM         , "SE-M-DOUBLE-TEAM"         ) \
    X(SE_M_RAZOR_WIND          , "SE-M-RAZOR-WIND"          ) \
    X(SE_M_ICY_WIND            , "SE-M-ICY-WIND"            ) \
    X(SE_M_THUNDER_WAVE        , "SE-M-THUNDER-WAVE"        ) \
    X(SE_M_COMET_PUNCH         , "SE-M-COMET-PUNCH"         ) \
    X(SE_M_MEGA_KICK           , "SE-M-MEGA-KICK"           ) \
    X(SE_M_MEGA_KICK2          , "SE-M-MEGA-KICK2"          ) \
    X(SE_M_CRABHAMMER          , "SE-M-CRABHAMMER"          ) \
    X(SE_M_JUMP_KICK           , "SE-M-JUMP-KICK"           ) \
    X(SE_M_FLAME_WHEEL         , "SE-M-FLAME-WHEEL"         ) \
    X(SE_M_FLAME_WHEEL2        , "SE-M-FLAME-WHEEL2"        ) \
    X(SE_M_FLAMETHROWER        , "SE-M-FLAMETHROWER"        ) \
    X(SE_M_FIRE_PUNCH          , "SE-M-FIRE-PUNCH"          ) \
    X(SE_M_TOXIC               , "SE-M-TOXIC"               ) \
    X(SE_M_SACRED_FIRE         , "SE-M-SACRED-FIRE"         ) \
    X(SE_M_SACRED_FIRE2        , "SE-M-SACRED-FIRE2"        ) \
    X(SE_M_EMBER               , "SE-M-EMBER"               ) \
    X(SE_M_TAKE_DOWN           , "SE-M-TAKE-DOWN"           ) \
    X(SE_M_BLIZZARD            , "SE-M-BLIZZARD"            ) \
    X(SE_M_BLIZZARD2           , "SE-M-BLIZZARD2"           ) \
    X(SE_M_SCRATCH             , "SE-M-SCRATCH"             ) \
    X(SE_M_VICEGRIP            , "SE-M-VICEGRIP"            ) \
    X(SE_M_WING_ATTACK         , "SE-M-WING-ATTACK"         ) \
    X(SE_M_FLY                 , "SE-M-FLY"                 ) \
    X(SE_M_SAND_ATTACK         , "SE-M-SAND-ATTACK"         ) \
    X(SE_M_RAZOR_WIND2         , "SE-M-RAZOR-WIND2"         ) \
    X(SE_M_BITE                , "SE-M-BITE"                ) \
    X(SE_M_HEADBUTT            , "SE-M-HEADBUTT"            ) \
    X(SE_M_SURF                , "SE-M-SURF"                ) \
    X(SE_M_HYDRO_PUMP          , "SE-M-HYDRO-PUMP"          ) \
    X(SE_M_WHIRLPOOL           , "SE-M-WHIRLPOOL"           ) \
    X(SE_M_HORN_ATTACK         , "SE-M-HORN-ATTACK"         ) \
    X(SE_M_TAIL_WHIP           , "SE-M-TAIL-WHIP"           ) \
    X(SE_M_MIST                , "SE-M-MIST"                ) \
    X(SE_M_POISON_POWDER       , "SE-M-POISON-POWDER"       ) \
    X(SE_M_BIND                , "SE-M-BIND"                ) \
    X(SE_M_DRAGON_RAGE         , "SE-M-DRAGON-RAGE"         ) \
    X(SE_M_SING                , "SE-M-SING"                ) \
    X(SE_M_PERISH_SONG         , "SE-M-PERISH-SONG"         ) \
    X(SE_M_PAY_DAY             , "SE-M-PAY-DAY"             ) \
    X(SE_M_DIG                 , "SE-M-DIG"                 ) \
    X(SE_M_DIZZY_PUNCH         , "SE-M-DIZZY-PUNCH"         ) \
    X(SE_M_SELF_DESTRUCT       , "SE-M-SELF-DESTRUCT"       ) \
    X(SE_M_EXPLOSION           , "SE-M-EXPLOSION"           ) \
    X(SE_M_ABSORB_2            , "SE-M-ABSORB-2"            ) \
    X(SE_M_ABSORB              , "SE-M-ABSORB"              ) \
    X(SE_M_SCREECH             , "SE-M-SCREECH"             ) \
    X(SE_M_BUBBLE_BEAM         , "SE-M-BUBBLE-BEAM"         ) \
    X(SE_M_BUBBLE_BEAM2        , "SE-M-BUBBLE-BEAM2"        ) \
    X(SE_M_SUPERSONIC          , "SE-M-SUPERSONIC"          ) \
    X(SE_M_BELLY_DRUM          , "SE-M-BELLY-DRUM"          ) \
    X(SE_M_METRONOME           , "SE-M-METRONOME"           ) \
    X(SE_M_BONEMERANG          , "SE-M-BONEMERANG"          ) \
    X(SE_M_LICK                , "SE-M-LICK"                ) \
    X(SE_M_PSYBEAM             , "SE-M-PSYBEAM"             ) \
    X(SE_M_FAINT_ATTACK        , "SE-M-FAINT-ATTACK"        ) \
    X(SE_M_SWORDS_DANCE        , "SE-M-SWORDS-DANCE"        ) \
    X(SE_M_LEER                , "SE-M-LEER"                ) \
    X(SE_M_SWAGGER             , "SE-M-SWAGGER"             ) \
    X(SE_M_SWAGGER2            , "SE-M-SWAGGER2"            ) \
    X(SE_M_HEAL_BELL           , "SE-M-HEAL-BELL"           ) \
    X(SE_M_CONFUSE_RAY         , "SE-M-CONFUSE-RAY"         ) \
    X(SE_M_SNORE               , "SE-M-SNORE"               ) \
    X(SE_M_BRICK_BREAK         , "SE-M-BRICK-BREAK"         ) \
    X(SE_M_GIGA_DRAIN          , "SE-M-GIGA-DRAIN"          ) \
    X(SE_M_PSYBEAM2            , "SE-M-PSYBEAM2"            ) \
    X(SE_M_SOLAR_BEAM          , "SE-M-SOLAR-BEAM"          ) \
    X(SE_M_PETAL_DANCE         , "SE-M-PETAL-DANCE"         ) \
    X(SE_M_TELEPORT            , "SE-M-TELEPORT"            ) \
    X(SE_M_MINIMIZE            , "SE-M-MINIMIZE"            ) \
    X(SE_M_SKETCH              , "SE-M-SKETCH"              ) \
    X(SE_M_SWIFT               , "SE-M-SWIFT"               ) \
    X(SE_M_REFLECT             , "SE-M-REFLECT"             ) \
    X(SE_M_BARRIER             , "SE-M-BARRIER"             ) \
    X(SE_M_DETECT              , "SE-M-DETECT"              ) \
    X(SE_M_LOCK_ON             , "SE-M-LOCK-ON"             ) \
    X(SE_M_MOONLIGHT           , "SE-M-MOONLIGHT"           ) \
    X(SE_M_CHARM               , "SE-M-CHARM"               ) \
    X(SE_M_CHARGE              , "SE-M-CHARGE"              ) \
    X(SE_M_STRENGTH            , "SE-M-STRENGTH"            ) \
    X(SE_M_HYPER_BEAM          , "SE-M-HYPER-BEAM"          ) \
    X(SE_M_WATERFALL           , "SE-M-WATERFALL"           ) \
    X(SE_M_REVERSAL            , "SE-M-REVERSAL"            ) \
    X(SE_M_ACID_ARMOR          , "SE-M-ACID-ARMOR"          ) \
    X(SE_M_SANDSTORM           , "SE-M-SANDSTORM"           ) \
    X(SE_M_TRI_ATTACK          , "SE-M-TRI-ATTACK"          ) \
    X(SE_M_TRI_ATTACK2         , "SE-M-TRI-ATTACK2"         ) \
    X(SE_M_ENCORE              , "SE-M-ENCORE"              ) \
    X(SE_M_ENCORE2             , "SE-M-ENCORE2"             ) \
    X(SE_M_BATON_PASS          , "SE-M-BATON-PASS"          ) \
    X(SE_M_MILK_DRINK          , "SE-M-MILK-DRINK"          ) \
    X(SE_M_ATTRACT             , "SE-M-ATTRACT"             ) \
    X(SE_M_ATTRACT2            , "SE-M-ATTRACT2"            ) \
    X(SE_M_MORNING_SUN         , "SE-M-MORNING-SUN"         ) \
    X(SE_M_FLATTER             , "SE-M-FLATTER"             ) \
    X(SE_M_SAND_TOMB           , "SE-M-SAND-TOMB"           ) \
    X(SE_M_GRASSWHISTLE        , "SE-M-GRASSWHISTLE"        ) \
    X(SE_M_SPIT_UP             , "SE-M-SPIT-UP"             ) \
    X(SE_M_DIVE                , "SE-M-DIVE"                ) \
    X(SE_M_EARTHQUAKE          , "SE-M-EARTHQUAKE"          ) \
    X(SE_M_TWISTER             , "SE-M-TWISTER"             ) \
    X(SE_M_SWEET_SCENT         , "SE-M-SWEET-SCENT"         ) \
    X(SE_M_YAWN                , "SE-M-YAWN"                ) \
    X(SE_M_SKY_UPPERCUT        , "SE-M-SKY-UPPERCUT"        ) \
    X(SE_M_STAT_INCREASE       , "SE-M-STAT-INCREASE"       ) \
    X(SE_M_HEAT_WAVE           , "SE-M-HEAT-WAVE"           ) \
    X(SE_M_UPROAR              , "SE-M-UPROAR"              ) \
    X(SE_M_HAIL                , "SE-M-HAIL"                ) \
    X(SE_M_COSMIC_POWER        , "SE-M-COSMIC-POWER"        ) \
    X(SE_M_TEETER_DANCE        , "SE-M-TEETER-DANCE"        ) \
    X(SE_M_STAT_DECREASE       , "SE-M-STAT-DECREASE"       ) \
    X(SE_M_HAZE                , "SE-M-HAZE"                ) \
    X(SE_M_HYPER_BEAM2         , "SE-M-HYPER-BEAM2"         ) \
    X(SE_RG_DOOR               , "SE-RG-DOOR"               ) \
    X(SE_RG_CARD_FLIP          , "SE-RG-CARD-FLIP"          ) \
    X(SE_RG_CARD_FLIPPING      , "SE-RG-CARD-FLIPPING"      ) \
    X(SE_RG_CARD_OPEN          , "SE-RG-CARD-OPEN"          ) \
    X(SE_RG_BAG_CURSOR         , "SE-RG-BAG-CURSOR"         ) \
    X(SE_RG_BAG_POCKET         , "SE-RG-BAG-POCKET"         ) \
    X(SE_RG_BALL_CLICK         , "SE-RG-BALL-CLICK"         ) \
    X(SE_RG_SHOP               , "SE-RG-SHOP"               ) \
    X(SE_RG_SS_ANNE_HORN       , "SE-RG-SS-ANNE-HORN"       ) \
    X(SE_RG_HELP_OPEN          , "SE-RG-HELP-OPEN"          ) \
    X(SE_RG_HELP_CLOSE         , "SE-RG-HELP-CLOSE"         ) \
    X(SE_RG_HELP_ERROR         , "SE-RG-HELP-ERROR"         ) \
    X(SE_RG_DEOXYS_MOVE        , "SE-RG-DEOXYS-MOVE"        ) \
    X(SE_RG_POKE_JUMP_SUCCESS  , "SE-RG-POKE-JUMP-SUCCESS"  ) \
    X(SE_RG_POKE_JUMP_FAILURE  , "SE-RG-POKE-JUMP-FAILURE"  ) \
    X(SE_PHONE_CALL            , "SE-PHONE-CALL"            ) \
    X(SE_PHONE_CLICK           , "SE-PHONE-CLICK"           ) \
    X(SE_ARENA_TIMEUP1         , "SE-ARENA-TIMEUP1"         ) \
    X(SE_ARENA_TIMEUP2         , "SE-ARENA-TIMEUP2"         ) \
    X(SE_PIKE_CURTAIN_CLOSE    , "SE-PIKE-CURTAIN-CLOSE"    ) \
    X(SE_PIKE_CURTAIN_OPEN     , "SE-PIKE-CURTAIN-OPEN"     ) \
    X(SE_SUDOWOODO_SHAKE       , "SE-SUDOWOODO-SHAKE"       ) \
    X(MUS_DUMMY                , "MUS-DUMMY"                ) \
    X(PH_TRAP_BLEND            , "PH-TRAP-BLEND"            ) \
    X(PH_TRAP_HELD             , "PH-TRAP-HELD"             ) \
    X(PH_TRAP_SOLO             , "PH-TRAP-SOLO"             ) \
    X(PH_FACE_BLEND            , "PH-FACE-BLEND"            ) \
    X(PH_FACE_HELD             , "PH-FACE-HELD"             ) \
    X(PH_FACE_SOLO             , "PH-FACE-SOLO"             ) \
    X(PH_CLOTH_BLEND           , "PH-CLOTH-BLEND"           ) \
    X(PH_CLOTH_HELD            , "PH-CLOTH-HELD"            ) \
    X(PH_CLOTH_SOLO            , "PH-CLOTH-SOLO"            ) \
    X(PH_DRESS_BLEND           , "PH-DRESS-BLEND"           ) \
    X(PH_DRESS_HELD            , "PH-DRESS-HELD"            ) \
    X(PH_DRESS_SOLO            , "PH-DRESS-SOLO"            ) \
    X(PH_FLEECE_BLEND          , "PH-FLEECE-BLEND"          ) \
    X(PH_FLEECE_HELD           , "PH-FLEECE-HELD"           ) \
    X(PH_FLEECE_SOLO           , "PH-FLEECE-SOLO"           ) \
    X(PH_KIT_BLEND             , "PH-KIT-BLEND"             ) \
    X(PH_KIT_HELD              , "PH-KIT-HELD"              ) \
    X(PH_KIT_SOLO              , "PH-KIT-SOLO"              ) \
    X(PH_PRICE_BLEND           , "PH-PRICE-BLEND"           ) \
    X(PH_PRICE_HELD            , "PH-PRICE-HELD"            ) \
    X(PH_PRICE_SOLO            , "PH-PRICE-SOLO"            ) \
    X(PH_LOT_BLEND             , "PH-LOT-BLEND"             ) \
    X(PH_LOT_HELD              , "PH-LOT-HELD"              ) \
    X(PH_LOT_SOLO              , "PH-LOT-SOLO"              ) \
    X(PH_GOAT_BLEND            , "PH-GOAT-BLEND"            ) \
    X(PH_GOAT_HELD             , "PH-GOAT-HELD"             ) \
    X(PH_GOAT_SOLO             , "PH-GOAT-SOLO"             ) \
    X(PH_THOUGHT_BLEND         , "PH-THOUGHT-BLEND"         ) \
    X(PH_THOUGHT_HELD          , "PH-THOUGHT-HELD"          ) \
    X(PH_THOUGHT_SOLO          , "PH-THOUGHT-SOLO"          ) \
    X(PH_CHOICE_BLEND          , "PH-CHOICE-BLEND"          ) \
    X(PH_CHOICE_HELD           , "PH-CHOICE-HELD"           ) \
    X(PH_CHOICE_SOLO           , "PH-CHOICE-SOLO"           ) \
    X(PH_MOUTH_BLEND           , "PH-MOUTH-BLEND"           ) \
    X(PH_MOUTH_HELD            , "PH-MOUTH-HELD"            ) \
    X(PH_MOUTH_SOLO            , "PH-MOUTH-SOLO"            ) \
    X(PH_FOOT_BLEND            , "PH-FOOT-BLEND"            ) \
    X(PH_FOOT_HELD             , "PH-FOOT-HELD"             ) \
    X(PH_FOOT_SOLO             , "PH-FOOT-SOLO"             ) \
    X(PH_GOOSE_BLEND           , "PH-GOOSE-BLEND"           ) \
    X(PH_GOOSE_HELD            , "PH-GOOSE-HELD"            ) \
    X(PH_GOOSE_SOLO            , "PH-GOOSE-SOLO"            ) \
    X(PH_STRUT_BLEND           , "PH-STRUT-BLEND"           ) \
    X(PH_STRUT_HELD            , "PH-STRUT-HELD"            ) \
    X(PH_STRUT_SOLO            , "PH-STRUT-SOLO"            ) \
    X(PH_CURE_BLEND            , "PH-CURE-BLEND"            ) \
    X(PH_CURE_HELD             , "PH-CURE-HELD"             ) \
    X(PH_CURE_SOLO             , "PH-CURE-SOLO"             ) \
    X(PH_NURSE_BLEND           , "PH-NURSE-BLEND"           ) \
    X(PH_NURSE_HELD            , "PH-NURSE-HELD"            ) \
    X(PH_NURSE_SOLO            , "PH-NURSE-SOLO"            ) \


// Create BGM list
#define X(songId, name) static const u8 sBGMName_##songId[] = _(name);
SOUND_LIST_BGM
#undef X

#define X(songId, name) sBGMName_##songId,
static const u8 *const gBGMNames[] =
{
SOUND_LIST_BGM
};
#undef X

// Create SE list
#define X(songId, name) static const u8 sSEName_##songId[] = _(name);
SOUND_LIST_SE
#undef X

#define X(songId, name) sSEName_##songId,
static const u8 *const gSENames[] =
{
SOUND_LIST_SE
};
#undef X

// *******************************
// Actions BerryFunctions

static void DebugAction_BerryFunctions_ClearAll(u8 taskId)
{
    u8 i;

    for (i = 0; i < OBJECT_EVENTS_COUNT; i++)
    {
        if (gObjectEvents[i].movementType == MOVEMENT_TYPE_BERRY_TREE_GROWTH)
        {
            RemoveBerryTree(GetObjectEventBerryTreeId(i));
            SetBerryTreeJustPicked(gObjectEvents[i].localId, gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup);
        }
    }

    ScriptContext_Enable();
    Debug_DestroyMenu_Full(taskId);
}

static void DebugAction_BerryFunctions_Ready(u8 taskId)
{
    u8 i;
    struct BerryTree *tree;

    for (i = 0; i < OBJECT_EVENTS_COUNT; i++)
    {
        if (gObjectEvents[i].movementType == MOVEMENT_TYPE_BERRY_TREE_GROWTH)
        {
            tree = &gSaveBlock1Ptr->berryTrees[GetObjectEventBerryTreeId(i)];
            if (tree->stage != BERRY_STAGE_NO_BERRY)
            {
                tree->stage = BERRY_STAGE_BERRIES - 1;
                BerryTreeGrow(tree);
            }
        }
    }

    ScriptContext_Enable();
    Debug_DestroyMenu_Full(taskId);
}

static void DebugAction_BerryFunctions_NextStage(u8 taskId)
{
    u8 i;
    struct BerryTree *tree;

    for (i = 0; i < OBJECT_EVENTS_COUNT; i++)
    {
        if (gObjectEvents[i].movementType == MOVEMENT_TYPE_BERRY_TREE_GROWTH)
        {
            tree = &gSaveBlock1Ptr->berryTrees[GetObjectEventBerryTreeId(i)];
            BerryTreeGrow(tree);
        }
    }

    ScriptContext_Enable();
    Debug_DestroyMenu_Full(taskId);
}

static void DebugAction_BerryFunctions_Pests(u8 taskId)
{
    u8 i;

    if (!OW_BERRY_PESTS)
    {
        Debug_DestroyMenu_Full_Script(taskId, Debug_BerryPestsDisabled);
        return;
    }

    for (i = 0; i < OBJECT_EVENTS_COUNT; i++)
    {
        if (gObjectEvents[i].movementType == MOVEMENT_TYPE_BERRY_TREE_GROWTH)
        {
            if (gSaveBlock1Ptr->berryTrees[GetObjectEventBerryTreeId(i)].stage != BERRY_STAGE_PLANTED)
                gSaveBlock1Ptr->berryTrees[GetObjectEventBerryTreeId(i)].pests = TRUE;
        }
    }

    ScriptContext_Enable();
    Debug_DestroyMenu_Full(taskId);
}

static void DebugAction_BerryFunctions_Weeds(u8 taskId)
{
    u8 i;

    if (!OW_BERRY_WEEDS)
    {
        Debug_DestroyMenu_Full_Script(taskId, Debug_BerryWeedsDisabled);
        return;
    }

    for (i = 0; i < OBJECT_EVENTS_COUNT; i++)
    {
        if (gObjectEvents[i].movementType == MOVEMENT_TYPE_BERRY_TREE_GROWTH)
        {
            gSaveBlock1Ptr->berryTrees[GetObjectEventBerryTreeId(i)].weeds = TRUE;
        }
    }

    ScriptContext_Enable();
    Debug_DestroyMenu_Full(taskId);
}

// *******************************
// Actions Party/Boxes

static void DebugAction_Party_HealParty(u8 taskId)
{
    PlaySE(SE_USE_ITEM);
    HealPlayerParty();
    ScriptContext_Enable();
    Debug_DestroyMenu_Full(taskId);
}

static void DebugAction_Party_ClearParty(u8 taskId)
{
    ZeroPlayerPartyMons();
    ScriptContext_Enable();
    Debug_DestroyMenu_Full(taskId);
}

enum DebugTrainerIds
{
    DEBUG_TRAINER_PLAYER,
    DEBUG_TRAINER_AI,
    DEBUG_TRAINERS_COUNT
};

const struct Trainer sDebugTrainers[DIFFICULTY_COUNT][DEBUG_TRAINERS_COUNT] =
{
#include "data/debug_trainers.h"
};

const struct Trainer* GetDebugAiTrainer(void)
{
    return &sDebugTrainers[DIFFICULTY_NORMAL][DEBUG_TRAINER_AI];
}

static void DebugAction_Party_SetParty(u8 taskId)
{
    ZeroPlayerPartyMons();
    CreateNPCTrainerPartyFromTrainer(gPlayerParty, &sDebugTrainers[DIFFICULTY_NORMAL][DEBUG_TRAINER_PLAYER], TRUE, BATTLE_TYPE_TRAINER);
    ScriptContext_Enable();
    Debug_DestroyMenu_Full(taskId);
}

static void DebugAction_Party_BattleSingle(u8 taskId)
{
    ZeroPlayerPartyMons();
    ZeroEnemyPartyMons();
    CreateNPCTrainerPartyFromTrainer(gPlayerParty, &sDebugTrainers[DIFFICULTY_NORMAL][DEBUG_TRAINER_PLAYER], TRUE, BATTLE_TYPE_TRAINER);
    CreateNPCTrainerPartyFromTrainer(gEnemyParty, GetDebugAiTrainer(), FALSE, BATTLE_TYPE_TRAINER);

    gBattleTypeFlags = BATTLE_TYPE_TRAINER;
    gDebugAIFlags = sDebugTrainers[DIFFICULTY_NORMAL][DEBUG_TRAINER_AI].aiFlags;
    gIsDebugBattle = TRUE;
    gBattleEnvironment = BattleSetup_GetEnvironmentId();
    CalculateEnemyPartyCount();
    BattleSetup_StartTrainerBattle_Debug();
    Debug_DestroyMenu_Full(taskId);
}

void CheckEWRAMCounters(struct ScriptContext *ctx)
{
    ConvertIntToDecimalStringN(gStringVar1, gFollowerSteps, STR_CONV_MODE_LEFT_ALIGN, 5);
    ConvertIntToDecimalStringN(gStringVar2, gChainFishingDexNavStreak, STR_CONV_MODE_LEFT_ALIGN, 5);
}
