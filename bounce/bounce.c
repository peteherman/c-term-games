#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <unistd.h>
#include <math.h>
#include <time.h>

typedef struct {
  double x;
  double y;
} point;

typedef struct {
  double x;
  double y;
} direction;

direction random_direction() {
  double angle = ((double)rand() / RAND_MAX) * 2.0 * M_PI;

  direction d;
  d.x = cos(angle);
  d.y = sin(angle);

  return d;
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

void moveball(point* ball, direction d, double speed) {
  ball->x += d.x * speed;
  ball->y += d.y * speed;
}

int max(int a, int b) {
  if (a >= b) 
    return a;
  return b;
}

int min(int a, int b) {
  if (a <= b) 
    return a;
  return b;
}

void drawball(point ball, int maxy, int maxx) {
  int y = min(max((int)ball.y, 1), maxy-2); 
  int x = min(max((int)ball.x, 1), maxx-2);
  
  mvprintw(y, x, "o");
}

void handle_collisions(point* ball, direction* d, int maxx, int maxy) {
  if (ball->x <= 1) {
    ball->x = 1;
    d->x *= -1;
  } else if (ball->x >= maxx - 2) {
    ball->x = maxx - 2;
    d->x *= -1;
  }

  if (ball->y <= 1) {
    ball->y = 1;
    d->y *= -1;
  } else if (ball->y >= maxy - 2) {
    ball->y = maxy - 2;
    d->y *= -1;
  }
}

int main() {
  srand(time(NULL));  
  initscr();
  cbreak();
  noecho();
  nonl();

  int win_height = 0;
  int win_width = 0;
  getmaxyx(stdscr, win_height, win_width);

  point ball = {10, 10};
  direction direction = random_direction();
  double speed = 1.0;

  while (true) {
    clear();
    
    // physics
    moveball(&ball, direction, speed);
    handle_collisions(&ball, &direction, win_width, win_height);

    // render
    drawborder(win_height, win_width);
    drawball(ball, win_height, win_width);
    refresh();   
    usleep(20000);
  }
}
