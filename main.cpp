#include <GL/glut.h>
#include <bits/stdc++.h>
#include "Algorithm.h"

// |===========================================|
// |           Изначальные параметры           |
// |===========================================|

// база
Polynom* base = nullptr;
std::vector<bool> selected_flags;
int32_t selected_polynom1 = -1;
int32_t selected_polynom2 = -1;
std::vector<char> current_variables;

// размеры окна
const int32_t WINDOW_WIDTH = 1000;
const int32_t WINDOW_HEIGHT = 700;

// |===========================================|
// |         Вспомогательные структуры         |
// |===========================================|

// цвет
struct RGBA {
  long double r, g, b, a;
};

// кнопка
struct Button {
  std::string text;
  long double x, y;
  long double width, height;
  RGBA normal_color;
  RGBA hover_color;
  RGBA click_color;
  std::function<void()> action;
  bool is_hovered = false;
  bool is_clicked = false;
};

// диалоговое окно (для ошибки и прочего)
struct Dialog {
  std::string title;
  std::string message;
  std::vector<Button> buttons;
  bool is_visible = false;
  std::function<void()> on_close;
};

// вспомогательные переменные для взаимодействия с ГУИ
std::vector<Button> operation_buttons;
std::vector<Button> control_buttons;
bool input_mode = false;
std::string input_string;
int32_t input_cursor_pos = 0;
std::string status_message;
RGBA status_color = {1.0f, 1.0f, 1.0f, 1.0f};
int32_t scroll_offset = 0;
const int32_t max_visible_polynoms = 100;
Dialog error_dialog;
Dialog input_dialog;
Dialog confirmation_dialog;
Dialog result_dialog;
std::string current_operation;
std::vector<long double> input_values;
int32_t input_value_index = 0;
std::vector<int64_t> evaluationValues;

// переменные для хранения результатов операций (тмпшки)
Polynom* last_operation_result = nullptr;
std::pair<Polynom*, Polynom*> last_division_result;
std::string operation_message;

// |===========================================|
// |     Вспомогательные функции (логика)      |
// |===========================================|

// размер полинома
int32_t get_polynom_count() {
  int32_t cnt = 0;
  Polynom* current = base;
  while (current != nullptr) {
    cnt++;
    current = current->next;
  }
  return cnt;
}

// получить полином из базы полиномов по индексу
Polynom* get_polynom_by_index(int32_t index) {
  Polynom* current = base;
  int32_t cnt = 0;
  while (current != nullptr && cnt < index) {
    current = current->next;
    cnt++;
  }
  return current;
}

// конвертировать полином из базы по индексу в строку
std::string get_polynom_string(int32_t index) {
  Polynom* poly = get_polynom_by_index(index);
  if (poly != nullptr) {
    return polynom_to_string(poly);
  }
  return "";
}

// добавить полином в базу
void add_polynom_to_base(Polynom* poly) {
  if (base == nullptr) {
    base = poly;
  } else {
    Polynom* current = base;
    while (current->next != nullptr) {
      current = current->next;
    }
    current->next = poly;
  }
  selected_flags.push_back(false);
}

// удалить полином из базы по индексу
void remove_polynom_from_base(int32_t index) {
  if (index == 0) {
    Polynom* to_delete = base;
    base = base->next;
    convert_polynom_to_zero(to_delete->first);
    delete to_delete;
  } else {
    Polynom* prev = get_polynom_by_index(index - 1);
    if (prev != nullptr && prev->next != nullptr) {
      Polynom* to_delete = prev->next;
      prev->next = to_delete->next;
      convert_polynom_to_zero(to_delete->first);
      delete to_delete;
    }
  }
  selected_flags.erase(selected_flags.begin() + index);
}

// получить все переменные что есть в полиноме
std::vector<char> get_variables(Polynom* poly) {
  std::vector<char> variables;
  if (!poly || !poly->first) {
    return variables;
  }

  std::set<char> var_set;
  Monomial* current = poly->first;
  while (current) {
    for (int32_t i = 0; i < 256; i++) {
      if (current->power[i] > 0) {
        var_set.insert(i);
      }
    }
    current = current->next;
  }

  variables.assign(var_set.begin(), var_set.end());
  return variables;
}

// проверить, что меньше, либо равно 1 переменной во всём полиноме
bool is_single_variable(Polynom* poly) {
  return get_variables(poly).size() <= 1;
}

// получить список переменных из полинома
std::string get_variables_string(Polynom* poly) {
  std::vector<char> vars = get_variables(poly);
  if (vars.empty()) {
    return "constant";
  }

  std::string result;
  for (size_t i = 0; i < vars.size(); i++) {
    if (i > 0) {
      result += ", ";
    }
    result += "'";
    result += vars[i];
    result += "'";
  }
  return result;
}

// |===========================================|
// |     Вспомогательные функции (визуал)      |
// |===========================================|

// отрисовка текста
void draw_text(long double x, long double y, const std::string& text, void* font = GLUT_BITMAP_HELVETICA_12) {
  glRasterPos2f(x, y);
  for (char c : text) {
    glutBitmapCharacter(font, c);
  }
}

