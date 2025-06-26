/* Copyright 2019 Danny Nguyen <danny@keeb.io>
 * Copyright 2021 Harley Laue <losinggeneration@gmail.com>
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */
#include QMK_KEYBOARD_H

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <math.h>

void dance_jinx_socials(tap_dance_state_t *state, void *user_data);

enum tap_dance_keycodes {
  TD_JINXSOCIALS,
};


enum bdn9_custom_keycodes {
  JINXHYPE = SAFE_RANGE,
  JINXHYPE_RND,
  JINXLOVE,
  JINXRAIDERS,
  JINXSOCIALS,
  JINXPATREON,
  JINXMORE,
  JINXDISCORD,
  JINXYT,
  JINXPOP,
  JINXMARKER,
  JINXCOMMISSION,
  JINXEND,
  JINXHOST,
  JINXPOLY,
  JINXEMOTE,
};

enum encoder_names {
  _LEFT,
  _RIGHT,
  _MIDDLE,
};

tap_dance_action_t tap_dance_actions[] = {
  [TD_JINXSOCIALS] = ACTION_TAP_DANCE_FN(dance_jinx_socials),
};

const char *jinx_hype[] = {
  "jinxyxAYAYA",
  "jinxyxAlien",
  "jinxyxAngy",
  "jinxyxBaked",
  "jinxyxCake",
  "jinxyxChefs",
  "jinxyxCozy",
  "jinxyxD",
  "jinxyxDed",
  "jinxyxFangs",
  "jinxyxGasm",
  "jinxyxHeadpat",
  "jinxyxHigh",
  "jinxyxHype",
  "jinxyxImBaby",
  "jinxyxJinx",
  "jinxyxL",
  "jinxyxLit",
  "jinxyxLoot",
  "jinxyxLove",
  "jinxyxMusic",
  "jinxyxNoods",
  "jinxyxNya",
  "jinxyxO",
  "jinxyxOwo",
  "jinxyxPanic",
  "jinxyxPantsu",
  "jinxyxR",
  "jinxyxRaid",
  "jinxyxReally",
  "jinxyxRude",
  "jinxyxSing",
  "jinxyxSkirt",
  "jinxyxSteppy",
  "jinxyxZzz",
};

const uint8_t jinx_hype_size = sizeof jinx_hype / sizeof *jinx_hype;

const char *twitch_mod[] = {
  "",
  "_HF",
  "_SG",
};

const uint8_t twitch_mod_size = sizeof twitch_mod / sizeof *twitch_mod;

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    /*
        | Knob 1: Vol Dn/Up | Knob 2:     | Knob 2: Page Dn/Up |
        | Press: /emoteonly | Press: !host| Press: !commission |
        | Hold: Layer 2     | Jinx Hype   | !love              |
        | !socials          | !discord    | !asmryt            |
     */
    [0] = LAYOUT(
        JINXEMOTE   ,    JINXHOST, JINXCOMMISSION,
        MO(1)      ,    JINXHYPE, JINXLOVE,
        JINXSOCIALS, JINXDISCORD, JINXYT
    ),
    /*
        | Knob 1: Vol Dn/Up | Knob 2:       | Knob 2: Page Dn/Up |
        | Press:QK_BOOT     | Press:        | Press: !r !nsr !rs |
        |                   | Jinx Rnd Hype | RGB Mode           |
        | !pop              | !marker       | !raiders           |
     */
    [1] = LAYOUT(
       QK_BOOT ,      BL_STEP, JINXEND,
        _______, JINXHYPE_RND, RGB_MOD,
        JINXPOP,   JINXMARKER, JINXRAIDERS
    ),
};

void dance_jinx_socials(tap_dance_state_t *state, void *user_data) {
    if (state->count == 1) {
      /*register_code16(JINXSOCIALS);*/
      /*TAP(JINXSOCIALS);*/
      reset_tap_dance(state);
    } else if (state->count == 2) {
      /*TAP(JINXSOCIALS);*/
      /*register_code16(JINXMORE);*/
      reset_tap_dance(state);
    }
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
  switch (keycode) {
  case JINXHYPE:
    if (record->event.pressed) {
      SEND_STRING("jinxyxHype jinxyxLove jinxyxAYAYA jinxyxChefs jinxyxCozy jinxyxSteppy jinxyxNya jinxyxPantsu jinxyxMusic jinxyxGasm jinxyxSkirt jinxyxMusic jinxyxPantsu jinxyxNya jinxyxSteppy jinxyxCozy jinxyxChefs jinxyxAYAYA jinxyxLove jinxyxHype" SS_TAP(X_ENTER));
    }
    break;
  case JINXLOVE:
    if (record->event.pressed) {
      SEND_STRING("!love" SS_TAP(X_ENTER));
    }
    break;
  case JINXHYPE_RND:
    if (record->event.pressed) {
      srand(timer_read());
      for(uint8_t i = 0; i < 15; i++) {
        send_string(jinx_hype[rand() % jinx_hype_size]);
        send_string(twitch_mod[rand() % twitch_mod_size]);
        SEND_STRING(" ");
      }
      SEND_STRING(SS_TAP(X_ENTER));
    }
    break;
  case JINXSOCIALS:
    if (record->event.pressed) {
      SEND_STRING("!socials" SS_TAP(X_ENTER));
    }
    break;
  case JINXDISCORD:
    if (record->event.pressed) {
      SEND_STRING("!discord" SS_TAP(X_ENTER));
    }
    break;
  case JINXYT:
    if (record->event.pressed) {
      SEND_STRING("!asmryt" SS_TAP(X_ENTER));
    }
    break;
  case JINXRAIDERS:
    if (record->event.pressed) {
      SEND_STRING("!raiders" SS_TAP(X_ENTER));
    }
    break;
  case JINXMARKER:
    if (record->event.pressed) {
      SEND_STRING("!marker" SS_TAP(X_ENTER));
    }
    break;
  case JINXMORE:
    if (record->event.pressed) {
      SEND_STRING("!more" SS_TAP(X_ENTER));
    }
    break;
  case JINXPOP:
    if (record->event.pressed) {
      SEND_STRING("!pop" SS_TAP(X_ENTER));
    }
    break;
  case JINXHOST:
    if (record->event.pressed) {
      SEND_STRING("!host" SS_TAP(X_ENTER));
    }
    break;
  case JINXPOLY:
    if (record->event.pressed) {
      SEND_STRING("!politics" SS_TAP(X_ENTER));
    }
    break;
  case JINXEMOTE:
    if (record->event.pressed) {
      SEND_STRING("/emoteonly " SS_TAP(X_ENTER));
    }
    break;
  case JINXEND:
    if (record->event.pressed) {
      SEND_STRING("!r" SS_TAP(X_ENTER) SS_DELAY(500)
          "!rs" SS_TAP(X_ENTER) SS_DELAY(500)
          "!nsr" SS_TAP(X_ENTER));
    }
    break;
  case JINXCOMMISSION:
    if (record->event.pressed) {
      SEND_STRING("!commission ");
    }
    break;
  }

  return true;
}

void encoder_update_user(uint8_t index, bool clockwise) {
    if (index == _LEFT) {
        if (clockwise) {
            tap_code(KC_VOLU);
        } else {
            tap_code(KC_VOLD);
        }
    }
    else if (index == _MIDDLE) {
        if (clockwise) {
            tap_code(KC_DOWN);
        } else {
            tap_code(KC_UP);
        }
    }
    else if (index == _RIGHT) {
        if (clockwise) {
            tap_code(KC_PGDN);
        } else {
            tap_code(KC_PGUP);
        }
    }
}
