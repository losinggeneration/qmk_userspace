#pragma once
#if !defined(LG_DISABLE_TAP_DANCES)

void dance_ctl_ctlalt_each(tap_dance_state_t *state, void *user_data);
void dance_ctl_ctlalt_reset(tap_dance_state_t *state, void *user_data);
void dance_adj_each(tap_dance_state_t *state, void *user_data);
void dance_adj_finish(tap_dance_state_t *state, void *user_data);
void dance_adj_reset(tap_dance_state_t *state, void *user_data);

/* Tap dance keycodes */
enum tap_dance_keycodes {
    TD_CTL_CTLALT = 0,
    TD_LGUI_RGUI,
    TD_LALT_RALT,
    TD_ADJUST,
};


tap_dance_action_t tap_dance_actions[] = {
    [TD_CTL_CTLALT] = ACTION_TAP_DANCE_FN_ADVANCED(dance_ctl_ctlalt_each, NULL, dance_ctl_ctlalt_reset),
    [TD_LGUI_RGUI]  = ACTION_TAP_DANCE_DOUBLE(KC_LGUI, KC_RGUI),
    [TD_LALT_RALT]  = ACTION_TAP_DANCE_DOUBLE(KC_LALT, KC_RALT),
    [TD_ADJUST]     = ACTION_TAP_DANCE_FN_ADVANCED(dance_adj_each, dance_adj_finish, dance_adj_reset),
};

#endif
