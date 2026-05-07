#include "protocol.h"
#include <string.h>
#include <strings.h>

/* ============================================================
   CONVERSIONS ENUM ↔ STRING
   (Seules fonctions dans protocol.c — les autres sont dans utils.c)
   ============================================================ */

const char* category_to_string(question_category_t cat) {
    switch (cat) {
        case CAT_GENERAL:   return "general";
        case CAT_SCIENCE:   return "science";
        case CAT_HISTORY:   return "history";
        case CAT_GEOGRAPHY: return "geography";
        case CAT_MOVIES:    return "movies";
        case CAT_MUSIC:     return "music";
        case CAT_SPORTS:    return "sports";
        case CAT_TECH:      return "tech";
        case CAT_MIXED:     return "mixed";
        default:            return "unknown";
    }
}

const char* mode_to_string(game_mode_t mode) {
    switch (mode) {
        case MODE_CLASSIC:  return "Classic";
        case MODE_SPEED:    return "Speed";
        case MODE_SURVIVAL: return "Survival";
        case MODE_TEAM:     return "Team";
        case MODE_BLITZ:    return "Blitz";
        case MODE_KNOCKOUT: return "Knockout";
        default:            return "Unknown";
    }
}

const char* phase_to_string(game_phase_t phase) {
    switch (phase) {
        case PHASE_LOBBY:        return "Lobby";
        case PHASE_COUNTDOWN:    return "Countdown";
        case PHASE_QUESTION:     return "Question";
        case PHASE_BUZZ:         return "Buzz";
        case PHASE_ANSWER:       return "Answer";
        case PHASE_RESULTS:      return "Results";
        case PHASE_INTERMISSION: return "Intermission";
        case PHASE_END:          return "End";
        default:                 return "Unknown";
    }
}

question_category_t string_to_category(const char *str) {
    if (!str) return CAT_MIXED;
    
    if (strcasecmp(str, "General") == 0)   return CAT_GENERAL;
    if (strcasecmp(str, "Science") == 0)   return CAT_SCIENCE;
    if (strcasecmp(str, "History") == 0)   return CAT_HISTORY;
    if (strcasecmp(str, "Geography") == 0) return CAT_GEOGRAPHY;
    if (strcasecmp(str, "Movies") == 0)    return CAT_MOVIES;
    if (strcasecmp(str, "Music") == 0)     return CAT_MUSIC;
    if (strcasecmp(str, "Sports") == 0)    return CAT_SPORTS;
    if (strcasecmp(str, "Tech") == 0)      return CAT_TECH;
    
    return CAT_MIXED;
}

game_mode_t string_to_mode(const char *str) {
    if (!str) return MODE_CLASSIC;
    
    if (strcasecmp(str, "Speed") == 0)     return MODE_SPEED;
    if (strcasecmp(str, "Survival") == 0)  return MODE_SURVIVAL;
    if (strcasecmp(str, "Team") == 0)      return MODE_TEAM;
    if (strcasecmp(str, "Blitz") == 0)     return MODE_BLITZ;
    if (strcasecmp(str, "Knockout") == 0)  return MODE_KNOCKOUT;
    
    return MODE_CLASSIC;
}