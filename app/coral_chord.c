/* Pure CoralFlower music-model logic (no screens, plant graphics, audio or USB).
 */
#include "coral_chord.h"

#define CORAL_M7(a,b,c,d,e,f,g) ((uint16_t)((1u<<(a))|(1u<<(b))|(1u<<(c))|(1u<<(d))|(1u<<(e))|(1u<<(f))|(1u<<(g))))
#define CORAL_M6(a,b,c,d,e,f) ((uint16_t)((1u<<(a))|(1u<<(b))|(1u<<(c))|(1u<<(d))|(1u<<(e))|(1u<<(f))))
#define CORAL_M8(a,b,c,d,e,f,g,h) ((uint16_t)((1u<<(a))|(1u<<(b))|(1u<<(c))|(1u<<(d))|(1u<<(e))|(1u<<(f))|(1u<<(g))|(1u<<(h))))
#define CORAL_M5(a,b,c,d,e) ((uint16_t)((1u<<(a))|(1u<<(b))|(1u<<(c))|(1u<<(d))|(1u<<(e))))

const coral_scale_t CORAL_SCALES[CORAL_NSCALES] = {
    {CORAL_M7(0,2,4,5,7,9,11)}, {CORAL_M7(0,2,3,5,7,8,10)},
    {CORAL_M5(0,2,4,7,9)}, {CORAL_M5(0,3,5,7,10)},
    {CORAL_M7(0,2,3,5,7,9,10)}, {CORAL_M7(0,2,4,5,7,9,10)},
    {CORAL_M7(0,2,4,6,7,9,11)}, {CORAL_M7(0,1,3,5,7,8,10)},
    {CORAL_M7(0,1,3,5,6,8,10)}, {CORAL_M7(0,2,3,5,7,8,11)},
    {CORAL_M7(0,2,3,5,7,9,11)}, {CORAL_M6(0,3,5,6,7,10)},
    {CORAL_M6(0,2,3,4,7,9)}, {CORAL_M7(0,2,4,5,7,8,11)},
    {CORAL_M7(0,1,4,5,7,8,10)}, {CORAL_M7(0,2,4,6,7,9,10)},
    {CORAL_M7(0,1,3,4,6,8,10)}, {CORAL_M6(0,2,4,6,8,10)},
    {CORAL_M8(0,2,3,5,6,8,9,11)}, {CORAL_M8(0,1,3,4,6,7,9,10)},
    {CORAL_M7(0,2,3,6,7,8,11)}, {CORAL_M7(0,1,4,5,7,8,11)},
    {CORAL_M5(0,2,3,7,8)}, {CORAL_M5(0,1,5,7,10)},
    {CORAL_M5(0,1,5,6,10)}, {CORAL_M5(0,2,3,7,9)},
    {0x0FFFu}
};

static int coral_pc12(int v) { return ((v % 12) + 12) % 12; }
static int coral_clampi(int v, int lo, int hi) { return v < lo ? lo : v > hi ? hi : v; }

static uint16_t coral_scale_mask(int scale)
{
    return scale >= 0 && scale < CORAL_NSCALES ? CORAL_SCALES[scale].mask : CORAL_SCALES[0].mask;
}

int coral_scale_size(int scale)
{
    uint16_t m = coral_scale_mask(scale);
    int n = 0;
    while (m) { n += (int)(m & 1u); m >>= 1; }
    return n;
}

int coral_scale_step(int scale, int n)
{
    uint16_t m = coral_scale_mask(scale);
    int size = coral_scale_size(scale), oct, idx, i, k = 0;
    oct = n >= 0 ? n / size : -((-n + size - 1) / size);
    idx = n - oct * size;
    for (i = 0; i < 12; i++) {
        if ((m >> i) & 1u) {
            if (k == idx) return oct * 12 + i;
            k++;
        }
    }
    return oct * 12;
}

int coral_scale_index(int scale, int semitone)
{
    uint16_t m = coral_scale_mask(scale);
    int i, k = 0, t = coral_pc12(semitone);
    if (!((m >> t) & 1u)) return -1;
    for (i = 0; i < t; i++) k += (int)((m >> i) & 1u);
    return k;
}

