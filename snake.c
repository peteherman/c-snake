#include <stdio.h>
#include <ncurses.h>
#include <unistd.h>
#include <string.h>
#include <stdlib.h>

typedef struct {
  int x, y;
} direction;

typedef struct {
  int x, y;
} point;

typedef struct {
  int len;
  point* body;
} snake;

void drawsnake(snake snake) {
  for (int i = 0; i < snake.len; i++) {
    mvprintw(snake.body[i].y, snake.body[i].x, "o");
  }
}

void movesnake(snake* snake, direction direction) {
  for (int i = snake->len - 1; i > 0; i--) {
    snake->body[i].x = snake->body[i-1].x;
    snake->body[i].y = snake->body[i-1].y;
  }
  snake->body[0].x += direction.x;
  snake->body[0].y += direction.y;
}

void drawborder(int height, int width) {
  for (int i = 0; i < height; i++) {
    mvprintw(i, 0, "#");
    mvprintw(i, width-1, "#");
  }
  for (int i = 0; i < width; i++) {
    mvprintw(0, i, "#");
    mvprintw(height-1, i, "#");    
  }
}

void draw_point(point point, char* c) {
  mvprintw(point.y, point.x, c);
}

void drawapple(point point) {
  draw_point(point, "a");
}

bool hit_wall(snake snake, int win_height, int win_width) {
  return snake.body[0].x == 0 || snake.body[0].x == win_width ||
    snake.body[0].y == 0 || snake.body[0].y == win_height;
}

void lose(int win_height, int win_width) {
  clear();
  drawborder(win_height, win_width);
  char * message = "You lose";
  mvprintw(win_height / 2, win_width / 2 - (strlen(message) / 2), message);
  refresh();
}

void win(int win_height, int win_width) {
  clear();
  drawborder(win_height, win_width);
  char * message = "You win";
  mvprintw(win_height / 2, win_width / 2 - (strlen(message) / 2), message);
  refresh();
}

bool hit_apple(snake snake, point apple) {  
  return snake.body[0].y == apple.y && snake.body[0].x == apple.x;
}

void grow(snake* snake) {
  snake->len += 1;
}

bool won_game(snake snake, int win_height, int win_width) {
  return snake.len == (win_height - 1) * (win_width - 1);
}


point random_point(int max_y, int max_x) {
  int randx = (rand() % (max_x-2)) + 1;
  int randy = (rand() % (max_y-2)) + 1;

  point p = {randx, randy};
  return p;
}

bool snake_collision(snake snake, point p) {
  for (int i = 1; i < snake.len; i++) {
    if (snake.body[i].x == p.x && snake.body[i].y == p.y) {
      return true;
    }
  }
  return false;
}

bool hit_self(snake snake) {
  return snake_collision(snake, snake.body[0]);
}

point new_apple_position(snake snake, int max_y, int max_x) {
  // TODO: Performance of this will degrade severely as the snake begins to
  // cover the majority of the board. Would be more performant to track the
  // squares which are NOT covered by a snake and perform a random choice over those
  // points
  point randp = random_point(max_y, max_x);
  while (snake_collision(snake, randp)) {
    randp = random_point(max_y, max_x);
  }
  return randp;
}

int main() {
  initscr();
  cbreak();
  noecho();
  timeout(0);
  clear();
  nonl();
  intrflush(stdscr, FALSE);
  keypad(stdscr, TRUE);

  int win_height = 0;
  int win_width = 0;
  getmaxyx(stdscr, win_height, win_width);

  snake snake;
  snake.body = malloc(sizeof(point) * ((win_height-2) * win_width-2));
  snake.len = 1;
  point head = {10, 10};
  snake.body[0] = head;

  direction direction;
  direction.x = 1;
  direction.y = 0;

  point apple = {15, 10};  
  while (true) {
    clear();
    drawborder(win_height, win_width);
    drawsnake(snake);
    drawapple(apple);
    refresh();

    int ch = getch();

    if (ch == '\e' || ch == 'q') {
      break;
    } else if (ch == KEY_LEFT && direction.x != -1 && direction.x != 1) {
      direction.x = -1;
      direction.y = 0;
    } else if (ch == KEY_RIGHT && direction.x != 1 && direction.x != -1) {
      direction.x = 1;
      direction.y = 0;
    } else if (ch == KEY_DOWN && direction.y != 1 && direction.y != -1) {
      direction.x = 0;
      direction.y = 1;
    } else if (ch == KEY_UP && direction.y != -1 && direction.y != 1) {
      direction.x = 0;
      direction.y = -1;
    }

    usleep(80000);

    movesnake(&snake, direction);

    if (hit_wall(snake, win_height, win_width) || hit_self(snake)) {
      lose(win_height, win_width);
      while (true) {
        if (getch() == 'q') {
          break;
        }
      }
      break;
    }
    if (hit_apple(snake, apple)) {
      grow(&snake);
      apple = new_apple_position(snake, win_height, win_width);
    }
    if (won_game(snake, win_height, win_width)) {
      win(win_height, win_width);
      break;
    }
  }
  endwin();
  return 0;
}
