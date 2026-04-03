# fsm.h

A single-header file implementation of a finite state machine in C11. The primary use case here is for games,w hich is why there is a `dt` arg in `tick`, and that is also why the function is named `tick` instead of `update`.

## Example Usage: Guess the Number (1-100)

```c
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define FSM_IMPLEMENTATION
#include "fsm.h"

typedef struct
{
    bool running;
    int target;
    int guesses;
    FSMState const *menu;
    FSMState const *playing;
    FSMState const *win;
} Game;

////////////////////////////////////////////////////////////////////////////////
// menu
void menu_enter(FSM *f)
{
    printf("=== GUESS THE NUMBER ===\n");
    printf("Press enter to play.\n");
}

void menu_exit(FSM *f)
{
}

void menu_update(FSM *f, float dt)
{
    Game *g = f->ctx;
    getchar();
    fsm_transition(f, g->playing);
}

void menu_render(FSM const *f)
{
}

////////////////////////////////////////////////////////////////////////////////
// playing
void playing_enter(FSM *f)
{
    Game *g = f->ctx;
    g->target = (rand() % 100) + 1;
    g->guesses = 0;
    printf("\nI'm thinking of a number between 1 and 100.\n");
}

void playing_exit(FSM *f)
{
}

void playing_update(FSM *f, float dt)
{
    Game *g = f->ctx;
    int guess;

    printf("Your guess: ");
    scanf("%d", &guess);
    while (getchar() != '\n')
        ;
    g->guesses++;

    if (guess < g->target)
    {
        printf("Higher.\n");
    }
    else if (guess > g->target)
    {
        printf("Lower.\n");
    }
    else
    {
        fsm_transition(f, g->win);
    }
}

void playing_render(FSM const *f)
{
}

////////////////////////////////////////////////////////////////////////////////
// win
void win_enter(FSM *f)
{
    Game *g = f->ctx;
    printf("\nCorrect! You got it in %d guesses.\n", g->guesses);
    printf("Press enter to play again, or type 'q' to quit.\n");
}

void win_exit(FSM *f)
{
}

void win_update(FSM *f, float dt)
{
    Game *g = f->ctx;
    int c = getchar();
    if (c == 'q' || c == 'Q')
    {
        g->running = false;
    }
    else
    {
        fsm_transition(f, g->playing);
    }
}

void win_render(FSM const *f)
{
}

////////////////////////////////////////////////////////////////////////////////
// main
int main(void)
{
    srand((unsigned)time(NULL));

    FSMState const menu = {
        .enter = menu_enter,
        .update = menu_update,
        .render = menu_render,
        .exit = menu_exit,
    };

    FSMState const playing = {
        .enter = playing_enter,
        .update = playing_update,
        .render = playing_render,
        .exit = playing_exit,
    };

    FSMState const win = {
        .enter = win_enter,
        .update = win_update,
        .render = win_render,
        .exit = win_exit,
    };

    Game game = {
        .running = true,
        .menu = &menu,
        .playing = &playing,
        .win = &win,
    };

    FSM fsm;
    fsm_init(&fsm, &menu, &game);

    while (game.running)
    {
        fsm_tick(&fsm, 0.016f);
    }

    printf("Thanks for playing!\n");
    return 0;
}
```

If you copy and paste the above code into an empty file named "main.c", you can compile and run with:

```bash
gcc main.c -o number-guessing
./number_guessing
```