// отрисовка кнопки
void draw_button(const Button& button) {
  RGBA color;
  if (button.is_clicked) {
    color = button.click_color;
  } else if (button.is_hovered) {
    color = button.hover_color;
  } else {
    color = button.normal_color;
  }

  glColor4f(color.r, color.g, color.b, color.a);
  glBegin(GL_QUADS);
  glVertex2f(button.x, button.y);
  glVertex2f(button.x + button.width, button.y);
  glVertex2f(button.x + button.width, button.y + button.height);
  glVertex2f(button.x, button.y + button.height);
  glEnd();

  glColor4f(0.0f, 0.0f, 0.0f, 1.0f);
  draw_text(button.x + 5, button.y + button.height / 2 - 4, button.text);
}

// нарисовать диалоговое окно
void draw_dialog(const Dialog& dialog) {
  if (!dialog.is_visible) {
    return;
  }

  glColor4f(0.0f, 0.0f, 0.0f, 0.5f);
  glBegin(GL_QUADS);
  glVertex2f(0, 0);
  glVertex2f(WINDOW_WIDTH, 0);
  glVertex2f(WINDOW_WIDTH, WINDOW_HEIGHT);
  glVertex2f(0, WINDOW_HEIGHT);
  glEnd();

  long double dialogWidth = 400;
  long double dialogHeight = 200;
  long double dialogX = (WINDOW_WIDTH - dialogWidth) / 2;
  long double dialogY = (WINDOW_HEIGHT - dialogHeight) / 2;

  glColor4f(0.95f, 0.95f, 0.95f, 1.0f);
  glBegin(GL_QUADS);
  glVertex2f(dialogX, dialogY);
  glVertex2f(dialogX + dialogWidth, dialogY);
  glVertex2f(dialogX + dialogWidth, dialogY + dialogHeight);
  glVertex2f(dialogX, dialogY + dialogHeight);
  glEnd();

  glColor4f(0.5f, 0.5f, 0.5f, 1.0f);
  glLineWidth(2.0f);
  glBegin(GL_LINE_LOOP);
  glVertex2f(dialogX, dialogY);
  glVertex2f(dialogX + dialogWidth, dialogY);
  glVertex2f(dialogX + dialogWidth, dialogY + dialogHeight);
  glVertex2f(dialogX, dialogY + dialogHeight);
  glEnd();

  glColor4f(0.2f, 0.2f, 0.6f, 1.0f);
  draw_text(dialogX + 10, dialogY + dialogHeight - 25, dialog.title, GLUT_BITMAP_HELVETICA_18);

  glColor4f(0.0f, 0.0f, 0.0f, 1.0f);

  std::istringstream iss(dialog.message);
  std::string line;
  long double lineY = dialogY + dialogHeight - 50;
  while (std::getline(iss, line)) {
    draw_text(dialogX + 20, lineY, line);
    lineY -= 20;
  }

  for (const auto& button : dialog.buttons) {
    draw_button(button);
  }
}

// обновить сообщение
void set_status_message(const std::string& message, const RGBA& color = {1.0f, 1.0f, 1.0f, 1.0f}) {
  status_message = message;
  status_color = color;
}

// |===========================================|
// |          Функции проверок (курсор)        |
// |===========================================|

// проверить, что курсор в полях кнопки
bool check_point_in_button(int32_t x, int32_t y, const Button& button) {
  return x >= button.x && x <= button.x + button.width &&
         y >= button.y && y <= button.y + button.height;
}

// проверить, что курсор в полях диалогового окна
bool check_point_in_dialog(int32_t x, int32_t y, const Dialog& dialog) {
  if (!dialog.is_visible) {
    return false;
  }

  long double dialogWidth = 400;
  long double dialogHeight = 200;
  long double dialogX = (WINDOW_WIDTH - dialogWidth) / 2;
  long double dialogY = (WINDOW_HEIGHT - dialogHeight) / 2;

  return x >= dialogX && x <= dialogX + dialogWidth &&
         y >= dialogY && y <= dialogY + dialogHeight;
}

// |===========================================|
// |    Функции отображения диалоговых окон    |
// |===========================================|

// выдать окно ошибки
void show_error_dialog(const std::string& message) {
  error_dialog.title = "Error";
  error_dialog.message = message;
  error_dialog.buttons = {
    {
      "OK", (WINDOW_WIDTH - 60) / 2, (WINDOW_HEIGHT - 200) / 2 + 20, 60, 30, {0.8f, 0.8f, 1.0f, 1.0f}, {0.6f, 0.6f, 1.0f, 1.0f}, {0.4f, 0.4f, 1.0f, 1.0f}, []() {
        error_dialog.is_visible = false;
      }
    }
  };
  error_dialog.is_visible = true;
}

// выдать окно результат
void show_result_dialog(const std::string& title, const std::string& message) {
  result_dialog.title = title;
  result_dialog.message = message;
  result_dialog.buttons = {
    {
      "OK", (WINDOW_WIDTH - 60) / 2, (WINDOW_HEIGHT - 200) / 2 + 20, 60, 30, {0.8f, 0.8f, 1.0f, 1.0f}, {0.6f, 0.6f, 1.0f, 1.0f}, {0.4f, 0.4f, 1.0f, 1.0f}, []() {
        result_dialog.is_visible = false;
      }
    }
  };
  result_dialog.is_visible = true;
}

