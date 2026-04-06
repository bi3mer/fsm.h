# fsm.h

A single-header file implementation of a [finite state machine](https://en.wikipedia.org/wiki/Finite-state_machine) in C11. The primary use case is for games.

## Index

- [Usage](#usage)
- [Example: Guess the Number (1-100)](#example-guess-the-number-1-100)
- [Configuration](#configuration)
  - [FSM_ASSERT](#fsm_assert)
  - [FSM_TARGET_FPS](#fsm_target_fps)
  - [FSM_PHYSICS_DT](#fsm_physics_dt)
  - [FSM_MAX_FRAME_TIME](#fsm_max_frame_time)

## Usage

Copy and paste [fsm.h](./fsm.h) wherever your headers go in your codebase and you are good to go. You do need to define an implementation once, and you can do that with `#define FSM_IMPLEMENTATION`. There is an example in the [Example](#example-guess-the-number-1-100) below.

## Example: Guess the Number (1-100)

```c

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

The fixed timestep used for physics ticks. Defaults to `(1.0f / FSM_TARGET_FPS)`. Override if you want a physics rate independent of the target framerate.

```c
#define FSM_PHYSICS_DT (1.0f / 120.0f)
#define FSM_IMPLEMENTATION
#include "fsm.h"
```

### FSM_MAX_FRAME_TIME

Maximum `dt` passed to `tick` and the physics accumulator. Frames that exceed this slow down. Defaults to `0.25f`.

```c
#define FSM_MAX_FRAME_TIME 0.125f
#define FSM_IMPLEMENTATION
#include "fsm.h"
```
