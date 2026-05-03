#include "vergenta.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void copy_text(char *dst, size_t dst_len, const char *src) {
    if (!dst || dst_len == 0) return;
    if (!src) src = "";
    snprintf(dst, dst_len, "%s", src);
}

static void lower_key(char *s) {
    for (; *s; ++s) {
        if (*s == '-' || *s == ' ') *s = '_';
        else *s = (char)tolower((unsigned char)*s);
    }
}

static char *trim(char *s) {
    char *end;
    while (*s && isspace((unsigned char)*s)) s++;
    if (*s == '"') s++;
    end = s + strlen(s);
    while (end > s && isspace((unsigned char)end[-1])) *--end = '\0';
    if (end > s && end[-1] == '"') *--end = '\0';
    while (end > s && isspace((unsigned char)end[-1])) *--end = '\0';
    return s;
}

static int parse_boolish(const char *v) {
    char buf[32];
    size_t i;
    copy_text(buf, sizeof(buf), v);
    lower_key(buf);
    for (i = 0; buf[i]; ++i) if (buf[i] == '\n' || buf[i] == '\r') buf[i] = '\0';
    if (strcmp(buf, "yes") == 0 || strcmp(buf, "true") == 0 || strcmp(buf, "y") == 0 || strcmp(buf, "on") == 0) return 1;
    if (strcmp(buf, "none") == 0 || strcmp(buf, "no") == 0 || strcmp(buf, "false") == 0 || strcmp(buf, "n") == 0 || strcmp(buf, "off") == 0) return 0;
    return atoi(buf) > 0 ? atoi(buf) : 0;
}

static int severity_value(const char *v) {
    char buf[32];
    copy_text(buf, sizeof(buf), v);
    lower_key(buf);
    if (strcmp(buf, "none") == 0) return 0;
    if (strcmp(buf, "tiny") == 0) return 1;
    if (strcmp(buf, "small") == 0) return 2;
    if (strcmp(buf, "normal") == 0) return 3;
    if (strcmp(buf, "large") == 0) return 4;
    if (strcmp(buf, "mild") == 0 || strcmp(buf, "low") == 0 || strcmp(buf, "dim") == 0) return 1;
    if (strcmp(buf, "moderate") == 0 || strcmp(buf, "medium") == 0 || strcmp(buf, "balanced") == 0) return 2;
    if (strcmp(buf, "severe") == 0 || strcmp(buf, "high") == 0 || strcmp(buf, "bright") == 0) return 3;
    return parse_boolish(buf);
}

void vergenta_session_defaults(VergentaSession *s) {
    memset(s, 0, sizeof(*s));
    copy_text(s->device, sizeof(s->device), "unspecified screen");
    copy_text(s->task, sizeof(s->task), "screen work");
    copy_text(s->contrast, sizeof(s->contrast), "unspecified");
    copy_text(s->posture, sizeof(s->posture), "unspecified");
    copy_text(s->glasses_note, sizeof(s->glasses_note), "not provided");
    s->duration_minutes = 60;
    s->uninterrupted_minutes = 30;
    s->distance_cm = 50;
    s->font_size = 3;
    s->room_brightness = 2;
}

