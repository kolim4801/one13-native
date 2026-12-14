// Controller mapping view shared by the native input layer and the game options screen.
#pragma once
#include "coop.h"
#include "pad_mapper_layout.h"
#include <array>
#include <string>

extern bool ja2n_pad_mapper_at_startup;

enum class Ja2nPadMapperStatus {
  Clear, SwitchUnsaved, Saved, SaveFailed, Reloaded, ReloadFailed, Defaults,
  UnsupportedKey, CaptureKey, Disabled, Join, Connect, Assigned, Unassigned,
  PickPlayer, AssignmentBlocked, Reconnected, Count
};

struct Ja2nPadMapperMerc {
  int profile = -1;
  std::u16string name;
};

// The engine supplies the team when entering options from a running game.
struct Ja2nPadMapperTeam {
  std::vector<Ja2nPadMapperMerc> mercs;
  bool tactical = false;
  bool (*can_change)(int profile, bool tactical, bool *selected) = nullptr;
};

struct Ja2nPadMapperView {
  static constexpr int rows = JA2N_PAD_MAPPER_ROWS;
  struct Row { std::string input, binding; };
  std::array<Row, rows> bindings;
  struct MercRow { std::u16string name; int owner = 0; };
  std::array<MercRow, rows> mercs;
  enum class SlotState { Free, Connected, Disconnected };
  struct Slot {
    SlotState state = SlotState::Free;
    int mercs = 0;
  };
  std::array<Slot, ja2n::coop::kMaxPlayers> slots;
  std::string controller, guid, reconnect_controller;
  std::u16string reconnect_confirm, reconnect_cancel;
  Ja2nPadMapperStatus status;
  Ja2nPadMapperAction pressed;
  int player, selected, first, total, holder;
  bool rb, modified, capture_key, coop, awaiting_join;
  bool team_available, team_open, can_assign, can_unassign;
  int destination;
  int reconnect_player = 0;
  unsigned reconnect_slots = 0;
  bool awaiting_reconnect = false;
};

Ja2nPadMapperTeam ja2n_coop_mapper_team(bool tactical);
void ja2n_pad_mapper_open(int x, int y, Ja2nPadMapperTeam team = {});
void ja2n_pad_mapper_close();
bool ja2n_pad_mapper_active();
bool ja2n_pad_mapper_reconnect_requested();
bool ja2n_pad_mapper_view(Ja2nPadMapperView &view); // true once for each visual change