// выдать окно ввода
void show_input_dialog(const std::string& title, const std::string& message) {
  input_dialog.title = title;
  input_dialog.message = message;
  input_dialog.buttons = {
    {
      "OK", (WINDOW_WIDTH - 60) / 2, (WINDOW_HEIGHT - 200) / 2 + 20, 60, 30, {0.8f, 0.8f, 1.0f, 1.0f}, {0.6f, 0.6f, 1.0f, 1.0f}, {0.4f, 0.4f, 1.0f, 1.0f}, []() {
        input_dialog.is_visible = false;
        input_mode = true;
        input_string.clear();
        input_cursor_pos = 0;
      }
    },
    {
      "Cancel", (WINDOW_WIDTH - 60) / 2 + 80, (WINDOW_HEIGHT - 200) / 2 + 20, 60, 30, {1.0f, 0.8f, 0.8f, 1.0f}, {1.0f, 0.6f, 0.6f, 1.0f}, {1.0f, 0.4f, 0.4f, 1.0f}, []() {
        input_dialog.is_visible = false;
        input_values.clear();
        input_value_index = 0;
        current_variables.clear();
      }
    }
  };
  input_dialog.is_visible = true;
}

// инициализировать диалог подтверждения
void init_confirmation_dialog() {
  confirmation_dialog.buttons = {
    {
      "Add", (WINDOW_WIDTH - 140) / 2, (WINDOW_HEIGHT - 200) / 2 + 20, 60, 30,
      {0.8f, 1.0f, 0.8f, 1.0f}, {0.6f, 1.0f, 0.6f, 1.0f}, {0.4f, 1.0f, 0.4f, 1.0f},
      []() {
        if (last_operation_result != nullptr) {
          add_polynom_to_base(last_operation_result);
          last_operation_result = nullptr;
          set_status_message(operation_message + " and result added", {0.0f, 1.0f, 0.0f, 1.0f});
        } else {
          add_polynom_to_base(last_division_result.first);
          add_polynom_to_base(last_division_result.second);
          last_division_result = {nullptr, nullptr};
          set_status_message(operation_message + " and results added", {0.0f, 1.0f, 0.0f, 1.0f});
        }
        confirmation_dialog.is_visible = false;
      }
    },
    {
      "Cancel", (WINDOW_WIDTH - 140) / 2 + 80, (WINDOW_HEIGHT - 200) / 2 + 20, 60, 30,
      {1.0f, 0.8f, 0.8f, 1.0f}, {1.0f, 0.6f, 0.6f, 1.0f}, {1.0f, 0.4f, 0.4f, 1.0f},
      []() {
        if (last_operation_result != nullptr) {
          convert_polynom_to_zero(last_operation_result->first);
          delete last_operation_result;
          last_operation_result = nullptr;
        } else {
          convert_polynom_to_zero(last_division_result.first->first);
          convert_polynom_to_zero(last_division_result.second->first);
          delete last_division_result.first;
          delete last_division_result.second;
          last_division_result = {nullptr, nullptr};
        }
        confirmation_dialog.is_visible = false;
        set_status_message(operation_message + " canceled", {1.0f, 0.0f, 0.0f, 1.0f});
      }
    }
  };
}

// |===========================================|
// |       Функции отображения для OpenGL      |
// |===========================================|

// стандартная функция дисплея
void display() {
  glClear(GL_COLOR_BUFFER_BIT);
  glClearColor(0.9f, 0.9f, 0.9f, 1.0f);

  glColor4f(0.2f, 0.2f, 0.6f, 1.0f);
  draw_text(10, WINDOW_HEIGHT - 20, "Polynomial Database", GLUT_BITMAP_HELVETICA_18);

  glColor4f(0.0f, 0.0f, 0.0f, 1.0f);
  draw_text(10, WINDOW_HEIGHT - 50, "Polynomials in database:");

  int32_t y_pos = WINDOW_HEIGHT - 80;
  int32_t visible_count = 0;
  int32_t total_count = get_polynom_count();

  for (int32_t i = scroll_offset; i < total_count && visible_count < max_visible_polynoms; i++, visible_count++) {
    if (i < selected_flags.size() && selected_flags[i]) {
      glColor4f(0.8f, 0.8f, 1.0f, 1.0f);
      glBegin(GL_QUADS);
      glVertex2f(5, y_pos - 2);
      glVertex2f(495, y_pos - 2);
      glVertex2f(495, y_pos + 18);
      glVertex2f(5, y_pos + 18);
      glEnd();
    }

    glColor4f(0.0f, 0.0f, 0.0f, 1.0f);
    draw_text(10, y_pos, std::to_string(i + 1) + ". " + get_polynom_string(i));
    y_pos -= 25;
  }

  for (const auto& button : operation_buttons) {
    draw_button(button);
  }

  for (const auto& button : control_buttons) {
    draw_button(button);
  }

  if (input_mode && !input_dialog.is_visible) {
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    glBegin(GL_QUADS);
    glVertex2f(200, 50);
    glVertex2f(800, 50);
    glVertex2f(800, 80);
    glVertex2f(200, 80);
    glEnd();

    glColor4f(0.0f, 0.0f, 0.0f, 1.0f);

    std::string prompt;
    if (current_operation == "evaluate") {
      if (input_value_index < current_variables.size()) {
        prompt = "Enter value for variable '" + std::string(1, current_variables[input_value_index]) + "': ";
      } else {
        prompt = "Enter value: ";
      }
    } else if (current_operation == "differentiate_order") {
      prompt = "Enter derivative order: ";
    } else if (current_operation == "differentiate_var") {
      prompt = "Enter variable to differentiate by: ";
    } else if (current_operation == "save") {
      prompt = "Enter filename to save: ";
    } else if (current_operation == "load") {
      prompt = "Enter filename to load: ";
    } else {
      prompt = "Enter polynomial: ";
    }

    draw_text(205, 65, prompt + input_string);

    static int32_t cursor_counter = 0;
    if (cursor_counter++ % 30 < 15) {
      int32_t cursor_x = 205 + 8 * (prompt.length() + input_cursor_pos);
      glBegin(GL_LINES);
      glVertex2f(cursor_x, 60);
      glVertex2f(cursor_x, 70);
      glEnd();
    }
  }

  glColor4f(status_color.r, status_color.g, status_color.b, status_color.a);
  draw_text(10, 30, status_message);

  // рисуем диалоги в правильном порядке
  draw_dialog(error_dialog);
  draw_dialog(input_dialog);
  draw_dialog(confirmation_dialog);
  draw_dialog(result_dialog);

  glutSwapBuffers();
}