void vergenta_apply_field(VergentaSession *s, const char *key, const char *value) {
    char k[80];
    copy_text(k, sizeof(k), key);
    lower_key(k);
    value = trim((char *)value);
    if (strcmp(k, "device") == 0) copy_text(s->device, sizeof(s->device), value);
    else if (strcmp(k, "task") == 0 || strcmp(k, "session_type") == 0) copy_text(s->task, sizeof(s->task), value);
    else if (strcmp(k, "contrast") == 0 || strcmp(k, "contrast_theme") == 0) copy_text(s->contrast, sizeof(s->contrast), value);
    else if (strcmp(k, "posture") == 0) copy_text(s->posture, sizeof(s->posture), value);
    else if (strcmp(k, "glasses_note") == 0 || strcmp(k, "glasses") == 0 || strcmp(k, "contacts_note") == 0) copy_text(s->glasses_note, sizeof(s->glasses_note), value);
    else if (strcmp(k, "duration_minutes") == 0 || strcmp(k, "duration") == 0) s->duration_minutes = atoi(value);
    else if (strcmp(k, "uninterrupted_minutes") == 0 || strcmp(k, "longest_block") == 0 || strcmp(k, "near_block_minutes") == 0) s->uninterrupted_minutes = atoi(value);
    else if (strcmp(k, "distance_cm") == 0 || strcmp(k, "viewing_distance_cm") == 0) s->distance_cm = atoi(value);
    else if (strcmp(k, "font_size") == 0 || strcmp(k, "text_size") == 0) s->font_size = severity_value(value);
    else if (strcmp(k, "glare") == 0 || strcmp(k, "reflection") == 0) s->glare = severity_value(value);
    else if (strcmp(k, "room_brightness") == 0 || strcmp(k, "brightness") == 0) s->room_brightness = severity_value(value);
    else if (strcmp(k, "dry_air") == 0 || strcmp(k, "fan_ac") == 0 || strcmp(k, "air_conditioning") == 0) s->dry_air = parse_boolish(value);
    else if (strcmp(k, "contact_lenses") == 0 || strcmp(k, "contacts") == 0) s->contact_lenses = parse_boolish(value);
    else if (strcmp(k, "intense_concentration") == 0 || strcmp(k, "concentration") == 0) s->intense_concentration = parse_boolish(value);
    else if (strcmp(k, "dryness") == 0 || strcmp(k, "dry") == 0) s->dryness = severity_value(value);
    else if (strcmp(k, "burning") == 0) s->burning = severity_value(value);
    else if (strcmp(k, "watering") == 0) s->watering = severity_value(value);
    else if (strcmp(k, "blur") == 0 || strcmp(k, "blurry") == 0) s->blur = severity_value(value);
    else if (strcmp(k, "refocus_trouble") == 0 || strcmp(k, "trouble_refocusing") == 0) s->refocus_trouble = severity_value(value);
    else if (strcmp(k, "double_vision") == 0 || strcmp(k, "diplopia") == 0) s->double_vision = severity_value(value);
    else if (strcmp(k, "headache") == 0) s->headache = severity_value(value);
    else if (strcmp(k, "eye_ache") == 0 || strcmp(k, "ache") == 0) s->eye_ache = severity_value(value);
    else if (strcmp(k, "neck_strain") == 0 || strcmp(k, "neck") == 0) s->neck_strain = severity_value(value);
    else if (strcmp(k, "light_sensitivity") == 0 || strcmp(k, "photophobia") == 0) s->light_sensitivity = severity_value(value);
    else if (strcmp(k, "pain") == 0 || strcmp(k, "persistent_pain") == 0) s->pain = severity_value(value);
    else if (strcmp(k, "new_vision_change") == 0 || strcmp(k, "vision_loss") == 0 || strcmp(k, "new_worsening_vision") == 0) s->new_vision_change = parse_boolish(value);
    else if (strcmp(k, "injury") == 0 || strcmp(k, "eye_injury") == 0) s->injury = parse_boolish(value);
    else if (strcmp(k, "severe_headache") == 0) s->severe_headache = parse_boolish(value);
    else if (strcmp(k, "flashes_floaters") == 0 || strcmp(k, "sudden_flashes_floaters") == 0) s->flashes_floaters = parse_boolish(value);
    else if (strcmp(k, "neuro_symptoms") == 0 || strcmp(k, "neurological_symptoms") == 0) s->neuro_symptoms = parse_boolish(value);
}

static int split_csv(char *line, char **cells, int max_cells) {
    int n = 0;
    char *p = line;
    while (n < max_cells && p && *p) {
        cells[n++] = trim(p);
        p = strchr(p, ',');
        if (p) { *p = '\0'; p++; }
    }
    return n;
}

