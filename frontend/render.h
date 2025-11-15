#pragma once

#include "backend/types.h"
#include <vector>

class Renderer {
public:
  static void initialize(int argc, char **argv);
  static void setRectangle(const Rectangle_2 &rect);
  static void setLines(const std::vector<Line_2> &lines);
  static void run();

private:
  static Rectangle_2 rectangle_;
  static std::vector<Line_2> lines_;

  static void display();
  static void drawRectangle();
  static void drawLines();
};