// |===========================================|
// | Функции сохранения базы полиномов в файл  |
// |===========================================|

// сохранить в файл
void save_file(const std::string& filename) {
  std::ofstream file(filename);
  if (!file.is_open()) {
    show_error_dialog("Cannot open file for writing: " + filename);
    return;
  }

  Polynom* current = base;
  while (current != nullptr) {
    file << polynom_to_string(current) << std::endl;
    current = current->next;
  }

  file.close();
  set_status_message("Saved " + std::to_string(get_polynom_count()) + " polynomials to " + filename,
  {0.0f, 1.0f, 0.0f, 1.0f});
}

// загрузить файл
void load_file(const std::string& filename) {
  std::ifstream file(filename);
  if (!file.is_open()) {
    show_error_dialog("Cannot open file for reading: " + filename);
    return;
  }

  std::string line;
  int32_t loaded_count = 0;
  while (std::getline(file, line)) {
    if (line.empty())
      continue;
    std::string error;

    bool res = check_on_errors(line, error);
    Monomial* m = parse_string(line);
    if (res) {
      Polynom* new_poly = new Polynom(m);
      add_polynom_to_base(new_poly);
      loaded_count++;
    } else {
      show_error_dialog("Failed to parse polynomial: " + error);
    }
  }

  file.close();
  set_status_message("Loaded " + std::to_string(loaded_count) + " polynomials from " + filename,
  {0.0f, 1.0f, 0.0f, 1.0f});
}

// |===========================================|
// |         Функция ввода с клавиатуры        |
// |===========================================|