static int parse_csv_file(const char *path, VergentaSession *s) {
    FILE *fp = fopen(path, "r");
    char line[2048], first[2048];
    char *headers[80], *values[80];
    int header_count = 0, found = 0;
    if (!fp) return 0;
    first[0] = '\0';
    while (fgets(line, sizeof(line), fp)) {
        char *t = trim(line);
        if (*t == '\0' || *t == '#') continue;
        copy_text(first, sizeof(first), t);
        break;
    }
    if (first[0] == '\0') { fclose(fp); return 1; }
    {
        char tmp[2048];
        copy_text(tmp, sizeof(tmp), first);
        header_count = split_csv(tmp, headers, 80);
    }
    if (header_count >= 2 && (strcmp(headers[0], "key") == 0 || strcmp(headers[0], "field") == 0)) {
        while (fgets(line, sizeof(line), fp)) {
            char *cells[4];
            int n;
            char *t = trim(line);
            if (*t == '\0' || *t == '#') continue;
            n = split_csv(t, cells, 4);
            if (n >= 2) { vergenta_apply_field(s, cells[0], cells[1]); found = 1; }
        }
    } else if (header_count == 2 && strchr(first, ',') && strcmp(headers[0], "device") != 0 && strcmp(headers[0], "duration_minutes") != 0) {
        vergenta_apply_field(s, headers[0], headers[1]);
        found = 1;
        while (fgets(line, sizeof(line), fp)) {
            char *cells[4];
            int n;
            char *t = trim(line);
            if (*t == '\0' || *t == '#') continue;
            n = split_csv(t, cells, 4);
            if (n >= 2) { vergenta_apply_field(s, cells[0], cells[1]); found = 1; }
        }
    } else {
        char value_line[2048];
        if (fgets(value_line, sizeof(value_line), fp)) {
            int i, value_count;
            value_count = split_csv(value_line, values, 80);
            for (i = 0; i < header_count && i < value_count; ++i) {
                vergenta_apply_field(s, headers[i], values[i]);
                found = 1;
            }
        }
    }
    fclose(fp);
    return found || 1;
}

int vergenta_load_directory(const char *input_dir, VergentaSession *s, char *err, size_t err_len) {
    char path[512];
    int read_any = 0;
    vergenta_session_defaults(s);
    snprintf(path, sizeof(path), "%s/profile.csv", input_dir);
    read_any += parse_csv_file(path, s);
    snprintf(path, sizeof(path), "%s/session.csv", input_dir);
    read_any += parse_csv_file(path, s);
    if (!read_any) {
        snprintf(err, err_len, "No readable profile.csv or session.csv found in %s", input_dir);
        return 0;
    }
    return 1;
}

static void add_evidence(char *buf, size_t len, const char *text) {
    if (strlen(buf) + strlen(text) + 4 < len) {
        if (buf[0]) strncat(buf, "; ", len - strlen(buf) - 1);
        strncat(buf, text, len - strlen(buf) - 1);
    }
}

