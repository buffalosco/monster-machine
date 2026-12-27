/* Pure CoralFlower music-model logic: scales, chord forms, key layout,
 * Lock state, root notes and bass notes. No graphics, audio or USB code.
 */
#ifndef LOOM_CORAL_CHORD_H
#define LOOM_CORAL_CHORD_H

#include <stdint.h>

#define CORAL_NKEYS 27
#define CORAL_NUPPER 11
#define CORAL_NLOWER 16
#define CORAL_TOP_NBTN 11
#define CORAL_MAX_NOTES 12
#define CORAL_MAX_ROOTS 16
#define CORAL_KEY_EXT 32
#define CORAL_OFF_ADD 0xFFFFu
#define CORAL_OCT_BASE (-1)

enum {
    CORAL_SC_MAJOR = 0, CORAL_SC_MINOR, CORAL_SC_MAJ_PENT, CORAL_SC_MIN_PENT,
    CORAL_SC_DORIAN, CORAL_SC_MIXOLYDIAN, CORAL_SC_LYDIAN, CORAL_SC_PHRYGIAN,
    CORAL_SC_LOCRIAN, CORAL_SC_HARM_MINOR, CORAL_SC_MEL_MINOR, CORAL_SC_BLUES,
    CORAL_SC_MAJ_BLUES, CORAL_SC_HARM_MAJOR, CORAL_SC_PHRYG_DOM, CORAL_SC_LYD_DOM,
    CORAL_SC_ALTERED, CORAL_SC_WHOLE, CORAL_SC_DIM_WH, CORAL_SC_DIM_HW,
    CORAL_SC_HUNGARIAN, CORAL_SC_DOUBLE_HARM, CORAL_SC_HIRAJOSHI, CORAL_SC_IN_SEN,
    CORAL_SC_IWATO, CORAL_SC_KUMOI, CORAL_SC_CHROMATIC, CORAL_NSCALES
};

typedef struct {
    uint16_t mask;
} coral_scale_t;

extern const coral_scale_t CORAL_SCALES[CORAL_NSCALES];

int coral_scale_size(int scale);
int coral_scale_step(int scale, int n);
int coral_scale_index(int scale, int semitone);
int coral_snap_note(int scale, int tonic, int note, int up_on_tie);

enum {
    CORAL_T_NONE = 0, CORAL_T_MAJ, CORAL_T_MIN, CORAL_T_DIM,
    CORAL_T_AUG, CORAL_T_SUS2, CORAL_T_SUS4, CORAL_T_POWER, CORAL_NTYPES
};

enum {
    CORAL_A_6 = 1u << 0,
    CORAL_A_b7 = 1u << 1,
    CORAL_A_7 = 1u << 2,
    CORAL_A_9 = 1u << 3,
    CORAL_A_b9 = 1u << 4,
    CORAL_A_s9 = 1u << 5,
    CORAL_A_11 = 1u << 6,
    CORAL_A_s11 = 1u << 7,
    CORAL_A_13 = 1u << 8,
    CORAL_A_2 = 1u << 9,
    CORAL_A_4 = 1u << 10,
    CORAL_A_bb7 = 1u << 11
};

#define CORAL_TYPE_DEFAULT 0xFFu

typedef struct {
    uint8_t type;
    uint16_t add;
    int8_t inv;
    uint8_t bass;
} coral_form_t;

#define CORAL_INV_AUTO (-1)

uint32_t coral_form_mask(const coral_form_t *form);
int coral_mask_tones(uint32_t mask, int16_t out[CORAL_MAX_NOTES]);
uint32_t coral_mask_snap(uint32_t mask, int root_pc, int scale, int tonic);
uint32_t coral_diatonic_mask(int scale, int tonic, int root_pc, int n);
int coral_mask_type(uint32_t mask);
coral_form_t coral_merge_forms(const coral_form_t *forms, int n);

enum { CORAL_Q_OFF = 0, CORAL_Q_BASIC, CORAL_Q_FULL };
enum { CORAL_ROLE_NONE = 0, CORAL_ROLE_ROOT, CORAL_ROLE_BUTTON };

typedef struct {
    uint8_t quantize;
    uint8_t tonic;
    uint8_t scale;
    int8_t octave;
    coral_form_t top[CORAL_TOP_NBTN];
} coral_chord_config_t;

typedef struct {
    uint8_t sounding;
    uint8_t single;
    uint8_t n;
    uint8_t note[CORAL_MAX_NOTES];
    uint8_t root_pc;
    uint8_t root_note;
    uint32_t mask;
    uint8_t type;
    int8_t bass_pc;
    uint8_t inv;
    coral_form_t form;
    uint16_t buttons;
    uint8_t hold;
} coral_chord_output_t;

typedef struct {
    coral_chord_config_t cfg;
    uint16_t held;
    uint16_t gesture;
    uint16_t locked;
    uint8_t toggle;
    uint8_t keep;
    uint16_t play;
    uint8_t bare;
    uint32_t stamp[CORAL_TOP_NBTN];
    uint32_t clock;
    uint8_t hold;
    uint8_t nroots;
    uint8_t root_key[CORAL_MAX_ROOTS];
    uint8_t root_down[CORAL_MAX_ROOTS];
    coral_chord_output_t out;
} coral_chord_t;

void coral_chord_defaults(coral_chord_config_t *cfg);
void coral_chord_init(coral_chord_t *chord, const coral_chord_config_t *cfg);
void coral_chord_config(coral_chord_t *chord, const coral_chord_config_t *cfg);
int coral_chord_key(coral_chord_t *chord, int key, int down);
void coral_chord_reset(coral_chord_t *chord);

int coral_key_is_upper(int key);
int coral_key_role(int key, int *index);
int coral_key_role_config(const coral_chord_config_t *cfg, int key, int *index);
int coral_key_root_note(const coral_chord_config_t *cfg, int key);
const coral_form_t *coral_button_form(const coral_chord_config_t *cfg, int button);
int coral_is_off(const coral_chord_config_t *cfg, int button);

int coral_voice(int root_note, uint32_t mask, int inversion, uint8_t out[CORAL_MAX_NOTES]);
int coral_bass_pc(int root_pc, uint32_t mask, int degree);

#endif
