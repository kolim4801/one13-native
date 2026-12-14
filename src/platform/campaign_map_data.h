#ifndef JA2_CAMPAIGN_MAP_DATA_H
#define JA2_CAMPAIGN_MAP_DATA_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

enum { JA2_TOWN_GRID = 16, JA2_TOWN_SLOTS = 50, JA2_TOWN_NAME_BYTES = 4 * 32 };
enum { JA2_MAP_TERRAIN_EDGE = 12, JA2_MAP_TERRAIN_LAST = 24 };

typedef struct {
    char name[JA2_TOWN_NAME_BYTES];
    int x, y;
    bool militia;
} Ja2TownDefinition;

typedef struct {
    Ja2TownDefinition town[JA2_TOWN_SLOTS];
    uint8_t sector[JA2_TOWN_GRID * JA2_TOWN_GRID];
} Ja2CampaignTowns;

bool ja2_campaign_towns_parse(const char *towns, const char *names, Ja2CampaignTowns *out);

typedef struct {
    uint8_t north, east, south, west, through, rating;
} Ja2SectorTravel;

bool ja2_campaign_travel_parse(const char *text, Ja2SectorTravel out[JA2_TOWN_GRID * JA2_TOWN_GRID]);

#ifdef __cplusplus
}
#endif
#endif
