/* SPDX-License-Identifier: MPL-2.0 */
#include <assert.h>
#include "coral_chord.h"

static int find_key(int role, int wanted_index)
{
    int key, index;
    for (key = 0; key < CORAL_NKEYS; key++)
        if (coral_key_role(key, &index) == role && index == wanted_index)
            return key;
    return -1;
}

int main(void)
{
    coral_chord_config_t cfg;
    coral_chord_t chord;
    int button0 = find_key(CORAL_ROLE_BUTTON, 0);
    int button1 = find_key(CORAL_ROLE_BUTTON, 1);
    int root = find_key(CORAL_ROLE_ROOT, 4);

    assert(button0 >= 0 && button1 >= 0 && root >= 0);
    coral_chord_defaults(&cfg);
    coral_chord_init(&chord, &cfg);

    coral_chord_key(&chord, button0, 1);
    coral_chord_key(&chord, button0, 0);
    assert(chord.locked == 1u);

    coral_chord_key(&chord, root, 1);
    assert(chord.out.sounding && chord.out.n == 4);
    assert(chord.out.root_pc == 0);

    cfg.tonic = 2;
    coral_chord_config(&chord, &cfg);
    assert(chord.out.sounding && chord.out.root_pc == 2);

    coral_chord_key(&chord, button1, 1);
    coral_chord_key(&chord, button1, 0);
    assert(chord.locked == 2u);
    assert(chord.out.form.add == CORAL_A_7);

    coral_chord_key(&chord, root, 0);
    assert(!chord.out.sounding);
    coral_chord_key(&chord, root, 1);
    assert(chord.out.sounding && chord.out.form.add == CORAL_A_7);

    coral_chord_key(&chord, button1, 1);
    coral_chord_key(&chord, button1, 0);
    assert(chord.locked == 0);
    assert(chord.out.single);

    return 0;
}
