/* Movement Speed: faster walking and running, each on its own setting.

   Player_Move reads the row of its movement tables for the ground the player is on (player_top_speed,
   player_speed_gain, player_speed_loss: 0 ground, 1 another floor, 2 wading, 3 under water, 4 a slow ground effect),
   and multiplies the top speed by 1.6 while the player runs (PlayerState.status_bits bit 35). Around each call the
   three tables are scaled by the walk or run speed and put back after, so nothing else reading them (the sidestep
   room, the cinematic camera) sees the change. Player_Move checks collision in steps of 25 units at any speed.

   Linked to nothing of the game's: its state is found by name (api->symbol) and Player_Move hooked by name. */
#include <stddef.h>

#include "holyland_mod.h"
#include "common.h"
#include "player/player.h"

#define ROWS 6
#define LAND_ROWS 2 /* rows 0 and 1: on foot on dry ground */
#define RUNNING_BIT 35

static const HlApi *api;
static HlMod *self;
static PlayerState *player;
static f32 *top_speed, *speed_gain, *speed_loss;

static void (*move)(u16 buttons, u16 pressed);

/* the choices of mod.json's speed settings, by index */
static const f32 speeds[] = {1.0f, 1.25f, 1.5f, 1.75f, 2.0f, 2.5f, 3.0f};

static f32 speed(const char *key) {
    int index = api->setting(self, key);

    if (!api->setting(self, "enabled") || index < 0 || index >= (int)(sizeof(speeds) / sizeof(speeds[0]))) {
        return 1.0f;
    }
    return speeds[index];
}

static void fast_move(u16 buttons, u16 pressed) {
    f32 saved_top[ROWS], saved_gain[ROWS], saved_loss[ROWS];
    f32 scale = speed(((player->status_bits >> RUNNING_BIT) & 1) ? "run_speed" : "walk_speed");
    int rows = api->setting(self, "in_water") ? ROWS : LAND_ROWS;
    int i;

    if (scale == 1.0f) {
        move(buttons, pressed);
        return;
    }
    for (i = 0; i < rows; i++) {
        saved_top[i] = top_speed[i];
        saved_gain[i] = speed_gain[i];
        saved_loss[i] = speed_loss[i];
        top_speed[i] *= scale;
        speed_gain[i] *= scale;
        speed_loss[i] *= scale;
    }
    move(buttons, pressed);
    for (i = 0; i < rows; i++) {
        top_speed[i] = saved_top[i];
        speed_gain[i] = saved_gain[i];
        speed_loss[i] = saved_loss[i];
    }
}

/* the game interface this was built for (the build passes Holyland's modding/game_interface.txt) */
HL_EXPORT const char hl_mod_game_interface[] = GAME_INTERFACE;

HL_EXPORT int hl_mod_init(const HlApi *given, HlMod *mod) {
    if (given->major != HL_API_MAJOR || given->size < sizeof(HlApi)) {
        return 0;
    }
    api = given;
    self = mod;
    player = (PlayerState *)api->symbol("player_state");
    top_speed = (f32 *)api->symbol("player_top_speed");
    speed_gain = (f32 *)api->symbol("player_speed_gain");
    speed_loss = (f32 *)api->symbol("player_speed_loss");
    if (player == NULL || top_speed == NULL || speed_gain == NULL || speed_loss == NULL) {
        api->log(mod, "the game's movement tables were not found: the mod steps aside");
        return 0;
    }
    if (!api->hook(mod, "Player_Move", (void *)fast_move, (void **)&move)) {
        api->log(mod, "could not hook Player_Move: the mod steps aside");
        return 0;
    }
    api->log(mod, "walk %.2fx, run %.2fx", (double)speed("walk_speed"), (double)speed("run_speed"));
    return HL_API_MAJOR;
}