int coral_snap_note(int scale, int tonic, int note, int up_on_tie)
{
    uint16_t m = coral_scale_mask(scale);
    int rel = coral_pc12(note - tonic), d;
    if ((m >> rel) & 1u) return note;
    for (d = 1; d < 12; d++) {
        int up = (m >> coral_pc12(rel + d)) & 1u;
        int dn = (m >> coral_pc12(rel - d)) & 1u;
        if (up && dn) return up_on_tie ? note + d : note - d;
        if (up) return note + d;
        if (dn) return note - d;
    }
    return note;
}

static const uint32_t CORAL_TYPE_MASK[CORAL_NTYPES] = {
    1u << 0,
    (1u << 0)|(1u << 4)|(1u << 7),
    (1u << 0)|(1u << 3)|(1u << 7),
    (1u << 0)|(1u << 3)|(1u << 6),
    (1u << 0)|(1u << 4)|(1u << 8),
    (1u << 0)|(1u << 2)|(1u << 7),
    (1u << 0)|(1u << 5)|(1u << 7),
    (1u << 0)|(1u << 7)
};

static const int16_t CORAL_ADD_SEMI[12] = {9,10,11,14,13,15,17,18,21,2,5,9};

uint32_t coral_form_mask(const coral_form_t *form)
{
    uint32_t m = CORAL_TYPE_MASK[form->type < CORAL_NTYPES ? form->type : CORAL_T_MAJ];
    int i;
    for (i = 0; i < 12; i++)
        if ((form->add >> i) & 1u)
            m |= 1u << CORAL_ADD_SEMI[i];
    return m & 0xFFFFFFu;
}

int coral_mask_tones(uint32_t mask, int16_t out[CORAL_MAX_NOTES])
{
    int i, n = 0;
    for (i = 0; i < 24 && n < CORAL_MAX_NOTES; i++)
        if ((mask >> i) & 1u) out[n++] = (int16_t)i;
    return n;
}

uint32_t coral_mask_snap(uint32_t mask, int root_pc, int scale, int tonic)
{
    static const int16_t cls[12] = {1,2,2,3,3,4,5,5,5,6,7,7};
    uint32_t out = 1u;
    int i;
    for (i = 1; i < 24; i++) {
        if ((mask >> i) & 1u) {
            int note = root_pc + i;
            int up = coral_snap_note(scale, tonic, note, 1);
            int dn = coral_snap_note(scale, tonic, note, 0);
            int cu = cls[coral_pc12(up - root_pc)], cd = cls[coral_pc12(dn - root_pc)], c = cls[i % 12];
            int pick, s;
            if (up == dn || (cu == c && cd != c)) pick = up;
            else if (cd == c && cu != c) pick = dn;
            else if (up - note != note - dn) pick = up - note < note - dn ? up : dn;
            else pick = ((out >> (up - root_pc)) & 1u) ? dn : up;
            s = pick - root_pc;
            if (s > 0 && s < 24) out |= 1u << s;
        }
    }
    return out;
}

uint32_t coral_diatonic_mask(int scale, int tonic, int root_pc, int n)
{
    int idx = coral_scale_index(scale, root_pc - tonic), base, k;
    uint32_t m = 1u;
    if (idx < 0) return CORAL_TYPE_MASK[CORAL_T_MAJ];
    base = coral_scale_step(scale, idx);
    for (k = 1; k < n; k++) {
        int s = coral_scale_step(scale, idx + 2*k) - base;
        if (s > 0 && s < 24) m |= 1u << s;
    }
    return m;
}

int coral_mask_type(uint32_t mask)
{
    uint32_t f = (mask | (mask >> 12)) & 0xFFFu;
    int m3 = (int)((f >> 4) & 1u), n3 = (int)((f >> 3) & 1u);
    int p5 = (int)((f >> 7) & 1u), d5 = (int)((f >> 6) & 1u), a5 = (int)((f >> 8) & 1u);
    if (m3) return (a5 && !p5) ? CORAL_T_AUG : CORAL_T_MAJ;
    if (n3) return (d5 && !p5) ? CORAL_T_DIM : CORAL_T_MIN;
    if ((mask >> 5) & 1u) return CORAL_T_SUS4;
    if ((mask >> 2) & 1u) return CORAL_T_SUS2;
    if (p5) return CORAL_T_POWER;
    return CORAL_T_NONE;
}

