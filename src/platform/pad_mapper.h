// Controller mapping view shared by the native input layer and the game options screen.
#pragma once
#include <array>
#include <string>

extern bool ja2n_pad_mapper_at_startup;

struct Ja2nPadMapperView {
  static constexpr int rows = 14;
  static constexpr int close_x = 512, close_y = 28, close_w = 96, close_h = 28;
  struct Row { std::string input, binding; };
  std::array<Row, rows> bindings;
  std::string controller, guid;
  const char *status;
  int selected, first, total;
  bool rb, modified;
};

void ja2n_pad_mapper_open(int x, int y);
void ja2n_pad_mapper_close();
bool ja2n_pad_mapper_active();
bool ja2n_pad_mapper_view(Ja2nPadMapperView &view); // true once for each visual change
