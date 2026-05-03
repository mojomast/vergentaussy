#ifndef VERGENTA_H
#define VERGENTA_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

#define VERGENTA_TEXT 64
#define VERGENTA_NOTE 128

typedef enum {
    VERGENTA_CHANNEL_ACCOMMODATION = 0,
    VERGENTA_CHANNEL_VERGENCE,
    VERGENTA_CHANNEL_BLINK_DRYNESS,
    VERGENTA_CHANNEL_GLARE_CONTRAST,
    VERGENTA_CHANNEL_POSTURE_DISTANCE,
    VERGENTA_CHANNEL_SAFETY_ESCALATION
} VergentaChannel;

typedef struct {
    char device[VERGENTA_TEXT];
    char task[VERGENTA_TEXT];
    char contrast[VERGENTA_TEXT];
    char posture[VERGENTA_TEXT];
    char glasses_note[VERGENTA_NOTE];
    int duration_minutes;
    int uninterrupted_minutes;
    int distance_cm;
    int font_size;       /* 1 tiny, 2 small, 3 normal, 4 large */
    int glare;           /* 0 none, 1 mild, 2 moderate, 3 severe */
    int room_brightness; /* 1 dim, 2 balanced, 3 bright/mismatch */
    int dry_air;
    int contact_lenses;
    int intense_concentration;
    int dryness;
    int burning;
    int watering;
    int blur;
    int refocus_trouble;
    int double_vision;
    int headache;
    int eye_ache;
    int neck_strain;
    int light_sensitivity;
    int pain;
    int new_vision_change;
    int injury;
    int severe_headache;
    int flashes_floaters;
    int neuro_symptoms;
} VergentaSession;

typedef struct {
    int accommodation;
    int vergence;
    int blink_dryness;
    int glare_contrast;
    int posture_distance;
    int safety;
    VergentaChannel primary;
    char evidence[1024];
} VergentaAssessment;

void vergenta_session_defaults(VergentaSession *s);
void vergenta_apply_field(VergentaSession *s, const char *key, const char *value);
int vergenta_load_directory(const char *input_dir, VergentaSession *s, char *err, size_t err_len);
VergentaAssessment vergenta_assess(const VergentaSession *s);
const char *vergenta_channel_name(VergentaChannel channel);
int vergenta_write_report(const char *output_path, const VergentaSession *s, const VergentaAssessment *a, char *err, size_t err_len);

#ifdef __cplusplus
}
#endif

#endif