coral_form_t coral_merge_forms(const coral_form_t *forms, int n)
{
    coral_form_t r = {CORAL_TYPE_DEFAULT, 0, 0, 0};
    int count[CORAL_NTYPES], last[CORAL_NTYPES], i, win = -1, sus2 = 0, sus4 = 0, src = -1;
    for (i = 0; i < CORAL_NTYPES; i++) { count[i] = 0; last[i] = -1; }
    for (i = 0; i < n; i++) {
        int t = forms[i].type;
        if (t >= 0 && t < CORAL_NTYPES) { count[t]++; last[t] = i; }
    }
    for (i = 0; i < CORAL_NTYPES; i++) {
        if ((i == CORAL_T_MAJ || i == CORAL_T_MIN || i == CORAL_T_DIM || i == CORAL_T_AUG || i == CORAL_T_POWER) &&
            count[i] && (win < 0 || count[i] > count[win] || (count[i] == count[win] && last[i] > last[win])))
            win = i;
    }
    for (i = 0; i < n; i++) {
        int t = forms[i].type;
        if (win >= 0 && (t == CORAL_T_MAJ || t == CORAL_T_MIN || t == CORAL_T_DIM || t == CORAL_T_AUG || t == CORAL_T_POWER) && t != win)
            continue;
        if (t == CORAL_T_SUS2) sus2 = 1;
        if (t == CORAL_T_SUS4) sus4 = 1;
        r.add = (uint16_t)(r.add | forms[i].add);
        if (t != CORAL_T_NONE || src < 0 || forms[src].type == CORAL_T_NONE) src = i;
    }
    if (win >= 0) {
        r.type = (uint8_t)win;
        if (sus2) r.add = (uint16_t)(r.add | CORAL_A_2);
        if (sus4) r.add = (uint16_t)(r.add | CORAL_A_4);
    } else if (sus2 && sus4) {
        r.type = CORAL_T_SUS2;
        r.add = (uint16_t)(r.add | CORAL_A_4);
    } else if (sus2) r.type = CORAL_T_SUS2;
    else if (sus4) r.type = CORAL_T_SUS4;
    if (src >= 0) { r.inv = forms[src].inv; r.bass = forms[src].bass; }
    return r;
}

static const uint8_t CORAL_IS_UPPER[12] = {0,1,0,1,0,0,1,0,1,0,1,0};

int coral_key_is_upper(int key)
{
    return key >= 0 && key < CORAL_NKEYS && CORAL_IS_UPPER[(53 + key) % 12];
}

static int coral_upper_index(int key)
{
    int k, n = 0;
    for (k = 0; k < key; k++) n += coral_key_is_upper(k);
    return n;
}
static int coral_lower_index(int key) { return key - coral_upper_index(key); }

static int coral_role(int key, int *index)
{
    int up, idx;
    if (key < 0 || key >= CORAL_NKEYS) return CORAL_ROLE_NONE;
    up = coral_key_is_upper(key);
    idx = up ? coral_upper_index(key) : coral_lower_index(key);
    if (index) *index = idx;
    return up ? CORAL_ROLE_BUTTON : CORAL_ROLE_ROOT;
}

int coral_key_role(int key, int *index)
{
    return coral_role(key, index);
}

int coral_key_role_config(const coral_chord_config_t *cfg, int key, int *index)
{
    (void)cfg;
    return coral_role(key, index);
}

int coral_key_root_note(const coral_chord_config_t *cfg, int key)
{
    int idx, n;
    if (key >= CORAL_KEY_EXT && key < CORAL_KEY_EXT + 128) {
        n = key - CORAL_KEY_EXT;
        if (cfg->quantize != CORAL_Q_OFF)
            n = coral_snap_note(cfg->scale, cfg->tonic, n, !CORAL_IS_UPPER[n % 12]);
        return coral_clampi(n + 12 * (cfg->octave + CORAL_OCT_BASE), 0, 127);
    }
    if (coral_key_role_config(cfg, key, &idx) != CORAL_ROLE_ROOT) return -1;
    if (cfg->quantize == CORAL_Q_OFF) n = 60 + (idx - 4);
    else {
        int tonic_note = 60 + cfg->tonic - (cfg->tonic > 6 ? 12 : 0);
        n = tonic_note + coral_scale_step(cfg->scale, idx - 4);
    }
    return coral_clampi(n + 12 * (cfg->octave + CORAL_OCT_BASE), 0, 127);
}

