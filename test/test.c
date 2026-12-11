/* Loads the built plugin with a stand-in for Holyland and the game function it hooks, and checks what the hook does.
   It is not the game: how the mod feels in play is not tested here. */
#include "host.h"

static f32 top[6] = {12.0f, 12.0f, 8.0f, 6.0f, 6.0f, 0.0f};
static f32 gain[6] = {1.2f, 0.8f, 1.2f, 1.2f, 1.2f, 0.0f};
static f32 loss[6] = {1.2f, 0.6f, 1.2f, 1.2f, 1.2f, 0.0f};
static f32 seen[3][6]; /* the tables as the game's Player_Move finds them */

static void game_move(u16 buttons, u16 pressed) {
    (void)buttons;
    (void)pressed;
    memcpy(seen[0], top, sizeof(top));
    memcpy(seen[1], gain, sizeof(gain));
    memcpy(seen[2], loss, sizeof(loss));
}

static void check(int enabled, int running, int in_water, f32 land, f32 water) {
    f32 before[3][6];
    int i;

    memcpy(before[0], top, sizeof(top));
    memcpy(before[1], gain, sizeof(gain));
    memcpy(before[2], loss, sizeof(loss));
    set("enabled", enabled);
    set("in_water", in_water);
    player.status_bits = running ? 1ULL << 35 : 0;
    ((void (*)(u16, u16))hooked("Player_Move"))(0, 0);
    for (i = 0; i < 6; i++) {
        f32 scale = i < 2 ? land : water;

        CHECK(seen[0][i] == before[0][i] * scale);
        CHECK(seen[1][i] == before[1][i] * scale);
        CHECK(seen[2][i] == before[2][i] * scale);
    }
    CHECK(memcmp(before[0], top, sizeof(top)) == 0); /* put back exactly */
    CHECK(memcmp(before[1], gain, sizeof(gain)) == 0);
    CHECK(memcmp(before[2], loss, sizeof(loss)) == 0);
}

int main(int argc, char **argv) {
    original_of("Player_Move", (void *)game_move);
    symbol_of("player_top_speed", top);
    symbol_of("player_speed_gain", gain);
    symbol_of("player_speed_loss", loss);
    load_mod(argc, argv);

    set("walk_speed", 2); /* 1.5x */
    set("run_speed", 6);  /* 3x */
    check(1, 0, 0, 1.5f, 1.0f);
    check(1, 1, 0, 3.0f, 1.0f);
    check(1, 0, 1, 1.5f, 1.5f);
    check(0, 1, 1, 1.0f, 1.0f); /* off */
    set("walk_speed", 99);      /* a choice there is none of */
    check(1, 0, 0, 1.0f, 1.0f);
    return finish();
}
