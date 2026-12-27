#include "ja2c_json.h"
#include <stdio.h>
#include <string.h>

int main(int argc, char **argv)
{
    char err[256] = "";
    if (argc != 2) return 1;
    Ja2Json *root = ja2_json_parse_file(argv[1], err, sizeof(err));
    if (!root) { fprintf(stderr, "manifest: %s\n", err); return 1; }
    const Ja2Json *policy = ja2_json_get(root, "unified_pool_policy");
    const Ja2Json *paths = ja2_json_get(policy, "pinned_paths");
    const Ja2Json *campaigns = ja2_json_get(root, "campaigns");
    const Ja2Json *sections = ja2_json_get(root, "ub_option_sections");
    const char *bobby_keys[] = { "LINK_BOBBY", "BOBBY_SITE_ACCESSED" };
    int pinned = 0, ub_count = 0, failed = 0;
    for (size_t i = 0; i < sizeof(bobby_keys) / sizeof(bobby_keys[0]); ++i) {
        if (strcmp(ja2_json_str(sections, bobby_keys[i], ""), "Laptop Settings") != 0) {
            fprintf(stderr, "UB option %s must be in Laptop Settings\n", bobby_keys[i]);
            failed = 1;
        }
    }
    if (paths && paths->type == JA2J_ARR)
        for (size_t i = 0; i < paths->len; ++i)
            if (paths->items[i]->type == JA2J_STR && strcmp(paths->items[i]->sval, "TableData/Backgrounds.xml") == 0) pinned = 1;
    if (!pinned || !campaigns || campaigns->type != JA2J_ARR) failed = 1;
    if (campaigns && campaigns->type == JA2J_ARR)
        for (size_t i = 0; i < campaigns->len; ++i) {
            const Ja2Json *campaign = campaigns->items[i];
            if (strcmp(ja2_json_str(campaign, "engine", ""), "ja2-ub") != 0) continue;
            ++ub_count;
            const Ja2Json *options = ja2_json_get(campaign, "ub_options_overrides");
            for (size_t k = 0; k < sizeof(bobby_keys) / sizeof(bobby_keys[0]); ++k) {
                if (strcmp(ja2_json_str(options, bobby_keys[k], ""), "TRUE") != 0) {
                    fprintf(stderr, "UB campaign %s missing %s=TRUE\n",
                            ja2_json_str(campaign, "id", "(unknown)"), bobby_keys[k]);
                    failed = 1;
                }
            }
        }
    if (!pinned) fprintf(stderr, "Backgrounds.xml is not pinned\n");
    if (!ub_count) { fprintf(stderr, "no UB campaigns found\n"); failed = 1; }
    ja2_json_free(root);
    return failed;
}