static const coral_form_t CORAL_OFF_FORM = {CORAL_T_NONE, CORAL_OFF_ADD, 0, 0};

const coral_form_t *coral_button_form(const coral_chord_config_t *cfg, int button)
{
    (void)cfg;
    return &cfg->top[button >= 0 && button < CORAL_TOP_NBTN ? button : 0];
}

int coral_is_off(const coral_chord_config_t *cfg, int button)
{
    if (button < 0 || button >= CORAL_TOP_NBTN) return 0;
    return cfg->top[button].add == CORAL_OFF_ADD;
}

void coral_chord_defaults(coral_chord_config_t *cfg)
{
    static const coral_form_t top[CORAL_TOP_NBTN] = {
        {CORAL_T_MAJ,CORAL_A_6,0,0},{CORAL_T_MAJ,CORAL_A_7,0,0},{CORAL_T_MAJ,CORAL_A_9,0,0},
        {CORAL_T_SUS2,0,0,0},{CORAL_T_SUS4,0,0,0},
        {CORAL_T_MIN,CORAL_A_6,0,0},{CORAL_T_MIN,CORAL_A_b7,0,0},{CORAL_T_MIN,CORAL_A_9,0,0},
        {CORAL_T_MAJ,0,0,0},{CORAL_T_MIN,0,0,0},{CORAL_T_NONE,CORAL_OFF_ADD,0,0}
    };
    int i;
    cfg->quantize = CORAL_Q_BASIC;
    cfg->tonic = 0;
    cfg->scale = CORAL_SC_MAJOR;
    cfg->octave = 0;
    for (i = 0; i < CORAL_TOP_NBTN; i++) cfg->top[i] = top[i];
}

int coral_voice(int root_note, uint32_t mask, int inversion, uint8_t out[CORAL_MAX_NOTES])
{
    int16_t tones[CORAL_MAX_NOTES];
    int n = coral_mask_tones(mask, tones), i, j, inv;
    if (n <= 0) return 0;
    inv = inversion % n;
    if (inv < 0) inv = 0;
    for (i = 0, j = inv; i < n; i++, j++) {
        int add = j < n ? tones[j] : tones[j-n] + 12;
        out[i] = (uint8_t)coral_clampi(root_note + add, 0, 127);
    }
    return n;
}

int coral_bass_pc(int root_pc, uint32_t mask, int degree)
{
    int16_t tones[CORAL_MAX_NOTES];
    int n = coral_mask_tones(mask, tones);
    if (!n) return -1;
    degree = (degree % n + n) % n;
    return coral_pc12(root_pc + tones[degree]);
}

void coral_chord_init(coral_chord_t *chord, const coral_chord_config_t *cfg)
{
    uint8_t *p = (uint8_t *)chord;
    uint32_t i;
    for (i = 0; i < (uint32_t)sizeof(*chord); i++) p[i] = 0;
    chord->cfg = *cfg;
    chord->out.bass_pc = -1;
}

void coral_chord_reset(coral_chord_t *chord)
{
    chord->held = 0;
    chord->gesture = 0;
    chord->locked = 0;
    chord->toggle = 0;
    chord->nroots = 0;
    chord->hold = 0;
}

static uint16_t coral_effective(const coral_chord_t *chord)
{
    return chord->held ? chord->gesture : chord->locked;
}

static void coral_sort_u8(uint8_t *a, int n)
{
    int i, j;
    for (i = 1; i < n; i++) {
        uint8_t v = a[i];
        for (j = i - 1; j >= 0 && a[j] > v; j--) a[j + 1] = a[j];
        a[j + 1] = v;
    }
}

static int coral_any_root_down(const coral_chord_t *chord)
{
    int i;
    for (i = 0; i < chord->nroots; i++)
        if (chord->root_down[i]) return 1;
    return 0;
}

