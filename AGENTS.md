# grig-iv crkbd keymap

The keymap to edit is `keyboards/crkbd/keymaps/grig-iv/` (`keymap.c`, `config.h`, `rules.mk`). Everything else in this repo is vendored upstream QMK — leave it alone unless asked.

- Build: `qmk compile -kb crkbd -km grig-iv`. `qmk` and `python3` are not on PATH in this shell, so a build cannot be verified from here; say that instead of claiming it passed.
- Behaviour flags are deliberate, not cruft: 160 ms tapping term with per-key overrides, `PERMISSIVE_HOLD_PER_KEY`, `HOLD_ON_OTHER_KEY_PRESS_PER_KEY`, combos, caps word, OS detection, console key-event logging. Ask before removing or "cleaning up" any of them.
- Do not commit or push unless the user asks you to.
