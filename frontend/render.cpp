#include "frontend/render.h"
#include <GL/glut.h>
#include <iostream>

// Статические переменные
Rectangle_2 Renderer::rectangle_;
std::vector<Line_2> Renderer::lines_;

void Renderer::initialize(int argc, char **argv) {
  glutInit(&argc, argv);
  glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
  glutInitWindowSize(800, 600);
  glutInitWindowPosition(100, 100);
  glutCreateWindow("Rectangle with Hatch Lines");

  glClearColor(1.0, 1.0, 1.0, 1.0); // Белый фон
  glMatrixMode(GL_PROJECTION);
  glLoadIdentity();

  // Настройка ортографической проекции
  // Автоматическое масштабирование под данные
  if (!lines_.empty() ||
      (rectangle_.top_right.x != 0 && rectangle_.top_right.y != 0)) {
    double margin = 10.0;
    double min_x = rectangle_.bottom_left.x;
    double max_x = rectangle_.top_right.x;
    double min_y = rectangle_.bottom_left.y;
    double max_y = rectangle_.top_right.y;

    // Учитываем линии при вычислении границ
    for (const auto &line : lines_) {
      min_x = std::min(min_x, std::min(line.start.x, line.end.x));
      max_x = std::max(max_x, std::max(line.start.x, line.end.x));
      min_y = std::min(min_y, std::min(line.start.y, line.end.y));
      max_y = std::max(max_y, std::max(line.start.y, line.end.y));
    }

    gluOrtho2D(min_x - margin, max_x + margin, min_y - margin, max_y + margin);
  } else {
    gluOrtho2D(0, 100, 0, 100); // По умолчанию
  }

  glutDisplayFunc(display);
}

void Renderer::setRectangle(const Rectangle_2 &rect) { rectangle_ = rect; }

void Renderer::setLines(const std::vector<Line_2> &lines) { lines_ = lines; }

void Renderer::run() { glutMainLoop(); }

void Renderer::display() {
  glClear(GL_COLOR_BUFFER_BIT);

  // Рисуем прямоугольник
  drawRectangle();

  // Рисуем линии
  drawLines();

  glutSwapBuffers();
}

void Renderer::drawRectangle() {
  glColor3f(0.0, 0.0, 1.0); // Синий цвет для прямоугольника
  glLineWidth(2.0);

  glBegin(GL_LINE_LOOP);
  glVertex2d(rectangle_.bottom_left.x, rectangle_.bottom_left.y);
  glVertex2d(rectangle_.top_right.x, rectangle_.bottom_left.y);
  glVertex2d(rectangle_.top_right.x, rectangle_.top_right.y);
  glVertex2d(rectangle_.bottom_left.x, rectangle_.top_right.y);
  glEnd();
}

void Renderer::drawLines() {
  glColor3f(1.0, 0.0, 0.0); // Красный цвет для линий
  glLineWidth(1.0);

  glBegin(GL_LINES);
  for (const auto &line : lines_) {
    glVertex2d(line.start.x, line.start.y);
    glVertex2d(line.end.x, line.end.y);
  }
  glEnd();
}