static uint16_t coral_used_buttons(const coral_chord_t *chord, uint16_t effective, int count)
{
    coral_form_t held[CORAL_TOP_NBTN];
    int order[CORAL_TOP_NBTN], n = 0, i, j, b;
    uint16_t used = 0;
    coral_form_t merged;
    for (b = 0; b < count; b++)
        if ((effective >> b) & 1u) order[n++] = b;
    for (i = 1; i < n; i++) {
        int v = order[i];
        for (j = i - 1; j >= 0 && chord->stamp[order[j]] > chord->stamp[v]; j--)
            order[j + 1] = order[j];
        order[j + 1] = v;
    }
    for (i = 0; i < n; i++) held[i] = *coral_button_form(&chord->cfg, order[i]);
    merged = coral_merge_forms(held, n);
    for (i = 0; i < n; i++) {
        int t = held[i].type;
        if (!(t == CORAL_T_MAJ || t == CORAL_T_MIN || t == CORAL_T_DIM ||
              t == CORAL_T_AUG || t == CORAL_T_POWER) || t == merged.type)
            used = (uint16_t)(used | (uint16_t)(1u << order[i]));
    }
    return used;
}

static int coral_off_mask(const coral_chord_config_t *cfg)
{
    int b;
    uint16_t mask = 0;
    (void)cfg;
    for (b = 0; b < CORAL_TOP_NBTN; b++)
        if (coral_is_off(cfg, b)) mask = (uint16_t)(mask | (uint16_t)(1u << b));
    return (int)mask;
}

static int coral_resolve(coral_chord_t *chord)
{
    coral_chord_output_t old = chord->out, out = chord->out;
    uint16_t effective = coral_effective(chord), use, off;
    int count = CORAL_TOP_NBTN;
    int i, changed;

    if (!(chord->keep && chord->nroots && !chord->bare &&
          (!chord->hold || coral_any_root_down(chord))))
        chord->play = effective;
    use = chord->play;
    off = (uint16_t)coral_off_mask(&chord->cfg);

    out.single = (uint8_t)(((use & off) != 0) || use == 0);
    out.buttons = (effective & off) ? effective : coral_used_buttons(chord, effective, count);
    out.sounding = chord->nroots > 0;
    out.hold = chord->hold;

    if (!out.sounding) {
        out.n = 0;
    } else if (out.single) {
        int k = 0, j;
        for (i = 0; i < chord->nroots && k < CORAL_MAX_NOTES; i++) {
            int note = coral_key_root_note(&chord->cfg, chord->root_key[i]);
            if (note < 0) continue;
            for (j = 0; j < k && out.note[j] != (uint8_t)note; j++) {}
            if (j == k) out.note[k++] = (uint8_t)note;
        }
        coral_sort_u8(out.note, k);
        out.n = (uint8_t)k;
        i = chord->nroots - 1;
        out.root_note = (uint8_t)coral_key_root_note(&chord->cfg, chord->root_key[i]);
        out.root_pc = (uint8_t)(out.root_note % 12);
        out.mask = 1u;
        out.type = CORAL_T_NONE;
        out.bass_pc = (int8_t)out.root_pc;
        out.inv = 0;
        out.form = CORAL_OFF_FORM;
    } else {
        coral_form_t held[CORAL_TOP_NBTN], form;
        int order[CORAL_TOP_NBTN], n = 0, b, j, inv;
        uint32_t mask;
        for (b = 0; b < count; b++)
            if ((use >> b) & 1u) order[n++] = b;
        for (i = 1; i < n; i++) {
            int v = order[i];
            for (j = i - 1; j >= 0 && chord->stamp[order[j]] > chord->stamp[v]; j--)
                order[j + 1] = order[j];
            order[j + 1] = v;
        }
        for (i = 0; i < n; i++) held[i] = *coral_button_form(&chord->cfg, order[i]);
        form = coral_merge_forms(held, n);
        i = chord->nroots - 1;
        out.root_note = (uint8_t)coral_key_root_note(&chord->cfg, chord->root_key[i]);
        out.root_pc = (uint8_t)(out.root_note % 12);
        if (form.type == CORAL_TYPE_DEFAULT) {
            if (chord->cfg.quantize == CORAL_Q_OFF)
                mask = CORAL_TYPE_MASK[CORAL_T_MAJ];
            else
                mask = coral_diatonic_mask(chord->cfg.scale, chord->cfg.tonic, out.root_pc, 3);
            {
                coral_form_t adds = {CORAL_T_NONE, form.add, 0, 0};
                mask |= coral_form_mask(&adds);
            }
        } else {
            mask = coral_form_mask(&form);
        }
        if (chord->cfg.quantize == CORAL_Q_FULL ||
            (chord->cfg.quantize == CORAL_Q_BASIC && form.type == CORAL_TYPE_DEFAULT && form.add))
            mask = coral_mask_snap(mask, out.root_pc, chord->cfg.scale, chord->cfg.tonic);

        inv = form.inv == CORAL_INV_AUTO ? 0 : (form.inv < 0 ? 0 : form.inv);
        out.n = (uint8_t)coral_voice(out.root_note, mask, inv, out.note);
        out.mask = mask;
        out.type = (uint8_t)coral_mask_type(mask);
        out.inv = (uint8_t)inv;
        out.bass_pc = (int8_t)coral_bass_pc(out.root_pc, mask, form.bass);
        out.form = form;
    }

    changed = out.sounding != old.sounding || out.single != old.single ||
              out.n != old.n || out.bass_pc != old.bass_pc ||
              out.buttons != old.buttons || out.hold != old.hold;
    for (i = 0; !changed && i < out.n; i++)
        if (out.note[i] != old.note[i]) changed = 1;
    chord->out = out;
    return changed;
}