// ввод с клавиатуры
void keyboard(unsigned char key, int32_t x, int32_t y) {
  if (result_dialog.is_visible) {
    if (key == 13 || key == 27) {
      result_dialog.is_visible = false;
      glutPostRedisplay();
    }
    return;
  }

  if (error_dialog.is_visible) {
    if (key == 13 || key == 27) {
      error_dialog.is_visible = false;
    }
  } else if (input_dialog.is_visible) {
    if (key == 13 || key == 27) {
      if (key == 13) {
        input_dialog.buttons[0].action();
      } else {
        input_dialog.buttons[1].action();
      }
    }
  } else if (confirmation_dialog.is_visible) {
    if (key == 13) {
      confirmation_dialog.buttons[0].action();
    } else if (key == 27) {
      confirmation_dialog.buttons[1].action();
    }
  } else if (input_mode) {
    switch (key) {
    case 13:
      if (current_operation == "evaluate") {
        try {
          double value = std::stod(input_string);

          if (input_values.empty()) {
            input_values.push_back(value);
            input_value_index = 1;

            if (input_value_index < current_variables.size()) {
              input_string.clear();
              input_cursor_pos = 0;
              set_status_message("Enter value for variable '" + std::string(1, current_variables[input_value_index]) + "':");
            } else {
              Polynom* poly = get_polynom_by_index(selected_polynom1);
              std::vector<int64_t> vars(256, 0);
              for (size_t i = 0; i < current_variables.size(); i++) {
                int32_t index = current_variables[i];
                vars[index] = static_cast<int64_t>(input_values[i]);
              }
              long double result = get_point(poly, vars);
              show_result_dialog("Evaluation Result", "Result: " + std::to_string(result));
              set_status_message("Result: " + std::to_string(result), {0.0f, 1.0f, 0.0f, 1.0f});
              input_mode = false;
              input_values.clear();
              input_value_index = 0;
              current_operation.clear();
              current_variables.clear();
            }
          } else {
            input_values.push_back(value);
            input_value_index++;

            if (input_value_index < current_variables.size()) {
              input_string.clear();
              input_cursor_pos = 0;
              set_status_message("Enter value for variable '" + std::string(1, current_variables[input_value_index]) + "':");
            } else {
              Polynom* poly = get_polynom_by_index(selected_polynom1);
              std::vector<int64_t> vars(256, 0);
              for (size_t i = 0; i < current_variables.size(); i++) {
                int32_t index = current_variables[i];
                vars[index] = static_cast<int64_t>(input_values[i]);
              }

              long double result = get_point(poly, vars);
              show_result_dialog("Evaluation Result", "Result: " + std::to_string(result));
              set_status_message("Result: " + std::to_string(result), {0.0f, 1.0f, 0.0f, 1.0f});
              input_mode = false;
              input_values.clear();
              input_value_index = 0;
              current_operation.clear();
              current_variables.clear();
            }
          }
        } catch (const std::exception& e) {
          show_error_dialog("Invalid number format: " + input_string);
        }
      } else if (current_operation == "differentiate_order") {
        try {
          int32_t order = std::stoi(input_string);
          if (order < 0) {
            show_error_dialog("Derivative order must be non-negative");
          } else {
            input_values.clear();
            input_values.push_back(order);
            current_operation = "differentiate_var";
            input_string.clear();
            input_cursor_pos = 0;
            set_status_message("Enter variable to differentiate by");
          }
        } catch (const std::exception& e) {
          show_error_dialog("Invalid number format: " + input_string);
        }
      } else if (current_operation == "differentiate_var") {
        if (input_string.length() == 1 && isalpha(input_string[0])) {
          int32_t order = static_cast<int>(input_values[0]);
          char variable = input_string[0];
          int32_t index = variable;

          Polynom* poly = get_polynom_by_index(selected_polynom1);
          Polynom* result = poly;
          for (int32_t i = 0; i < order; i++) {
            Polynom* tmp = differentiate(result, index);
            if (i > 0) {
              delete result;
            }
            result = tmp;
          }

          last_operation_result = result;
          show_result_dialog("Differentiation Result", "Result: " + polynom_to_string(result));
          operation_message = "Differentiation completed";
          confirmation_dialog.title = "Confirmation";
          confirmation_dialog.message = "Add result of differentiation to database?";
          confirmation_dialog.is_visible = true;

          input_mode = false;
          input_values.clear();
          current_operation.clear();
        } else {
          show_error_dialog("Invalid variable: " + input_string);
        }
      } else if (current_operation == "save") {
        if (!input_string.empty()) {
          save_file(input_string);
          input_mode = false;
          input_string.clear();
          current_operation.clear();
        } else {
          show_error_dialog("Filename cannot be empty");
        }
      } else if (current_operation == "load") {
        if (!input_string.empty()) {
          load_file(input_string);
          input_mode = false;
          input_string.clear();
          current_operation.clear();
        } else {
          show_error_dialog("Filename cannot be empty");
        }
      } else {
        std::string expr = input_string;
        std::string error;

        bool flag = check_on_errors(expr, error);
        Monomial* m = parse_string(expr);
        if (flag) {
          Polynom* new_poly = new Polynom(m);
          add_polynom_to_base(new_poly);
          set_status_message("Polynomial added successfully", {0.0f, 1.0f, 0.0f, 1.0f});
        } else {
          show_error_dialog("Invalid polynomial format: " + error);
        }
        input_mode = false;
        input_string.clear();
        current_operation.clear();
      }
      break;
    case 27:
      input_mode = false;
      input_string.clear();
      input_values.clear();
      input_value_index = 0;
      current_operation.clear();
      current_variables.clear();
      set_status_message("Input cancelled", {1.0f, 1.0f, 0.0f, 1.0f});
      break;
    case 8:
      if (!input_string.empty() && input_cursor_pos > 0) {
        input_string.erase(input_cursor_pos - 1, 1);
        input_cursor_pos--;
      }
      break;
    default:
      if (key >= 32 && key <= 126) {
        input_string.insert(input_cursor_pos, 1, key);
        input_cursor_pos++;
      }
      break;
    }
  } else {
    switch (key) {
    case 'a':
      input_mode = true;
      input_string.clear();
      input_cursor_pos = 0;
      current_operation = "add";
      set_status_message("Enter polynomial expression", {1.0f, 1.0f, 1.0f, 1.0f});
      break;
    }
  }
  glutPostRedisplay();
}