VergentaAssessment vergenta_assess(const VergentaSession *s) {
    VergentaAssessment a;
    memset(&a, 0, sizeof(a));
    if (s->distance_cm > 0 && s->distance_cm < 40) { a.accommodation += 2; a.vergence += 3; a.posture_distance += 2; add_evidence(a.evidence, sizeof(a.evidence), "close viewing distance raises focusing and eye-teaming demand"); }
    if (s->font_size > 0 && s->font_size <= 2) { a.accommodation += 2; add_evidence(a.evidence, sizeof(a.evidence), "small text/detail increases near-focus load"); }
    if (s->uninterrupted_minutes >= 45) { a.accommodation += 2; a.blink_dryness += 1; add_evidence(a.evidence, sizeof(a.evidence), "long uninterrupted near-work block reduces recovery time"); }
    if (s->duration_minutes >= 120) a.accommodation += 1;
    if (s->blur) a.accommodation += s->blur;
    if (s->refocus_trouble) { a.accommodation += s->refocus_trouble; a.vergence += 1; }
    if (s->double_vision) { a.vergence += 4 + s->double_vision; add_evidence(a.evidence, sizeof(a.evidence), "double-vision report crosses the professional-care boundary if persistent or new"); }
    if (s->dryness || s->burning || s->watering) { a.blink_dryness += s->dryness + s->burning + s->watering + 1; add_evidence(a.evidence, sizeof(a.evidence), "dryness/burning/watering points to blink and tear-film comfort load"); }
    if (s->dry_air) a.blink_dryness += 2;
    if (s->contact_lenses) a.blink_dryness += 2;
    if (s->intense_concentration) a.blink_dryness += 1;
    if (s->glare) { a.glare_contrast += 2 * s->glare; add_evidence(a.evidence, sizeof(a.evidence), "reported glare/reflection adds contrast stress"); }
    if (s->room_brightness == 1 || s->room_brightness >= 3) a.glare_contrast += 1;
    if (strstr(s->contrast, "high") || strstr(s->contrast, "dark") || strstr(s->contrast, "low")) a.glare_contrast += 1;
    if (s->neck_strain) { a.posture_distance += 2 + s->neck_strain; add_evidence(a.evidence, sizeof(a.evidence), "neck strain suggests setup height/distance/posture contribution"); }
    if (strstr(s->posture, "bed") || strstr(s->posture, "couch") || strstr(s->posture, "slouch")) a.posture_distance += 2;
    if (s->pain || s->new_vision_change || s->injury || s->severe_headache || s->flashes_floaters || s->neuro_symptoms || s->double_vision >= 2 || s->light_sensitivity >= 3) {
        a.safety = 10;
        add_evidence(a.evidence, sizeof(a.evidence), "one or more red flags should be handled by professional care rather than self-triage");
    }
    a.primary = VERGENTA_CHANNEL_ACCOMMODATION;
    if (a.vergence > a.accommodation) a.primary = VERGENTA_CHANNEL_VERGENCE;
    if (a.blink_dryness > a.vergence && a.blink_dryness > a.accommodation) a.primary = VERGENTA_CHANNEL_BLINK_DRYNESS;
    if (a.glare_contrast > a.blink_dryness && a.glare_contrast > a.vergence && a.glare_contrast > a.accommodation) a.primary = VERGENTA_CHANNEL_GLARE_CONTRAST;
    if (a.posture_distance > a.glare_contrast && a.posture_distance > a.blink_dryness && a.posture_distance > a.vergence && a.posture_distance > a.accommodation) a.primary = VERGENTA_CHANNEL_POSTURE_DISTANCE;
    if (a.safety) a.primary = VERGENTA_CHANNEL_SAFETY_ESCALATION;
    if (!a.evidence[0]) add_evidence(a.evidence, sizeof(a.evidence), "no dominant stressor; maintain regular far-viewing, blink, and posture resets");
    return a;
}

const char *vergenta_channel_name(VergentaChannel channel) {
    switch (channel) {
        case VERGENTA_CHANNEL_ACCOMMODATION: return "Accommodation / near-focus load";
        case VERGENTA_CHANNEL_VERGENCE: return "Vergence / eye-teaming load";
        case VERGENTA_CHANNEL_BLINK_DRYNESS: return "Blink / dryness load";
        case VERGENTA_CHANNEL_GLARE_CONTRAST: return "Glare / contrast load";
        case VERGENTA_CHANNEL_POSTURE_DISTANCE: return "Posture / distance load";
        case VERGENTA_CHANNEL_SAFETY_ESCALATION: return "Safety escalation red flags";
        default: return "Unknown";
    }
}

static const char *level(int score) {
    if (score >= 7) return "high";
    if (score >= 4) return "moderate";
    if (score >= 1) return "low";
    return "quiet";
}

