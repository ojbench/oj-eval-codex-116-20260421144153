// Implementation for Problem 116 - GreedySnake
#ifndef SRC_HPP
#define SRC_HPP

#include <iostream>
#include <utility>
#include <vector>
#include <deque>

struct Map;
enum class instruction { UP, DOWN, LEFT, RIGHT, NONE };

// Wrappers implemented in Game.cpp (provided by OJ)
bool is_food(Map* map, int x, int y);
bool is_wall(Map* map, int x, int y);
void eat_food(Map* map, int x, int y);
int get_height(Map* map);
int get_width(Map* map);

static inline bool is_opposite(instruction a, instruction b) {
  if (a == instruction::UP && b == instruction::DOWN) return true;
  if (a == instruction::DOWN && b == instruction::UP) return true;
  if (a == instruction::LEFT && b == instruction::RIGHT) return true;
  if (a == instruction::RIGHT && b == instruction::LEFT) return true;
  return false;
}

struct Snake {
  std::deque<std::pair<int, int>> body; // head at front
  instruction cur_dir = instruction::NONE;

  void initialize(int x, int y, instruction ins) {
    body.clear();
    body.emplace_front(x, y);
    cur_dir = ins;
  }

  int get_length() {
    return static_cast<int>(body.size());
  }

  bool move(Map* map, instruction ins) {
    // resolve next direction
    instruction next_dir = cur_dir;
    if (ins != instruction::NONE) {
      // reverse move kills immediately
      if (cur_dir != instruction::NONE && is_opposite(cur_dir, ins)) {
        return false;
      }
      next_dir = ins;
    }

    // compute delta
    int dx = 0, dy = 0;
    switch (next_dir) {
      case instruction::UP: dx = -1; dy = 0; break;
      case instruction::DOWN: dx = 1; dy = 0; break;
      case instruction::LEFT: dx = 0; dy = -1; break;
      case instruction::RIGHT: dx = 0; dy = 1; break;
      default: dx = 0; dy = 0; break; // NONE: no movement
    }

    // If NONE, keep moving with current direction (spec: keep original direction)
    if (next_dir == instruction::NONE) {
      // If no previous direction, treat as invalid (should not happen as initial is given)
      return false;
    }

    int hx = body.front().first;
    int hy = body.front().second;
    int nx = hx + dx;
    int ny = hy + dy;

    int H = get_height(map);
    int W = get_width(map);

    // boundary check
    if (nx < 0 || nx >= H || ny < 0 || ny >= W) return false;
    // wall check
    if (is_wall(map, nx, ny)) return false;

    // self-collision: note that if not eating, the tail moves forward, so moving into current tail cell is okay
    bool eating = is_food(map, nx, ny);
    // mark current tail position for exception when not eating
    int tx = body.back().first;
    int ty = body.back().second;
    for (size_t i = 0; i < body.size(); ++i) {
      int bx = body[i].first, by = body[i].second;
      if (bx == nx && by == ny) {
        // allow moving into tail if it will vacate (i == last index) and not eating
        if (!eating && static_cast<int>(i) == get_length() - 1) {
          // allowed
        } else {
          return false;
        }
      }
    }

    // push new head
    body.emplace_front(nx, ny);
    if (eating) {
      eat_food(map, nx, ny);
      // keep tail to grow
    } else {
      // pop tail
      body.pop_back();
    }

    cur_dir = next_dir;
    (void)tx; (void)ty; // quiet unused warnings if any
    return true;
  }

  std::pair<int, std::pair<int, int>*> get_snake() {
    int n = get_length();
    auto* arr = new std::pair<int, int>[n];
    for (int i = 0; i < n; ++i) arr[i] = body[i];
    return {n, arr};
  }
};

const int MaxWidth = 20;
struct Map {
  bool wall[MaxWidth][MaxWidth]{};
  bool food[MaxWidth][MaxWidth]{};
  int width = 0, height = 0;

  int get_height() { return height; }
  int get_width() { return width; }

  bool is_food(int x, int y) {
    if (x < 0 || x >= height || y < 0 || y >= width) return false;
    return food[x][y];
  }
  void eat_food(int x, int y) {
    if (x < 0 || x >= height || y < 0 || y >= width) return;
    food[x][y] = false;
  }
  bool is_wall(int x, int y) {
    if (x < 0 || x >= height || y < 0 || y >= width) return true; // out-of-bounds treated as wall
    return wall[x][y];
  }

  void initialize(Snake* snake) {
    // read H W
    std::cin >> height >> width;
    // clear
    for (int i = 0; i < MaxWidth; ++i)
      for (int j = 0; j < MaxWidth; ++j)
        wall[i][j] = food[i][j] = false;

    int head_x = -1, head_y = -1;
    for (int i = 0; i < height; ++i) {
      char str[MaxWidth + 5];
      std::cin >> str;
      for (int j = 0; j < width; ++j) {
        char c = str[j];
        if (c == '#') wall[i][j] = true;
        else if (c == '*') food[i][j] = true;
        else if (c == '@') { head_x = i; head_y = j; }
        // other characters treated as empty
      }
    }

    // read initial direction line (single char among L,R,U,D)
    char dir_line[MaxWidth + 5];
    std::cin >> dir_line;
    instruction ins;
    switch (dir_line[0]) {
      case 'U': ins = instruction::UP; break;
      case 'D': ins = instruction::DOWN; break;
      case 'L': ins = instruction::LEFT; break;
      case 'R': ins = instruction::RIGHT; break;
      default: ins = instruction::NONE; break;
    }
    snake->initialize(head_x, head_y, ins);
  }

  void print(Snake* snake) {
    // base grid
    std::vector<std::string> grid(height, std::string(width, '.'));
    for (int i = 0; i < height; ++i) {
      for (int j = 0; j < width; ++j) {
        if (wall[i][j]) grid[i][j] = '#';
        else if (food[i][j]) grid[i][j] = '*';
      }
    }
    // overlay snake
    auto sn = snake->get_snake();
    int n = sn.first;
    std::pair<int, int>* arr = sn.second;
    for (int i = n - 1; i >= 0; --i) {
      int x = arr[i].first;
      int y = arr[i].second;
      if (x < 0 || x >= height || y < 0 || y >= width) continue;
      if (i == 0) grid[x][y] = '@';
      else grid[x][y] = 'o';
    }
    // As we allocated arr with new[], we avoid leaking excessively by deleting here.
    delete[] arr;

    for (int i = 0; i < height; ++i) {
      std::cout << grid[i] << std::endl;
    }
  }
};

struct Game {
  Map* map;
  Snake* snake;
  int score;
  int round;
  void initialize() {
    map = new Map();
    snake = new Snake();
    map->initialize(snake);
    score = 0;
    round = 0;
  }
  bool step() {
    char str[MaxWidth];
    std::cin >> str;
    instruction ins;
    switch (str[0]) {
      case 'U': ins = instruction::UP; break;
      case 'D': ins = instruction::DOWN; break;
      case 'L': ins = instruction::LEFT; break;
      case 'R': ins = instruction::RIGHT; break;
      default: ins = instruction::NONE; break;
    }
    if (snake->move(map, ins)) {
      score++;
    } else {
      return false;
    }
    return true;
  }
  void print() {
    std::cout << "Round: " << round << std::endl;
    map->print(snake);
  }
  void play() {
    while (step()) {
      round++;
      print();
    }
    score += snake->get_length();
    std::cout << "Game Over" << std::endl;
    std::cout << "Score: " << score << std::endl;
  }
};

#endif // SRC_HPP
