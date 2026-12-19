#include "kernel/keyboard.h"
#include "kernel/printk.h"
#include "kernel/timer.h"
#include <kernel/tty.h>
#include <programs/pong.h>
#include <stdbool.h>

bool stop = false;

int paddle_with = 5;

int player_x = 2;
int player_y = VGA_HEIGHT / 2;

int enemy_x = VGA_WIDTH - 3;
int enemy_y = VGA_HEIGHT / 2;

#define BALL_START_X VGA_WIDTH / 2
#define BALL_START_Y VGA_HEIGHT / 2

int ball_x = BALL_START_X;
int ball_y = BALL_START_Y;
int ball_vertical_direction = 1;
int ball_horizontal_direction = 1;
int ball_speed = 1;

void draw_paddle(int x, int y) {
  for (int i = 0; i <= paddle_with; i++) {
    terminal_putentryat('|', VGA_COLOR_WHITE, x, y - i);
  }
}

void draw_ball() { terminal_putentryat('*', VGA_COLOR_WHITE, ball_x, ball_y); }

void reset_ball(int vertical_direction, int horizontal_direction) {

  ball_x = BALL_START_X;
  ball_y = BALL_START_Y;

  ball_vertical_direction = vertical_direction;
  ball_horizontal_direction = horizontal_direction;
}

void draw_border() {
  for (int x = 0; x < VGA_WIDTH; x++) {
    terminal_putentryat('#', VGA_COLOR_WHITE, x, 0);
    terminal_putentryat('#', VGA_COLOR_WHITE, x, VGA_HEIGHT - 1);
  }

  for (int y = 0; y < VGA_HEIGHT; y++) {
    terminal_putentryat('#', VGA_COLOR_WHITE, 0, y);
    terminal_putentryat('#', VGA_COLOR_WHITE, VGA_WIDTH - 1, y);
  }

  for (int y = 0; y < VGA_HEIGHT; y++) {
    terminal_putentryat('#', VGA_COLOR_WHITE, VGA_WIDTH / 2, y);
  }
}

void update_player() {
  char pressed_key = get_pressed_key();

  if (pressed_key == 'w' && player_y - paddle_with > 1) {
    player_y--;
  } else if (pressed_key == 's' && player_y < VGA_HEIGHT - 2) {
    player_y++;
  } else if (pressed_key == 'q') {
    stop = true;
  }
}

void update_ball() {
  if (ball_x <= 2) {
    if (get_char(ball_x, ball_y) != ' ') {
      int hit_spot = ball_y - (player_y - paddle_with / 2);

      if (hit_spot >= 1) {
        ball_vertical_direction = -1;
      } else if (hit_spot <= -1) {
        ball_vertical_direction = 1;
      } else {
        ball_vertical_direction = 0;
      }

      ball_horizontal_direction = -1;
    } else {
      reset_ball(1, -1);
    }
  }

  if (ball_x >= VGA_WIDTH - 3) {
    if (get_char(ball_x, ball_y) != ' ') {
      int hit_spot = ball_y - (enemy_y - paddle_with / 2);

      if (hit_spot >= 1) {
        ball_vertical_direction = -1;
      } else if (hit_spot <= -1) {
        ball_vertical_direction = 1;
      } else {
        ball_vertical_direction = 0;
      }

      ball_horizontal_direction = 1;
    } else {
      reset_ball(1, 1);
    }
  }

  if (ball_y <= 1) {
    ball_vertical_direction = -1;
  }
  if (ball_y >= VGA_HEIGHT - 2) {
    ball_vertical_direction = 1;
  }

  ball_y -= ball_vertical_direction * ball_speed;
  ball_x -= ball_horizontal_direction * ball_speed;
}

int frame = 0;
void update_enemy() {

  enemy_y = ball_y;

  if (enemy_y < paddle_with + 1) {
    enemy_y = paddle_with + 1;
  } else if (enemy_y > VGA_HEIGHT - 2) {
    enemy_y = VGA_HEIGHT - 2;
  }
}

void update() {
  update_player();

  update_ball();

  update_enemy();
}

void exec_pong(void) {

  for (;;) {
    if (stop) {
      break;
    }

    clear_tty();

    draw_border();

    draw_paddle(player_x, player_y);
    draw_paddle(enemy_x, enemy_y);

    update();
    draw_ball();

    sleep(70);
  }
  clear_tty();
  stop = false;
}