void coral_chord_config(coral_chord_t *chord, const coral_chord_config_t *cfg)
{
    chord->cfg = *cfg;
    coral_resolve(chord);
}

static void coral_button(coral_chord_t *chord, int button, int down)
{
    uint16_t bit = (uint16_t)(1u << button);
    if (down) {
        if (!chord->held) {
            chord->toggle = (uint8_t)(chord->locked == bit);
            chord->gesture = bit;
        } else {
            chord->gesture = (uint16_t)(chord->gesture | bit);
            chord->toggle = 0;
        }
        chord->held = (uint16_t)(chord->held | bit);
        chord->stamp[button] = ++chord->clock;
    } else {
        chord->held = (uint16_t)(chord->held & (uint16_t)~bit);
        if (!chord->held) {
            chord->locked = chord->toggle ? 0 : chord->gesture;
            chord->gesture = 0;
            chord->toggle = 0;
        }
    }
}

static void coral_hold(coral_chord_t *chord)
{
    int i, k = 0;
    chord->hold = (uint8_t)!chord->hold;
    if (chord->hold) return;
    for (i = 0; i < chord->nroots; i++) {
        if (chord->root_down[i]) {
            chord->root_key[k] = chord->root_key[i];
            chord->root_down[k++] = 1;
        }
    }
    chord->nroots = (uint8_t)k;
}

static void coral_root(coral_chord_t *chord, int key, int down)
{
    int i, k = 0;
    if (!down && chord->hold) {
        for (i = 0; i < chord->nroots; i++)
            if (chord->root_key[i] == key) chord->root_down[i] = 0;
        return;
    }
    if (down && chord->hold && !coral_any_root_down(chord)) chord->nroots = 0;
    for (i = 0; i < chord->nroots; i++) {
        if (chord->root_key[i] != key) {
            chord->root_down[k] = chord->root_down[i];
            chord->root_key[k++] = chord->root_key[i];
        }
    }
    chord->nroots = (uint8_t)k;
    if (down) {
        if (chord->nroots >= CORAL_MAX_ROOTS) {
            for (i = 1; i < chord->nroots; i++) {
                chord->root_key[i - 1] = chord->root_key[i];
                chord->root_down[i - 1] = chord->root_down[i];
            }
            chord->nroots--;
        }
        chord->root_down[chord->nroots] = 1;
        chord->root_key[chord->nroots++] = (uint8_t)key;
        chord->play = coral_effective(chord);
        chord->bare = !chord->play;
    }
}

int coral_chord_key(coral_chord_t *chord, int key, int down)
{
    int index, role;
    if (key >= CORAL_KEY_EXT && key < CORAL_KEY_EXT + 128) {
        coral_root(chord, key, down);
        return coral_resolve(chord);
    }
    role = coral_key_role_config(&chord->cfg, key, &index);
    if (role == CORAL_ROLE_BUTTON && coral_is_off(&chord->cfg, index)) {
        if (down) coral_hold(chord);
    } else if (role == CORAL_ROLE_BUTTON) {
        coral_button(chord, index, down);
    } else if (role == CORAL_ROLE_ROOT) {
        coral_root(chord, key, down);
    } else {
        return 0;
    }
    return coral_resolve(chord);
}
