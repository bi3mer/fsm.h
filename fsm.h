/*
 * fsm.h — single-header finite state machine
 *
 * Usage:
 *   #define FSM_IMPLEMENTATION
 *   #include "fsm.h"
 *
 *   In all other files, just:
 *   #include "fsm.h"
 *
 * Each state must define tick, physics_tick, and render.
 * on_enter and on_exit are optional.
 *
 * Optionally define before including:
 *   #define FSM_ASSERT s_assert                      (default: assert)
 *   #define FSM_TARGET_FPS 60                        (default, derives physics dt)
 *   #define FSM_PHYSICS_DT (1.0f / FSM_TARGET_FPS)   (override if needed)
 *   #define FSM_MAX_FRAME_TIME 0.25f                 (clamps dt to prevent spiral)
 */

#ifndef FSM_H
#define FSM_H

typedef struct FSM FSM;

typedef struct
{
    void (*on_enter)(FSM *fsm);
    void (*physics_tick)(const FSM *fsm, const float fixed_dt);
    void (*tick)(FSM *fsm, const float dt);
    void (*render)(const FSM *fsm);
    void (*on_exit)(FSM *fsm);
} FSMState;

struct FSM
{
    const FSMState *current;
    const FSMState *previous;
    void *ctx;
    float physics_accumulator;
};

void fsm_init(FSM *fsm, FSMState const *initial, void *ctx);
void fsm_transition(FSM *fsm, FSMState const *next);
void fsm_revert(FSM *fsm);
void fsm_shutdown(FSM *fsm);
void fsm_tick(FSM *fsm, float dt);

#endif /* FSM_H */

/* -------------------------------------------------------- */

#ifdef FSM_IMPLEMENTATION

#ifndef FSM_ASSERT
#include <assert.h>
#define FSM_ASSERT assert
#endif
#include <stddef.h>

#ifndef FSM_TARGET_FPS
#define FSM_TARGET_FPS 60
#endif

#ifndef FSM_PHYSICS_DT
#define FSM_PHYSICS_DT (1.0f / FSM_TARGET_FPS)
#endif

#ifndef FSM_MAX_FRAME_TIME
#define FSM_MAX_FRAME_TIME 0.25f
#endif

static float __fsm_min(float a, float b)
{
    return a < b ? a : b;
}

void fsm_init(FSM *fsm, FSMState const *initial, void *ctx)
{
    FSM_ASSERT(initial);

    fsm->previous = NULL;
    fsm->current = initial;
    fsm->ctx = ctx;
    fsm->physics_accumulator = 0.0f;

    if (fsm->current->on_enter)
    {
        fsm->current->on_enter(fsm);
    }
}

void fsm_transition(FSM *fsm, FSMState const *next)
{
    FSM_ASSERT(fsm->current);
    FSM_ASSERT(next);

    if (fsm->current->on_exit)
    {
        fsm->current->on_exit(fsm);
    }

    fsm->previous = fsm->current;
    fsm->current = next;
    fsm->physics_accumulator = 0.0f;

    if (fsm->current->on_enter)
    {
        fsm->current->on_enter(fsm);
    }
}

void fsm_revert(FSM *fsm)
{
    FSM_ASSERT(fsm->previous);
    fsm_transition(fsm, fsm->previous);
}

void fsm_shutdown(FSM *fsm)
{
    FSM_ASSERT(fsm->current);

    if (fsm->current->on_exit)
    {
        fsm->current->on_exit(fsm);
    }

    fsm->current = NULL;
    fsm->previous = NULL;
}

void fsm_tick(FSM *fsm, float dt)
{
    FSM_ASSERT(fsm->current);
    FSM_ASSERT(fsm->current->tick);
    FSM_ASSERT(fsm->current->physics_tick);
    FSM_ASSERT(fsm->current->render);

    const float clamped = __fsm_min(FSM_MAX_FRAME_TIME, dt);

    fsm->physics_accumulator += clamped;
    while (fsm->physics_accumulator >= FSM_PHYSICS_DT)
    {
        fsm->current->physics_tick(fsm, FSM_PHYSICS_DT);
        fsm->physics_accumulator -= FSM_PHYSICS_DT;
    }

    fsm->current->tick(fsm, clamped);
    fsm->current->render(fsm);
}

#endif /* FSM_IMPLEMENTATION */