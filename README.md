# fsm.h

A single-header file implementation of a finite state machine in C11. The primary use case here is for games, which is why there is a `dt` arg in `tick`, and that is also why the function is named `tick` instead of `update`.

## Index

## Index

- [Usage](#usage)
- [Example: Guess the Number (1-100)](#example-guess-the-number-1-100)
- [Configuration](#configuration)
  - [FSM_ASSERT](#fsm_assert)
  - [FSM_TARGET_FPS](#fsm_target_fps)
  - [FSM_PHYSICS_DT](#fsm_physics_dt)
  - [FSM_MAX_FRAME_TIME](#fsm_max_frame_time)

## Usage

Copy and paste fsm.h wherever your headers go in your codebase and you are good to go. You do need to define an implementation once, and you can do that with `#define FSM_IMPLEMENTATION`. There is an example in the [Example](#example-guess-the-number-1-100) below.


## Example: Guess the Number (1-100)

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
    const FSMState *menu;
    const FSMState *playing;
    const FSMState *win;
} Game;

void empty_render(const FSM *f);
void empty_physics(const FSM *f, const float dt);

void menu_enter(FSM *f);
void menu_update(FSM *f, float dt);

void playing_enter(FSM *f);
void playing_update(FSM *f, float dt);

void win_enter(FSM *f);
void win_update(FSM *f, float dt);

int main(void)
{
    srand((unsigned)time(NULL));

    FSMState const menu = {
        .on_enter = menu_enter,
        .physics = empty_physics,
        .update = menu_update,
        .render = empty_render,
    };

    FSMState const playing = {
        .on_enter = playing_enter,
        .physics = empty_physics,
        .update = playing_update,
        .render = empty_render,
    };

    FSMState const win = {
        .on_enter = win_enter,
        .physics = empty_physics,
        .update = win_update,
        .render = empty_render,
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

    fsm_shutdown(&fsm);
    printf("Thanks for playing!\n");
    return 0;
}

////////////////////////////////////////////////////////////////////////////////
// Implementations
////////////////////////////////////////////////////////////////////////////////
void empty_render(const FSM *f) {}
void empty_physics(const FSM *f, const float dt) {}

//
// State - menu
//
void menu_enter(FSM *f)
{
    printf("=== GUESS THE NUMBER ===\n");
    printf("Press enter to play.\n");
}

void menu_update(FSM *f, float dt)
{
    Game *g = f->ctx;
    getchar();
    fsm_transition(f, g->playing);
}

//
// State - playing
//
void playing_enter(FSM *f)
{
    Game *g = f->ctx;
    g->target = (rand() % 100) + 1;
    g->guesses = 0;
    printf("\nI'm thinking of a number between 1 and 100.\n");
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

//
// State - win
//
void win_enter(FSM *f)
{
    Game *g = f->ctx;
    printf("\nCorrect! You got it in %d guesses.\n", g->guesses);
    printf("Press enter to play again, or type 'q' to quit.\n");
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
```

If you copy and paste the above code into an empty file named `main.c`, you can compile and run with:

```bash
gcc main.c -o number_guessing
./number_guessing
```

## Configuration

All macros are optional. Define them before including `fsm.h` to override the defaults.

### FSM_ASSERT

Override the assert function used internally. Defaults to the standard library `assert`.

```c
#include "staunch/exam.h"
#define FSM_ASSERT s_assert
#define FSM_IMPLEMENTATION
#include "fsm.h"
```

### FSM_TARGET_FPS

Sets the target framerate, which is used to derive `FSM_PHYSICS_DT`. Defaults to `60`.

```c
#define FSM_TARGET_FPS 120
#define FSM_IMPLEMENTATION
#include "fsm.h"
```

### FSM_PHYSICS_DT

The fixed timestep used for physics updates. Defaults to `(1.0f / FSM_TARGET_FPS)`. Override if you want a physics rate independent of the target framerate.

```c
#define FSM_PHYSICS_DT (1.0f / 120.0f)
#define FSM_IMPLEMENTATION
#include "fsm.h"
```

### FSM_MAX_FRAME_TIME

Maximum `dt` passed to update and the physics accumulator. Frames that exceed this slow down. Defaults to `0.25f`.

```c
#define FSM_MAX_FRAME_TIME 0.125f
#define FSM_IMPLEMENTATION
#include "fsm.h"
```