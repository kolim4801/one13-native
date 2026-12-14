// JA2 native port: use the tactical engine's known structures and original actions.
#ifndef JA2_TACTICAL_FIELD_GAME_H
#define JA2_TACTICAL_FIELD_GAME_H

#include "tactical_field.h"

struct SOLDIERTYPE;

struct TacticalField {
    Ja2FieldIdentity identity{};
    Ja2FieldStatus status = JA2_FIELD_HIDDEN;
    int ap = 0;
};

TacticalField ja2_tactical_field_hover(SOLDIERTYPE *actor, bool can_act);
TacticalField ja2_tactical_field_traversal(SOLDIERTYPE *actor, bool can_act, int32_t grid);
TacticalField ja2_tactical_field_nearest_talk(SOLDIERTYPE *actor, bool can_act);
TacticalField ja2_tactical_field_talk_at(SOLDIERTYPE *actor, bool can_act, int32_t grid, int x, int y);
TacticalField ja2_tactical_field_context(SOLDIERTYPE *actor, bool can_act, const Ja2FieldIdentity &preferred);
TacticalField ja2_tactical_field_context_at(SOLDIERTYPE *actor, bool can_act, int32_t grid);
TacticalField ja2_tactical_field_inspect(SOLDIERTYPE *actor, bool can_act, const Ja2FieldIdentity &identity);
bool ja2_tactical_field_use(SOLDIERTYPE *actor, const Ja2FieldIdentity &identity);

#endif
