#ifndef GUARD_CONFIG_SUMMARY_SCREEN_H
#define GUARD_CONFIG_SUMMARY_SCREEN_H

// Settings
#define P_SUMMARY_SCREEN_MOVE_RELEARNER  TRUE   // If TRUE, shows an option for Pokémon to relearn moves on the summary screen moves page.
#define P_SUMMARY_SCREEN_NATURE_COLORS  TRUE    // If TRUE, nature-based stat boosts and reductions will be red and blue in the summary screen.
#define P_SUMMARY_MOVE_RELEARNER_FULL_PP FALSE   // If TRUE, the move relearner in the summary screen restores relearned moves' PP to full.
#define P_SUMMARY_SCREEN_RENAME          TRUE   // If TRUE, an option to change Pokémon nicknames replaces the cancel prompt on the summary screen info page.
#define P_SUMMARY_SCREEN_IV_EV_INFO      TRUE  // If TRUE, will allow player to cycle through the Stats, IVs, and EVs in the summary screen skills page.
#define P_SUMMARY_SCREEN_IV_EV_BOX_ONLY  FALSE  // If TRUE, will allow player to cycle through the Stats, IVs, and EVs in the summary screen skills page, but only in the PC storage box.
#define P_SUMMARY_SCREEN_IV_EV_TILESET   TRUE  // If TRUE, loads an alternate tileset to allow changing the "STATS" label in the summary screen skills page. Note: if it's still loading the alternate tileset after changing this and recompiling, you may need a `make clean` before compilation.
#define P_SUMMARY_SCREEN_IV_EV_VALUES    TRUE  // If TRUE, will show the actual IV value instead of the letter grade.


#define P_SUMMARY_SCREEN_EXPAND_ABILITY_DESCRIPTION TRUE //If TRUE, the ability description will be expanded to show the full description of the ability instead of just one line.
#define P_SUMMARY_SCREEN_EXPAND_MOVE_DESCRIPTION TRUE //If TRUE, the ability description will be expanded to show the full description of the move instead of just one line.
#define P_SUMMARY_SCREEN_ABILITY_DESCRIPTION_FONT_CHANGE TRUE //If TRUE && P_SUMMARY_SCREEN_EXPAND_ABILITY_DESCRIPTION = FALSE, the ability desc font will change to make one line desc somewhat longer.
#define DESCRIPTION_FONT_CHANGE_VALUE 7 //7 By Default.

#define MAX_ABILITY_DESCRIPTION_LENGTH 96 //The maximum length of the ability description string.
#define MAX_ABILITY_DESCRIPTION_WIDTH  149 //The maximum width of the ability description string.
#define MAX_MOVE_DESCRIPTION_LENGTH    96 //The maximum length of the move description string.
#define MAX_MOVE_DESCRIPTION_WIDTH     159 //The maximum length of the move description string.

#define P_SUMMARY_SCREEN_ABILITY_COLOR    TRUE //If TRUE, the ability description will be have to its color changes if its a Hidden Ability.
#define P_SUMMARY_SCREEN_BACKGROUND_COLOR TRUE //If TRUE, the background color of the summary screen will be changed when the mon is shiny.
#define ABILITY_COLOR_VALUE               2 //The color of the ability name. Defaults to Red.
#define BACKGROUND_COLOR_VALUE            2 //The color of the background. Defaults to Gold.

#define P_SUMMARY_SCREEN_SHOW_CONTEST_MOVES  FALSE //If FALSE, the contest moves page will be hidden in the summary screen.


/* 
LETTER GRADE GUIDE:

    F = 0
    D = 1 - 15
    C = 16 - 25
    B = 26 - 29
    A = 30
    S = 31

Info taken from https://bulbapedia.bulbagarden.net/wiki/Stats_judge.
*/
#define P_SUMMARY_SCREEN_IV_ONLY         FALSE  // If TRUE, will only show IV info in the summary screen.
#define P_SUMMARY_SCREEN_EV_ONLY         FALSE  // If TRUE, will only show EV info in the summary screen.

// Flags
#define P_FLAG_SUMMARY_SCREEN_IV_EV_INFO 0      // If this flag is set, will allow player to cycle through the Stats, IVs, and EVs in the summary screen skills page. Note: if P_SUMMARY_SCREEN_IV_EV_INFO is TRUE, this flag does nothing.

#define P_SUMMARY_SCREEN_NEW_TYPE_ICONS TRUE //If TRUE, the new type icons will be used in the summary screen, TRUE by default.
#define P_SUMMARY_SCREEN_NEW_TERA_TYPE_ICONS TRUE //If TRUE, the new tera type icons will be used in the summary screen.


#endif // GUARD_CONFIG_SUMMARY_SCREEN_H