// эмуляция курсора
void mouse(int32_t button, int32_t state, int32_t x, int32_t y) {
  y = WINDOW_HEIGHT - y;

  // Проверяем диалоги в порядке приоритета
  if (result_dialog.is_visible) {
    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
      for (auto& btn : result_dialog.buttons) {
        if (check_point_in_button(x, y, btn)) {
          btn.action();
          break;
        }
      }
    }
    glutPostRedisplay();
    return;
  }

  if (confirmation_dialog.is_visible) {
    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
      for (auto& btn : confirmation_dialog.buttons) {
        if (check_point_in_button(x, y, btn)) {
          btn.action();
          break;
        }
      }
    }
    glutPostRedisplay();
    return;
  }

  if (error_dialog.is_visible) {
    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
      for (auto& btn : error_dialog.buttons) {
        if (check_point_in_button(x, y, btn)) {
          btn.action();
          break;
        }
      }
    }
    glutPostRedisplay();
    return;
  }

  if (input_dialog.is_visible) {
    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
      for (auto& btn : input_dialog.buttons) {
        if (check_point_in_button(x, y, btn)) {
          btn.action();
          break;
        }
      }
    }
    glutPostRedisplay();
    return;
  }

  if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
    if (x >= 5 && x <= 495) {
      int32_t clicked_index = -1;
      int32_t y_pos = WINDOW_HEIGHT - 80;
      int32_t total_count = get_polynom_count();

      for (int32_t i = scroll_offset; i < total_count && i < scroll_offset + max_visible_polynoms; i++) {
        if (y >= y_pos - 2 && y <= y_pos + 18) {
          clicked_index = i;
          break;
        }
        y_pos -= 25;
      }

      if (clicked_index != -1) {
        if (selected_polynom1 == -1) {
          selected_polynom1 = clicked_index;
          if (clicked_index < selected_flags.size()) {
            selected_flags[clicked_index] = true;
          }
          set_status_message("First polynomial selected", {0.0f, 1.0f, 0.0f, 1.0f});
        } else if (selected_polynom2 == -1 && clicked_index != selected_polynom1) {
          selected_polynom2 = clicked_index;
          if (clicked_index < selected_flags.size()) {
            selected_flags[clicked_index] = true;
          }
          set_status_message("Second polynomial selected", {0.0f, 1.0f, 0.0f, 1.0f});
        } else {
          if (selected_polynom1 < selected_flags.size()) {
            selected_flags[selected_polynom1] = false;
          }
          if (selected_polynom2 != -1 && selected_polynom2 < selected_flags.size()) {
            selected_flags[selected_polynom2] = false;
          }
          selected_polynom1 = clicked_index;
          selected_polynom2 = -1;
          if (clicked_index < selected_flags.size()) {
            selected_flags[clicked_index] = true;
          }
          set_status_message("First polynomial selected", {0.0f, 1.0f, 0.0f, 1.0f});
        }
      }
    }

    for (auto& btn : operation_buttons) {
      if (check_point_in_button(x, y, btn)) {
        btn.is_clicked = true;
        btn.action();
        glutPostRedisplay();
        return;
      }
    }

    for (auto& btn : control_buttons) {
      if (check_point_in_button(x, y, btn)) {
        btn.is_clicked = true;
        btn.action();
        glutPostRedisplay();
        return;
      }
    }
  } else if (button == GLUT_LEFT_BUTTON && state == GLUT_UP) {
    for (auto& btn : operation_buttons) {
      btn.is_clicked = false;
    }
    for (auto& btn : control_buttons) {
      btn.is_clicked = false;
    }
  }

  glutPostRedisplay();
}

// эмуляция движения курсора
void mouse_motion(int32_t x, int32_t y) {
  y = WINDOW_HEIGHT - y;

  // Проверяем диалоги в порядке приоритета
  if (result_dialog.is_visible) {
    for (auto& btn : result_dialog.buttons) {
      btn.is_hovered = check_point_in_button(x, y, btn);
    }
    glutPostRedisplay();
    return;
  }

  if (confirmation_dialog.is_visible) {
    for (auto& btn : confirmation_dialog.buttons) {
      btn.is_hovered = check_point_in_button(x, y, btn);
    }
    glutPostRedisplay();
    return;
  }

  if (error_dialog.is_visible) {
    for (auto& btn : error_dialog.buttons) {
      btn.is_hovered = check_point_in_button(x, y, btn);
    }
    glutPostRedisplay();
    return;
  }

  if (input_dialog.is_visible) {
    for (auto& btn : input_dialog.buttons) {
      btn.is_hovered = check_point_in_button(x, y, btn);
    }
    glutPostRedisplay();
    return;
  }

  // Основные кнопки интерфейса
  for (auto& btn : operation_buttons) {
    btn.is_hovered = check_point_in_button(x, y, btn);
  }

  for (auto& btn : control_buttons) {
    btn.is_hovered = check_point_in_button(x, y, btn);
  }

  glutPostRedisplay();
}

