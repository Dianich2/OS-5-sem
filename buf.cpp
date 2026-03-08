#include <iostream>
#include <vector>
#include <string>
#include <limits>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>

static std::string g_path;
static std::vector<std::string> g_lines;
static bool g_fileOpen = false;

// Открыть файл и загрузить строки
bool OpenFile(const std::string& path) {
  int fd = open(path.c_str(), O_RDONLY);
  if (fd == -1) return false;

  g_lines.clear();
  std::string line;
  char buf[512];
  ssize_t bytesRead;
  while ((bytesRead = read(fd, buf, sizeof(buf))) > 0) {
    for (ssize_t i = 0; i < bytesRead; i++) {
      char c = buf[i];
      if (c == '\n') {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        g_lines.push_back(line);
        line.clear();
      }
      else {
        line.push_back(c);
      }
    }
  }
  if (!line.empty()) {
    if (line.back() == '\r') line.pop_back();
    g_lines.push_back(line);
  }
  close(fd);

  g_path = path;
  g_fileOpen = true;
  return true;
}

// Перезаписать файл из буфера строк
bool RebuildFile() {
  if (!g_fileOpen) return false;
  int fd = open(g_path.c_str(), O_WRONLY | O_TRUNC | O_CREAT, 0644);
  if (fd == -1) return false;

  for (auto& line : g_lines) {
    std::string outLine = line + "\r\n";
    if (write(fd, outLine.c_str(), outLine.size()) != (ssize_t)outLine.size()) {
      close(fd);
      return false;
    }
  }
  close(fd);
  return true;
}

// Добавить строку
bool AddRow(const std::string& row, int pos) {
  if (!g_fileOpen) return false;
  int idx;
  if (pos == 0) idx = 0;
  else if (pos == -1) idx = g_lines.size();
  else if (pos > 0) {
    idx = pos - 1;
    if (idx < 0 || idx >(int)g_lines.size()) return false;
  }
  else return false;
  g_lines.insert(g_lines.begin() + idx, row);
  return RebuildFile();
}

// Удалить строку
bool RemRow(int pos) {
  if (!g_fileOpen || g_lines.empty()) return false;
  int idx;
  if (pos == 0) idx = 0;
  else if (pos == -1) idx = g_lines.size() - 1;
  else if (pos > 0) {
    idx = pos - 1;
    if (idx < 0 || idx >= (int)g_lines.size()) return false;
  }
  else return false;
  g_lines.erase(g_lines.begin() + idx);
  return RebuildFile();
}

// Печать строки
bool PrintRow(int pos) {
  if (!g_fileOpen || g_lines.empty()) return false;
  int idx;
  if (pos == 0) idx = 0;
  else if (pos == -1) idx = g_lines.size() - 1;
  else if (pos > 0) {
    idx = pos - 1;
    if (idx < 0 || idx >= (int)g_lines.size()) return false;
  }
  else return false;
  std::cout << (idx + 1) << ": " << g_lines[idx] << std::endl;
  return true;
}

// Печать всех строк
bool PrintRows() {
  if (!g_fileOpen) return false;
  std::cout << "---- Содержимое файла (" << g_lines.size() << " строк) ----\n";
  for (size_t i = 0; i < g_lines.size(); ++i) {
    std::cout << (i + 1) << ": " << g_lines[i] << std::endl;
  }
  std::cout << "---- Конец ----\n";
  return true;
}

// Закрыть файл
bool CloseFile() {
  if (!g_fileOpen) return false;
  g_lines.clear();
  g_path.clear();
  g_fileOpen = false;
  return true;
}

// Безопасное чтение числа
int ReadIntSafe() {
  int v;
  if (!(std::cin >> v)) {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return std::numeric_limits<int>::max();
  }
  std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
  return v;
}

// Чтение строки
std::string ReadLine() {
  std::string s;
  std::getline(std::cin, s);
  return s;
}

void ShowMenu() {
  std::cout << "\nLab-09b меню:\n";
  std::cout << "1. OpenFile\n";
  std::cout << "2. AddRow\n";
  std::cout << "3. RemRow\n";
  std::cout << "4. PrintRow\n";
  std::cout << "5. PrintRows\n";
  std::cout << "6. CloseFile\n";
  std::cout << "0. Exit\n";
  std::cout << "Выберите пункт: ";
}


int main() {
  setlocale(LC_ALL, "ru_RU.UTF-8");
  while (true) {
    ShowMenu();
    int choice = ReadIntSafe();
    if (choice == std::numeric_limits<int>::max()) continue;
    if (choice == 0) {
      if (g_fileOpen) CloseFile();
      std::cout << "Выход.\n";
      break;
    }
    switch (choice) {
    case 1: {
      std::cout << "Введите путь к существующему файлу: ";
      std::string path = ReadLine();
      if (!OpenFile(path)) {
        std::cout << "OpenFile: ошибка.\n";
      }
      else {
        std::cout << "OpenFile: успешно. Строк в файле: " << g_lines.size() << "\n";
      }
    } break;
    case 2: {
      if (!g_fileOpen) { std::cout << "Сначала откройте файл.\n"; break; }
      std::cout << "Введите строку для добавления: ";
      std::string row = ReadLine();
      std::cout << "Введите позицию (0=начало, -1=конец, >0=номер строки): ";
      int pos = ReadIntSafe();
      if (pos == std::numeric_limits<int>::max()) { std::cout << "AddRow: неверный ввод.\n"; break; }
      if (!AddRow(row, pos)) std::cout << "AddRow: ошибка.\n";
      else std::cout << "AddRow: успешно. Строк в файле: " << g_lines.size() << "\n";
    } break;
    case 3: {
      if (!g_fileOpen) { std::cout << "Сначала откройте файл.\n"; break; }
      std::cout << "Введите позицию для удаления (0=первая, -1=последняя, >0=номер): ";
      int pos = ReadIntSafe();
      if (pos == std::numeric_limits<int>::max()) { std::cout << "RemRow: неверный ввод.\n"; break; }
      if (!RemRow(pos)) std::cout << "RemRow: ошибка.\n";
      else std::cout << "RemRow: успешно. Строк в файле: " << g_lines.size() << "\n";
    } break;
    case 4: {
      if (!g_fileOpen) { std::cout << "Сначала откройте файл.\n"; break; }
      std::cout << "Введите позицию для печати (0=первая, -1=последняя, >0=номер): ";
      int pos = ReadIntSafe();
      if (pos == std::numeric_limits<int>::max()) { std::cout << "PrintRow: неверный ввод.\n"; break; }
      if (!PrintRow(pos)) std::cout << "PrintRow: ошибка.\n";
    } break;
    case 5: {
      if (!g_fileOpen) { std::cout << "Сначала откройте файл.\n"; break; }
      if (!PrintRows()) std::cout << "PrintRows: ошибка.\n";
    } break;
    case 6: {
      if (!g_fileOpen) { std::cout << "Файл не открыт.\n"; break; }
      if (!CloseFile()) std::cout << "CloseFile: ошибка.\n";
      else std::cout << "CloseFile: успешно.\n";
    } break;
    default:
      std::cout << "Неизвестный пункт.\n";
      break;
    }
  }
  return 0;
}

