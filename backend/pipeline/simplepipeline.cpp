#include "backend/pipeline/simplepipeline.h"
#include <cmath>
#include <limits>

/**
 * @brief Генерирует линии штриховки согласно алгоритму SimplePipeline
 *
 * @details Алгоритм работает в три этапа:
 * 1. Вычисление шага между линиями в координатах X и Y
 * 2. Определение начальных и конечных точек для итераций
 * 3. Генерация линий с обрезкой по границам прямоугольника
 *
 * Особые случаи:
 * - Угол 0° или 180°: горизонтальные линии с шагом по Y
 * - Угол 90°: вертикальные линии с шагом по X
 * - Другие углы: наклонные линии с корректным шагом и обрезкой
 *
 * @return Вектор линий штриховки, обрезанных по границам прямоугольника
 */
std::vector<Line_2> SimplePipeline::generate_hatch_lines() const {
  std::vector<Line_2> lines;

  double spacing = hatch.spacing; ///< Шаг между линиями
  double angle = hatch.angle;     ///< Угол наклона в градусах

  // Преобразование угла в радианы
  double radians = angle * 3.14159265358979323846 / 180.0;
  double cos_angle = cos(radians);
  double sin_angle = sin(radians);

  // Вычисление границ прямоугольника
  double x_min = rectangle.bottom_left.x;
  double y_min = rectangle.bottom_left.y;
  double x_max = rectangle.top_right.x;
  double y_max = rectangle.top_right.y;

  double height = y_max - y_min; ///< Высота прямоугольника

  // Вычисление шага в координатах X и Y
  double spacing_x; ///< Шаг между линиями в направлении X
  double spacing_y; ///< Шаг между линиями в направлении Y

  if (angle == 90) {
    // Вертикальные линии - шаг только по X
    spacing_x = spacing;
    spacing_y = std::numeric_limits<double>::max();
  } else if (angle == 0 || angle == 180) {
    // Горизонтальные линии - шаг только по Y
    spacing_x = std::numeric_limits<double>::max();
    spacing_y = spacing;
  } else {
    // Наклонные линии - вычисляем шаг по тригонометрии
    spacing_x = fabs(spacing / sin_angle);
    spacing_y = fabs(spacing / cos_angle);
  }

  // Определение диапазона для итераций по X
  double x_start; ///< Начальная координата X для генерации линий
  double x_end;   ///< Конечная координата X для генерации линий

  if (angle < 90) {
    x_start = x_min - height / tan(radians);
    x_end = x_max;
  } else if (angle > 90 && angle < 180) {
    x_start = x_min;
    x_end = x_max + fabs(height / tan(radians));
  } else if (angle == 90) {
    x_start = x_min;
    x_end = x_max;
  }

  // Генерация наклонных линий (угол не 0° и не 180°)
  if (angle != 0 && angle != 180) {
    for (double x = x_start; x <= x_end; x += spacing_x) {
      Point_2 p1, p2;         ///< Исходные точки линии
      Point_2 new_p1, new_p2; ///< Обрезанные точки линии

      // Создание линии, проходящей через весь прямоугольник
      p1.x = x;
      p1.y = y_min;
      p2.x = x + height / tan(radians);
      p2.y = y_max;

      new_p1 = p1;
      new_p2 = p2;

      // Пропуск линий полностью вне прямоугольника
      if (p1.x < x_min && p2.x < x_min) {
        continue;
      }
      if (p1.x > x_max && p2.x > x_max) {
        continue;
      }

      // Обрезка левой границы
      if (p1.x < x_min) {
        new_p1.y = y_min + height * (x_min - p1.x) / (p2.x - p1.x);
        new_p1.x = x_min;
      } else if (p1.x > x_max) {
        new_p1.y = y_min + height * (p1.x - x_max) / (p1.x - p2.x);
        new_p1.x = x_max;
      }

      // Обрезка правой границы
      if (p2.x < x_min) {
        new_p2.y = y_min + height * (p1.x - x_min) / (p1.x - p2.x);
        new_p2.x = x_min;
      } else if (p2.x > x_max) {
        new_p2.y = y_min + height * (x_max - p1.x) / (p2.x - p1.x);
        new_p2.x = x_max;
      }

      lines.push_back({new_p1, new_p2});
    }
  }
  // Генерация горизонтальных линий (угол 0° или 180°)
  else if (angle == 0 || angle == 180) {
    for (double y = y_min + spacing_y; y < y_max; y += spacing_y) {
      Point_2 p1, p2;
      p1.x = x_min;
      p1.y = y;
      p2.x = x_max;
      p2.y = y;

      lines.push_back({p1, p2});
    }
  }

  return lines;
}