int vergenta_write_report(const char *output_path, const VergentaSession *s, const VergentaAssessment *a, char *err, size_t err_len) {
    FILE *fp = fopen(output_path, "w");
    if (!fp) { snprintf(err, err_len, "Could not write report: %s", output_path); return 0; }
    fprintf(fp, "# VERGENTA Report\n\n");
    fprintf(fp, "Vergenta is a local, non-diagnostic screen eye-strain worksheet. It does not prescribe treatment, lenses, drops, or eye exercises.\n\n");
    fprintf(fp, "## Visual-load card\n\n");
    fprintf(fp, "- **Primary channel:** %s\n", vergenta_channel_name(a->primary));
    fprintf(fp, "- **Confidence:** rule-based screening; stronger when multiple inputs point to the same channel\n");
    fprintf(fp, "- **Evidence:** %s\n\n", a->evidence);
    fprintf(fp, "## Session snapshot\n\n");
    fprintf(fp, "| Field | Value |\n|---|---|\n");
    fprintf(fp, "| Device/task | %s / %s |\n", s->device, s->task);
    fprintf(fp, "| Duration / longest block | %d min / %d min |\n", s->duration_minutes, s->uninterrupted_minutes);
    fprintf(fp, "| Viewing distance | %d cm |\n", s->distance_cm);
    fprintf(fp, "| Font size level | %d |\n", s->font_size);
    fprintf(fp, "| Contrast/posture | %s / %s |\n", s->contrast, s->posture);
    fprintf(fp, "| Glasses/contacts note | %s |\n\n", s->glasses_note);
    fprintf(fp, "## Channel scores\n\n");
    fprintf(fp, "| Channel | Score | Load | Practical interpretation |\n|---|---:|---|---|\n");
    fprintf(fp, "| Accommodation | %d | %s | focusing effort from close, small, detailed, or continuous work |\n", a->accommodation, level(a->accommodation));
    fprintf(fp, "| Vergence | %d | %s | eye-team aiming demand, especially close handheld use or double-vision symptoms |\n", a->vergence, level(a->vergence));
    fprintf(fp, "| Blink/dryness | %d | %s | blink suppression, dry air, contacts, burning/dry/watering symptoms |\n", a->blink_dryness, level(a->blink_dryness));
    fprintf(fp, "| Glare/contrast | %d | %s | reflection, luminance mismatch, contrast extremes |\n", a->glare_contrast, level(a->glare_contrast));
    fprintf(fp, "| Posture/distance | %d | %s | neck strain, couch/bed posture, too-close or unsupported setup |\n\n", a->posture_distance, level(a->posture_distance));
    fprintf(fp, "## Safety escalation red flags\n\n");
    if (a->safety) {
        fprintf(fp, "> **Escalate:** New/worsening vision changes, persistent pain, double vision, injury, severe headache, sudden flashes/floaters, neurological symptoms, or clinician-specific warnings are not ordinary break-planning problems. Seek professional eye care or urgent care as appropriate.\n\n");
    } else {
        fprintf(fp, "No entered red flag dominated this worksheet. If symptoms are new, persistent, worsening, painful, or include double vision/flashes/floaters, use professional care instead of self-adjustment.\n\n");
    }
    fprintf(fp, "## Low-risk break and adjustment ladder\n\n");
    fprintf(fp, "1. **Reset now:** look at a distant target for about 20 seconds, relax shoulders/jaw, and blink normally several times.\n");
    fprintf(fp, "2. **Change one variable:** adjust only one factor for the next session so the result is interpretable.\n");
    fprintf(fp, "3. **Accommodation:** increase text size or zoom, avoid tiny-font detail work, and split long near-work blocks.\n");
    fprintf(fp, "4. **Vergence:** move handheld screens farther away where readable; do not self-prescribe eye exercises.\n");
    fprintf(fp, "5. **Blink/dryness:** pair far-focus breaks with gentle blink resets and reduce fan/AC airflow when feasible.\n");
    fprintf(fp, "6. **Glare/contrast:** remove reflections, add soft ambient fill, and avoid brightness jumps between screen and room.\n");
    fprintf(fp, "7. **Posture/distance:** use supported seating, bring laptop/monitor to a comfortable height, and avoid bed/couch tiny-screen marathons.\n\n");
    fprintf(fp, "## Eye-care conversation packet\n\n");
    fprintf(fp, "Bring this summary if symptoms persist: device/task, distance, duration, longest uninterrupted block, symptoms, glasses/contacts note, and which single-variable adjustments helped or failed.\n");
    fclose(fp);
    return 1;
}