// создать кнопки
void init_buttons() {
  operation_buttons = {
    {
      "Evaluate", 510, WINDOW_HEIGHT - 80, 120, 30, {0.8f, 0.8f, 1.0f, 1.0f}, {0.6f, 0.6f, 1.0f, 1.0f}, {0.4f, 0.4f, 1.0f, 1.0f}, []() {
        if (selected_polynom1 != -1) {
          Polynom* poly = get_polynom_by_index(selected_polynom1);
          if (poly != nullptr) {
            current_variables = get_variables(poly);
            if (current_variables.empty()) {
              std::vector<int64_t> vars(256, 0);
              long double result = get_point(poly, vars);
              show_result_dialog("Evaluation Result", "Result: " + std::to_string(result));
              set_status_message("Result: " + std::to_string(result), {0.0f, 1.0f, 0.0f, 1.0f});
            } else {
              input_mode = true;
              input_string.clear();
              input_cursor_pos = 0;
              input_values.clear();
              input_value_index = 0;
              current_operation = "evaluate";
              set_status_message("Polynomial variables: " + get_variables_string(poly) +
                                 ". Enter value for variable '" + std::string(1, current_variables[0]) + "':");
            }
          }
        } else {
          show_error_dialog("Select a polynomial first");
        }
      }
    },
    {
      "Add", 510, WINDOW_HEIGHT - 120, 120, 30, {0.8f, 0.8f, 1.0f, 1.0f}, {0.6f, 0.6f, 1.0f, 1.0f}, {0.4f, 0.4f, 1.0f, 1.0f}, []() {
        if (selected_polynom1 != -1 && selected_polynom2 != -1) {
          Polynom* poly1 = get_polynom_by_index(selected_polynom1);
          Polynom* poly2 = get_polynom_by_index(selected_polynom2);
          last_operation_result = plus(poly1, poly2);
          show_result_dialog("Addition Result", "Result: " + polynom_to_string(last_operation_result));
          operation_message = "Addition performed";
          confirmation_dialog.title = "Confirmation";
          confirmation_dialog.message = "Add result of addition to database?";
          confirmation_dialog.is_visible = true;
        } else {
          show_error_dialog("Select two polynomials first");
        }
      }
    },
    {
      "Multiply", 510, WINDOW_HEIGHT - 160, 120, 30, {0.8f, 0.8f, 1.0f, 1.0f}, {0.6f, 0.6f, 1.0f, 1.0f}, {0.4f, 0.4f, 1.0f, 1.0f}, []() {
        if (selected_polynom1 != -1 && selected_polynom2 != -1) {
          Polynom* poly1 = get_polynom_by_index(selected_polynom1);
          Polynom* poly2 = get_polynom_by_index(selected_polynom2);
          last_operation_result = multiply(poly1, poly2);
          show_result_dialog("Multiplication Result", "Result: " + polynom_to_string(last_operation_result));
          operation_message = "Multiplication performed";
          confirmation_dialog.title = "Confirmation";
          confirmation_dialog.message = "Add result of multiplication to database?";
          confirmation_dialog.is_visible = true;
        } else {
          show_error_dialog("Select two polynomials first");
        }
      }
    },
    {
      "Differentiate", 510, WINDOW_HEIGHT - 200, 120, 30, {0.8f, 0.8f, 1.0f, 1.0f}, {0.6f, 0.6f, 1.0f, 1.0f}, {0.4f, 0.4f, 1.0f, 1.0f}, []() {
        if (selected_polynom1 != -1) {
          input_mode = true;
          input_string.clear();
          input_cursor_pos = 0;
          current_operation = "differentiate_order";
          set_status_message("Enter derivative order");
        } else {
          show_error_dialog("Select a polynomial first");
        }
      }
    },
    {
      "Divide", 510, WINDOW_HEIGHT - 240, 120, 30, {0.8f, 0.8f, 1.0f, 1.0f}, {0.6f, 0.6f, 1.0f, 1.0f}, {0.4f, 0.4f, 1.0f, 1.0f}, []() {
        if (selected_polynom1 != -1 && selected_polynom2 != -1) {
          Polynom* poly1 = get_polynom_by_index(selected_polynom1);
          Polynom* poly2 = get_polynom_by_index(selected_polynom2);

          if (!is_single_variable(poly1) || !is_single_variable(poly2)) {
            show_error_dialog("Division is only available for single-variable polynomials");
            return;
          }

          auto result = divide(poly1, poly2);
          if (result.first == nullptr && result.second == nullptr) {
            show_error_dialog("Division failed: polynomials may have different variables or divisor is zero");
          } else {
            last_division_result = result;
            show_result_dialog("Division Result", "Quotient: " + polynom_to_string(result.first) + "\nRemainder: " + polynom_to_string(result.second));
            operation_message = "Division performed";
            confirmation_dialog.title = "Confirmation";
            confirmation_dialog.message = "Add result of division to database?";
            confirmation_dialog.is_visible = true;
          }
        } else {
          show_error_dialog("Select two polynomials first");
        }
      }
    },
    {
      "Find Roots", 510, WINDOW_HEIGHT - 280, 120, 30, {0.8f, 0.8f, 1.0f, 1.0f}, {0.6f, 0.6f, 1.0f, 1.0f}, {0.4f, 0.4f, 1.0f, 1.0f}, []() {
        if (selected_polynom1 != -1) {
          Polynom* poly = get_polynom_by_index(selected_polynom1);
          if (!poly || !poly->first) {
            show_result_dialog("Roots", "Infinite amount of x");
            return;
          }
          if (!is_single_variable(poly)) {
            show_error_dialog("Finding roots is only available for single-variable polynomials");
            return;
          }
          if (unique(poly->first->power) == 1) {
            show_result_dialog("Roots", "Infinite amount of x");
            return;
          }
          auto roots = get_roots(poly);
          if (roots.first) {
            std::string roots_str = "Roots: ";
            for (int64_t root : roots.second) {
              roots_str += std::to_string(root) + " ";
            }
            show_result_dialog("Roots", roots_str);
            set_status_message(roots_str, {0.0f, 1.0f, 0.0f, 1.0f});
          } else {
            show_result_dialog("Roots", "No roots found");
            set_status_message("No roots found", {1.0f, 0.0f, 0.0f, 1.0f});
          }
        } else {
          show_error_dialog("Select a polynomial first");
        }
      }
    },
    {
      "Equal", 510, WINDOW_HEIGHT - 320, 120, 30, {0.8f, 0.8f, 1.0f, 1.0f}, {0.6f, 0.6f, 1.0f, 1.0f}, {0.4f, 0.4f, 1.0f, 1.0f}, []() {
        if (selected_polynom1 != -1 && selected_polynom2 != -1) {
          Polynom* poly1 = get_polynom_by_index(selected_polynom1);
          Polynom* poly2 = get_polynom_by_index(selected_polynom2);

          auto result = equal(poly1, poly2);
          if (!result) {
            show_result_dialog("Are they equal?", "Polynoms aren't equal");
            set_status_message("Polynoms aren't equal");
          } else {
            show_result_dialog("Are they equal?", "Polynoms are equal");
            set_status_message("Polynoms are equal");
          }
        } else {
          show_error_dialog("Select two polynomials first");
        }
      }
    }
  };

  control_buttons = {
    {
      "Enter Polynomial", 640, WINDOW_HEIGHT - 80, 150, 30, {0.8f, 1.0f, 0.8f, 1.0f}, {0.6f, 1.0f, 0.6f, 1.0f}, {0.4f, 1.0f, 0.4f, 1.0f}, []() {
        input_mode = true;
        input_string.clear();
        input_cursor_pos = 0;
        current_operation = "add";
        set_status_message("Enter polynomial expression", {1.0f, 1.0f, 1.0f, 1.0f});
      }
    },
    {
      "Save to File", 640, WINDOW_HEIGHT - 120, 150, 30, {0.8f, 1.0f, 0.8f, 1.0f}, {0.6f, 1.0f, 0.6f, 1.0f}, {0.4f, 1.0f, 0.4f, 1.0f}, []() {
        input_mode = true;
        input_string.clear();
        input_cursor_pos = 0;
        current_operation = "save";
        set_status_message("Enter filename to save:", {1.0f, 1.0f, 1.0f, 1.0f});
      }
    },
    {
      "Load from File", 640, WINDOW_HEIGHT - 160, 150, 30, {0.8f, 1.0f, 0.8f, 1.0f}, {0.6f, 1.0f, 0.6f, 1.0f}, {0.4f, 1.0f, 0.4f, 1.0f}, []() {
        input_mode = true;
        input_string.clear();
        input_cursor_pos = 0;
        current_operation = "load";
        set_status_message("Enter filename to load:", {1.0f, 1.0f, 1.0f, 1.0f});
      }
    },
    {
      "Clear Selection", 640, WINDOW_HEIGHT - 200, 150, 30, {1.0f, 0.8f, 0.8f, 1.0f}, {1.0f, 0.6f, 0.6f, 1.0f}, {1.0f, 0.4f, 0.4f, 1.0f}, []() {
        if (selected_polynom1 != -1) {
          if (selected_polynom1 < selected_flags.size()) {
            selected_flags[selected_polynom1] = false;
          }
          if (selected_polynom2 != -1 && selected_polynom2 < selected_flags.size()) {
            selected_flags[selected_polynom2] = false;
          }
          selected_polynom1 = -1;
          selected_polynom2 = -1;
          set_status_message("Selection cleared", {0.0f, 1.0f, 0.0f, 1.0f});
        }
      }
    },
    {
      "Delete Polynomial", 640, WINDOW_HEIGHT - 240, 150, 30, {1.0f, 0.5f, 0.5f, 1.0f}, {1.0f, 0.3f, 0.3f, 1.0f}, {1.0f, 0.1f, 0.1f, 1.0f}, []() {
        if (selected_polynom1 != -1) {
          remove_polynom_from_base(selected_polynom1);
          selected_polynom1 = -1;
          set_status_message("Polynomial deleted", {0.0f, 1.0f, 0.0f, 1.0f});
        } else {
          show_error_dialog("Select a polynomial to delete");
        }
      }
    }
  };
}

// типичная функция создания
void init() {
  glClearColor(0.9f, 0.9f, 0.9f, 1.0f);
  glMatrixMode(GL_PROJECTION);
  glLoadIdentity();
  gluOrtho2D(0, WINDOW_WIDTH, 0, WINDOW_HEIGHT);
  glEnable(GL_BLEND);
  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

  evaluationValues.resize(256, 0);
  init_buttons();
  init_confirmation_dialog();
}

int32_t main(int32_t argc, char** argv) {
  glutInit(&argc, argv);
  glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
  glutInitWindowSize(WINDOW_WIDTH, WINDOW_HEIGHT);
  glutCreateWindow("BMPO Programm");

  init();

  glutDisplayFunc(display);
  glutKeyboardFunc(keyboard);
  glutMouseFunc(mouse);
  glutMotionFunc(mouse_motion);
  glutPassiveMotionFunc(mouse_motion);

  set_status_message("BMPO");

  glutMainLoop();
}