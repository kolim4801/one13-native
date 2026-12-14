#include "campaign_map_data.h"
#include "ja2c_json.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>

static size_t append_grid(char *text, size_t offset, const char *name,
                          int rows, int cols, bool ratings)
{
    offset += sprintf(text + offset, "\"%s\":[", name);
    for (int y = 0; y < rows; ++y) {
        offset += sprintf(text + offset, "%s[", y ? "," : "");
        for (int x = 0; x < cols; ++x) {
            const bool edge = (rows == 17 && (y == 0 || y == 16)) ||
                (cols == 17 && (x == 0 || x == 16));
            const char *cell = ratings ? "7" : edge ? "\"E\"" :
                (y == 14 && x == 14) ? "\"X\"" : "\"R\"";
            offset += sprintf(text + offset, "%s%s", x ? "," : "", cell);
        }
        offset += sprintf(text + offset, "]");
    }
    return offset + sprintf(text + offset, "]");
}

static void check_travel(void)
{
    char text[8192] = "{";
    size_t pos = append_grid(text, 1, "traverseWE", 16, 17, false);
    text[pos++] = ',';
    pos = append_grid(text, pos, "traverseNS", 17, 16, false);
    text[pos++] = ',';
    pos = append_grid(text, pos, "traverseThrough", 16, 16, false);
    text[pos++] = ',';
    pos = append_grid(text, pos, "travelRatings", 16, 16, true);
    strcpy(text + pos, "}");
    Ja2SectorTravel travel[256];
    assert(ja2_campaign_travel_parse(text, travel));
    assert(travel[222].south == 0 && travel[238].north == 0);
    assert(travel[237].east == 0 && travel[238].west == 0);
    assert(travel[0].north == JA2_MAP_TERRAIN_EDGE && travel[0].west == JA2_MAP_TERRAIN_EDGE);
    assert(travel[238].through == 0 && travel[238].rating == 7);
    char *outer = strstr(text, "\"E\"");
    outer[1] = 'R';
    assert(!ja2_campaign_travel_parse(text, travel));
    assert(travel[0].west == JA2_MAP_TERRAIN_EDGE);
}

int main(void)
{
    const char *names = "[\"\", \"Town // centre\", \"Harbour\"]";
    const char *towns =
        "/* campaign cities */ [\n"
        "// moved town\n"
        "{\"townId\":1,\"sectors\":[\"O15\",\"N15\"],\"townPoint\":{\"x\":130,\"y\":150},"
        "\"isMilitiaTrainingAllowed\":false},"
        "{\"townId\":2,\"sectors\":[\"B13\",\"P16\"],\"townPoint\":{\"y\":20,\"x\":40},"
        "\"isMilitiaTrainingAllowed\":true}] // end";
    Ja2CampaignTowns parsed = {0};
    assert(ja2_campaign_towns_parse(towns, names, &parsed));
    assert(strcmp(parsed.town[1].name, "Town // centre") == 0);
    assert(parsed.town[1].x == 130 && parsed.town[1].y == 150 && !parsed.town[1].militia);
    assert(parsed.sector[238] == 1 && parsed.sector[222] == 1 && parsed.sector[8] == 0);
    assert(parsed.sector[255] == 2 && parsed.town[2].militia);
    assert(!ja2_campaign_towns_parse(
        "[{\"townId\":1,\"sectors\":[\"A9\",\"A9\"],\"townPoint\":{\"x\":90,\"y\":10},"
        "\"isMilitiaTrainingAllowed\":false}]", names, &parsed));
    assert(parsed.sector[238] == 1 && parsed.sector[8] == 0);
    assert(!ja2_json_parse(towns, NULL, 0));
    assert(!ja2_campaign_towns_parse(towns, "[\"\",\"Town\",\"Harbour\"] /* unfinished", &parsed));
    check_travel();
    return 0;
}
