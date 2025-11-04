#include <SDL2/SDL.h>
#include <stdio.h>
#include <stdbool.h>
#include <math.h>
#define _DEFAULT_SOURCE
#include <unistd.h>
#include "function.h"

#define WINDOW_WIDTH 700
#define WINDOW_HEIGHT 920
#define FPS 60

#define ROWS 6
#define COLS 10
#define SPACING_X 20
#define SPACING_Y 20
#define BRICK_WIDTH 47
#define BRICK_HEIGHT 20

#define BALL_RADIUS 5
#define INITIAL_BALL_SPEED 5.0

#define PADDLE_WIDTH 140
#define PADDLE_HEIGHT 10
#define PADDLE_SPEED 35

typedef struct {
    int x, y;
    int width, height;
    int life;
    bool active;
} Brick;

typedef struct {
    double x, y;
    double vx, vy;
    int radius;
} Ball;

typedef struct {
    int x, y;
    int width, height;
    int speed;
} Paddle;

Brick level[ROWS][COLS];
Ball ball;
Paddle paddle;

int lives = 3;
int score = 0;
bool game_running = false;
bool game_over = false;
bool victory = false;
bool reset_requested = false;

void initialize_game(void);
void initialize_bricks(void);
void draw_game(void);
void draw_paddle(void);
void draw_ball(void);
void draw_bricks(void);
void update_ball(void);
void check_collisions(void);
bool ball_paddle_collision(void);
bool ball_brick_collision(int i, int j);
void handle_game_over(void);
void check_victory(void);
void reset_game(void);
void display_score(void);

void initialize_game(void) {
    paddle.x = WINDOW_WIDTH / 2 - PADDLE_WIDTH / 2;
    paddle.y = 900;
    paddle.width = PADDLE_WIDTH;
    paddle.height = PADDLE_HEIGHT;
    paddle.speed = PADDLE_SPEED;
    
    ball.x = WINDOW_WIDTH / 2;
    ball.y = paddle.y - 20;
    ball.vx = 0;
    ball.vy = 0;
    ball.radius = BALL_RADIUS;
    
    lives = 3;
    score = 0;
    game_running = false;
    game_over = false;
    victory = false;
    reset_requested = false;
    
    initialize_bricks();
}

void initialize_bricks(void) {
    int pos_x = SPACING_X;
    int pos_y = SPACING_Y;
    
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            level[i][j].x = pos_x;
            level[i][j].y = pos_y;
            level[i][j].width = BRICK_WIDTH;
            level[i][j].height = BRICK_HEIGHT;
            level[i][j].life = 2;
            level[i][j].active = true;
            
            pos_x += BRICK_WIDTH + SPACING_X;
        }
        pos_x = SPACING_X;
        pos_y += BRICK_HEIGHT + SPACING_Y;
    }
}

void drawGame() {
    clear();
    
    if (reset_requested) {
        reset_game();
        reset_requested = false;
    }
    
    if (!game_over) {
        draw_bricks();
        draw_paddle();
        draw_ball();
        
        if (game_running) {
            update_ball();
            check_collisions();
            check_victory();
        }
        
        handle_game_over();
    } else {
        if (victory) {
            changeColor(0, 255, 0);
        } else {
            changeColor(255, 0, 0);
            if (lives <= 0) {
                sprite(WINDOW_WIDTH/2-211, 410, "image/gameover.bmp");
            }
        }
    }
    
    display_score();
    actualize();
    usleep(1000000 / FPS);
}
void KeyPressed(SDL_Keycode touche) {
    switch (touche) {
        case SDLK_q:
        case SDLK_LEFT:
            if (paddle.x > 0) {
                paddle.x -= paddle.speed;
                if (paddle.x < 0) paddle.x = 0;
            }
            break;
        
        case SDLK_d:
        case SDLK_RIGHT:
            if (paddle.x < WINDOW_WIDTH - paddle.width) {
                paddle.x += paddle.speed;
                if (paddle.x > WINDOW_WIDTH - paddle.width) {
                    paddle.x = WINDOW_WIDTH - paddle.width;
                }
            }
            break;

        case SDLK_SPACE:
            if (!game_running && !game_over) {
                ball.vx = 0;
                ball.vy = -INITIAL_BALL_SPEED;
                game_running = true;
            } else if (game_over && lives > 0) {
                ball.x = WINDOW_WIDTH / 2;
                ball.y = paddle.y - 20;
                ball.vx = 0;
                ball.vy = 0;
                game_running = false;
                game_over = false;
            }
            break;

        case SDLK_r:
            reset_requested = true;
            break;

        case SDLK_p:
            if (!game_running && !game_over) {
                ball.vx = INITIAL_BALL_SPEED;
                ball.vy = -INITIAL_BALL_SPEED;
                game_running = true;
            }
            break;
            
        case SDLK_ESCAPE:
            freeAndTerminate();
            break;
            
        default:
            break;
    }
}
void joyButtonPressed(){
}

