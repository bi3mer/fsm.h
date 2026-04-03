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
 * Physics runs on a fixed timestep. States that don't need
 * physics can leave the callback NULL.
 *
 * Optionally define before including:
 *   #define FSM_TARGET_FPS 60       (default, derives physics dt)
 *   #define FSM_PHYSICS_DT (1.0f / FSM_TARGET_FPS)  (override if needed)
 *   #define FSM_MAX_FRAME_TIME 0.25f (clamps dt to prevent spiral)
 */

#ifndef FSM_H
#define FSM_H

typedef struct FSM FSM;

typedef struct
{
    void (*enter)(FSM *fsm);
    void (*update)(FSM *fsm, const float dt);
    void (*physics)(FSM const *fsm, const float fixed_dt);
    void (*render)(FSM const *fsm);
    void (*exit)(FSM *fsm);
} FSMState;

struct FSM
{
    FSMState const *current;
    FSMState const *previous;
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

#include <assert.h>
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

static float fsm_min(float a, float b)
{
    return a < b ? a : b;
}

void fsm_init(FSM *fsm, FSMState const *initial, void *ctx)
{
    assert(initial);
    assert(initial->enter);

    fsm->previous = NULL;
    fsm->current = initial;
    fsm->ctx = ctx;
    fsm->physics_accumulator = 0.0f;
    fsm->current->enter(fsm);
}

void fsm_transition(FSM *fsm, FSMState const *next)
{
    assert(fsm->current);
    assert(fsm->current->exit);
    assert(next);
    assert(next->enter);

    fsm->current->exit(fsm);
    fsm->previous = fsm->current;
    fsm->current = next;
    fsm->physics_accumulator = 0.0f;
    fsm->current->enter(fsm);
}

void fsm_revert(FSM *fsm)
{
    assert(fsm->previous);
    fsm_transition(fsm, fsm->previous);
}

void fsm_shutdown(FSM *fsm)
{
    assert(fsm->current);
    assert(fsm->current->exit);

    fsm->current->exit(fsm);
    fsm->current = NULL;
    fsm->previous = NULL;
}

void fsm_tick(FSM *fsm, float dt)
{
    assert(fsm->current);
    assert(fsm->current->update);
    assert(fsm->current->render);

    float clamped = fsm_min(FSM_MAX_FRAME_TIME, dt);

    if (fsm->current->physics)
    {
        fsm->physics_accumulator += clamped;
        while (fsm->physics_accumulator >= FSM_PHYSICS_DT)
        {
            fsm->current->physics(fsm, FSM_PHYSICS_DT);
            fsm->physics_accumulator -= FSM_PHYSICS_DT;
        }
    }

    fsm->current->update(fsm, clamped);
    fsm->current->render(fsm);
}

#endif /* FSM_IMPLEMENTATION */
