#ifndef TYPES_H
#define TYPES_H

struct Point_2 {
  double x;
  double y;
};

struct Line_2 {
  Point_2 start;
  Point_2 end;
};

// Прямоугольник
struct Rectangle_2 {
  Point_2 bottom_left;
  Point_2 top_right;
};

struct Hatch_setting {
  double spacing; // Расстояние между линиями штриховки
  double angle;   // Угол наклона линий штриховки в градусах
};

#endif