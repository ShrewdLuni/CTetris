#include <stdio.h>
#include <stdlib.h>
#include <windows.h>

int width;
int height;
int length;
int offset;
int falls;
int* field; 

void render_state(int state) {
  if (state == 0) {
    printf("🟩");
  }
  else if (state == 1) {
    printf("🟥");
  }
  else if (state == 2) {
    printf("🟦");
  }
}

void render(void) {
  for(int i = length - 1; i >= 0; i--) {
    render_state(field[i]);
    if ((i % width) == 0) {
      printf("\n");
    }
  }
}

void generate_tetromino(void) {
  falls = 1;
  field[length - 4] = 1;
  field[length - 5] = 1;
  field[length - 6] = 1;
  field[length - 7] = 1;
}

void update_position(void) {
  for(int i = length - 1; i >= 0; i--) {
    if (field[i] == 1) {
      printf("\nfield[i]: %d, field[i + offset]: %d == 2 and: %d <= %d, falls: %d\n", field[i], field[i+offset], i+offset, width, falls);
      if (field[i+offset] == 2 || ((i + offset) < width)) {
        field[i] = 2;
        falls = 0;
      }
      else if (falls == 1) {
        field[i] = 0;
        field[i+offset] = 1;
      } 
    }
  }
  if (falls == 0) {
    generate_tetromino();
  }
}

void clean(void) {
  system("cls");
}

void game_loop(void) {
  while (1) {
    clean();
    update_position();
    render();
    Sleep(5000);
  }
}

void initialize(void) {
  width = 10;
  height = 20;
  offset = -width;
  length = width * height;
  field = (int*)calloc(length, sizeof(int));
  system("chcp 65001");
  printf("%d, %d, %d\n", width, height, length);
  generate_tetromino();
}

int main() {
  initialize();
  game_loop();
  return 1;
}
