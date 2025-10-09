#include "json.hpp"
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <format>
#include <iostream>
#include <thread>

constexpr const char *COLOR_GREEN = "\033[32m";
constexpr const char *COLOR_RED = "\033[31m";
constexpr const char *RESET_COLOR = "\033[0m";

using json = nlohmann::json;

time_t timestamp = time(&timestamp);
struct tm datetime = *localtime(&timestamp);

void generate_answer(std::string answer);
void clear_terminal();
void hide_cursor();
void show_cursor();

int main() {
  std::string year = std::to_string(1900 + datetime.tm_year);
  std::string month = std::to_string(1 + datetime.tm_mon);
  std::string day = std::to_string(datetime.tm_mday);

  if (month.length() < 2) {
    month += "0";
    char tmp = month[0];
    month[0] = month[1];
    month[1] = tmp;
  }

  if (day.length() < 2) {
    day += "0";
    char tmp = day[0];
    day[0] = day[1];
    day[1] = tmp;
  }

  std::string api_call_str =
      std::format("curl https://www.nytimes.com/svc/wordle/v2/{}-{}-{}.json",
                  year, month, day);

  std::string response{};

  FILE *fp = popen(api_call_str.c_str(), "r");
  if (fp == nullptr) {
    std::cerr << "Failed to run curl\n";
    exit(EXIT_FAILURE);
  }

  char buf[1024];
  while (fgets(buf, 1024, fp)) {
    response += buf;
  }
  pclose(fp);
  clear_terminal();

  int open_brace_pos = response.find("{");
  std::string json_text = response.substr(open_brace_pos);
  json data = json::parse(json_text);
  std::string answer = data["solution"];
  answer.erase(std::remove(answer.begin(), answer.end(), '"'), answer.end());

  hide_cursor();
  generate_answer(answer);
}

void generate_answer(std::string answer) {
  std::string current_chars{};
  int counter{};
  bool flashed{};
  int flash_speed{3};
  std::string filled_proggress{"█"};
  std::string empty_progress{"▒"};
  int progress{0};

  for (int i = 0; i < 5; i++) {
    for (char c = 'a'; c <= 'z'; ++c) {
      clear_terminal();
      if (!flashed) {
        std::cout << COLOR_RED << "CRACKING WORD\n" << RESET_COLOR;
      } else {
        std::cout << '\n';
      }
      counter++;
      if (counter % flash_speed == 0) {
        flashed = !flashed;
      }

      for (int i = 0; i < progress / 10; i++) {
        std::cout << filled_proggress;
      }
      for (int i = 0; i < 10 - (progress / 10); i++) {
        std::cout << empty_progress;
      }
      std::cout << ' ' << progress << '%' << std::endl;
      std::cout << '\n';

      std::cout << COLOR_GREEN << current_chars << RESET_COLOR << std::flush;
      std::cout << COLOR_RED << c << RESET_COLOR << std::flush;

      std::this_thread::sleep_for(std::chrono::milliseconds(75));

      if (c == answer[i]) {
        progress += 20;
        current_chars += c;
        break;
      }
    }
  }
  clear_terminal();
  std::cout << COLOR_GREEN << "CRACKED\n" << RESET_COLOR;
  std::cout << "██████████ 100%\n\n";
  std::cout << "WORD: " << current_chars << "\n\n";
  std::string tmp{};
  show_cursor();
  std::cout << "PRESS ENTER TO QUIT";
  std::getline(std::cin, tmp);
}

void hide_cursor() { fputs("\e[?25l", stdout); }

void show_cursor() { fputs("\e[?25h", stdout); }

void clear_terminal() {
#ifdef _WIN32
  std::system("cls");
#else
  std::system("clear");
#endif
}
