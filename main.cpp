#include "backend/pipeline/simplepipeline.h"
#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>

// Условная компиляция графического интерфейса
#ifdef WITH_GRAPHICS
#include "frontend/render.h"
#endif

#define DEFAULT_ANGLE 171
#define DEFAULT_STEP 2

// Функция для вывода справки
void print_help(const char *program_name) {
  std::cout << "Usage: " << program_name << " [options]\n";
  std::cout << "Options:\n";
  std::cout << "  --angle <value>   Set hatch angle in degrees (default: "
            << DEFAULT_ANGLE << ")\n";
  std::cout << "  --step <value>    Set hatch spacing (default: "
            << DEFAULT_STEP << ")\n";
  std::cout << "  --help            Show this help message\n";
}

// Функция для парсинга аргументов командной строки
bool parse_arguments(int argc, char **argv, double &angle, double &step,
                     bool &use_gui) {
  // Устанавливаем значения по умолчанию
  angle = DEFAULT_ANGLE;
  step = DEFAULT_STEP;
  use_gui = true;

  // Парсим аргументы
  for (int i = 1; i < argc; i++) {
    std::string arg = argv[i];

    if (arg == "--angle" && i + 1 < argc) {
      angle = atof(argv[++i]);
    } else if (arg == "--step" && i + 1 < argc) {
      step = atof(argv[++i]);
    } else if (arg == "--help") {
      print_help(argv[0]);
      return false;
    }
#ifdef WITH_GRAPHICS
    else if (arg == "--no-gui") {
      use_gui = false;
    }
#endif
    else {
      std::cerr << "Unknown option: " << arg << std::endl;
      std::cerr << "Use --help for usage information." << std::endl;
      return false;
    }
  }

  // Проверка валидности параметров
  if (step <= 0) {
    std::cerr << "Error: Step must be positive." << std::endl;
    return false;
  }

  return true;
}

int main(int argc, char **argv) {
  double angle, step;
  bool use_gui;

  // Парсим аргументы командной строки
  if (!parse_arguments(argc, argv, angle, step, use_gui)) {
    return 1;
  }

  // Запрашиваем координаты прямоугольника
  double x1, y1, x2, y2;
  std::cout << "Enter rectangle coordinates (x1 y1 x2 y2): ";
  std::cin >> x1 >> y1 >> x2 >> y2;

  // Проверяем, что координаты валидны
  if (x1 >= x2 || y1 >= y2) {
    std::cerr << "Error: Invalid rectangle coordinates. x2 must be greater "
                 "than x1, and y2 must be greater than y1."
              << std::endl;
    return 1;
  }

  std::cout << "ANGLE: " << angle << ", STEP: " << step << std::endl;
  std::cout << "RECTANGLE: (" << x1 << ", " << y1 << ") to (" << x2 << ", "
            << y2 << ")" << std::endl;

  Hatch_setting hatch = {step, angle};
  Rectangle_2 rect = {{x1, y1}, {x2, y2}};
  SimplePipeline pipeline(hatch, rect);
  std::vector<Line_2> hatch_lines = pipeline.generate_hatch_lines();
  std::cout << "Generated " << hatch_lines.size() << " hatch lines."
            << std::endl;

  for (const auto &line : hatch_lines) {
    std::cout << "Line from (" << line.start.x << ", " << line.start.y
              << ") to (" << line.end.x << ", " << line.end.y << ")"
              << std::endl;
  }

// Условная компиляция графического интерфейса
#ifdef WITH_GRAPHICS
  if (use_gui) {
    Renderer::setRectangle(rect);
    Renderer::setLines(hatch_lines);
    Renderer::initialize(argc, argv);
    Renderer::run();
  } else {
    std::cout << "Graphical output disabled by command line." << std::endl;
  }
#else
  std::cout << "Graphical frontend disabled at compile time." << std::endl;
#endif

  return 0;
}