void gameLoop() {
    int programLaunched = 1;
    while (programLaunched == 1) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            switch (event.type) {
                case SDL_QUIT:
                    programLaunched = 0;
                    break;
                case SDL_MOUSEBUTTONUP:
                    printf("Mouse position x: %d, y: %d\n", event.motion.x, event.motion.y);
                    break;
                case SDL_KEYDOWN:
                    KeyPressed(event.key.keysym.sym);
                    break;
                case SDL_JOYBUTTONDOWN:
                    break;
                default:
                    break;
            }
        }
        
        drawGame();
    }
}

int main() {
    init(WINDOW_WIDTH, WINDOW_HEIGHT);
    initialize_game();
    gameLoop();
    printf("End of program\n");
    freeAndTerminate();
    return 0;
}

void reset_game(void) {
    initialize_game();
}

void draw_paddle(void) {
    changeColor(112, 255, 144);
    drawRect(paddle.x, paddle.y, paddle.width, paddle.height);
}

void draw_ball(void) {
    changeColor(255, 255, 255);
    drawCircle((int)ball.x, (int)ball.y, ball.radius);
}

void draw_bricks(void) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (level[i][j].active) {
                if (level[i][j].life == 2) {
                    changeColor(255, 100, 100);
                } else if (level[i][j].life == 1) {
                    changeColor(255, 200, 100);
                }
                
                drawRect(level[i][j].x, level[i][j].y, 
                        level[i][j].width, level[i][j].height);
            }
        }
    }
}

void update_ball(void) {
    ball.x += ball.vx;
    ball.y += ball.vy;
}

void check_collisions(void) {
    if (ball.x - ball.radius <= 0 || ball.x + ball.radius >= WINDOW_WIDTH) {
        ball.vx = -ball.vx;
        if (ball.x - ball.radius <= 0) ball.x = ball.radius;
        if (ball.x + ball.radius >= WINDOW_WIDTH) ball.x = WINDOW_WIDTH - ball.radius;
    }
    
    if (ball.y - ball.radius <= 0) {
        ball.vy = -ball.vy;
        ball.y = ball.radius;
    }
    
    if (ball_paddle_collision()) {
        ball.vy = -fabs(ball.vy);
        
        double paddle_center = paddle.x + paddle.width / 2.0;
        double distance_from_center = ball.x - paddle_center;
        double ratio = distance_from_center / (paddle.width / 2.0);
        
        ball.vx = ratio * INITIAL_BALL_SPEED * 1.5;
        
        if (ball.vx > INITIAL_BALL_SPEED * 2) ball.vx = INITIAL_BALL_SPEED * 2;
        if (ball.vx < -INITIAL_BALL_SPEED * 2) ball.vx = -INITIAL_BALL_SPEED * 2;
    }
    
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (level[i][j].active && ball_brick_collision(i, j)) {
                level[i][j].life--;
                if (level[i][j].life <= 0) {
                    level[i][j].active = false;
                    score += 10;
                }
                
                ball.vy = -ball.vy;
                return;
            }
        }
    }
}

bool ball_paddle_collision(void) {
    return (ball.y + ball.radius >= paddle.y &&
            ball.y - ball.radius <= paddle.y + paddle.height &&
            ball.x + ball.radius >= paddle.x &&
            ball.x - ball.radius <= paddle.x + paddle.width);
}

bool ball_brick_collision(int i, int j) {
    return (ball.x + ball.radius >= level[i][j].x &&
            ball.x - ball.radius <= level[i][j].x + level[i][j].width &&
            ball.y + ball.radius >= level[i][j].y &&
            ball.y - ball.radius <= level[i][j].y + level[i][j].height);
}

void handle_game_over(void) {
    if (ball.y > WINDOW_HEIGHT) {
        lives--;
        if (lives > 0) {
            ball.x = WINDOW_WIDTH / 2;
            ball.y = paddle.y - 20;
            ball.vx = 0;
            ball.vy = 0;
            game_running = false;
            game_over = true;
        } else {
            game_over = true;
            game_running = false;
        }
    }
}

void check_victory(void) {
    bool bricks_remaining = false;
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (level[i][j].active) {
                bricks_remaining = true;
                break;
            }
        }
        if (bricks_remaining) break;
    }
    
    if (!bricks_remaining) {
        victory = true;
        game_over = true;
        game_running = false;
    }
}

void display_score(void) {
    changeColor(255, 255, 255);
    
    for (int i = 0; i < lives; i++) {
        drawCircle(20 + i * 30, 20, 8);
    }
}

