#include "greatest.h"
#include "vergenta.h"

#include <stdio.h>
#include <string.h>

TEST close_phone_scores_vergence(void) {
    VergentaSession s;
    VergentaAssessment a;
    vergenta_session_defaults(&s);
    vergenta_apply_field(&s, "device", "phone");
    vergenta_apply_field(&s, "distance_cm", "25");
    vergenta_apply_field(&s, "double_vision", "mild");
    a = vergenta_assess(&s);
    ASSERT_EQ(VERGENTA_CHANNEL_VERGENCE, a.primary);
    ASSERT(a.vergence > a.accommodation);
    PASS();
}

TEST dry_contacts_scores_blink_dryness(void) {
    VergentaSession s;
    VergentaAssessment a;
    vergenta_session_defaults(&s);
    vergenta_apply_field(&s, "dryness", "moderate");
    vergenta_apply_field(&s, "burning", "mild");
    vergenta_apply_field(&s, "contact_lenses", "yes");
    vergenta_apply_field(&s, "dry_air", "true");
    a = vergenta_assess(&s);
    ASSERT_EQ(VERGENTA_CHANNEL_BLINK_DRYNESS, a.primary);
    ASSERT(a.blink_dryness >= 6);
    PASS();
}

TEST glare_scores_glare_contrast(void) {
    VergentaSession s;
    VergentaAssessment a;
    vergenta_session_defaults(&s);
    vergenta_apply_field(&s, "glare", "severe");
    vergenta_apply_field(&s, "room_brightness", "bright");
    vergenta_apply_field(&s, "contrast", "high contrast dark theme");
    a = vergenta_assess(&s);
    ASSERT_EQ(VERGENTA_CHANNEL_GLARE_CONTRAST, a.primary);
    ASSERT(a.glare_contrast >= 7);
    PASS();
}

TEST red_flags_override_other_channels(void) {
    VergentaSession s;
    VergentaAssessment a;
    vergenta_session_defaults(&s);
    vergenta_apply_field(&s, "dryness", "severe");
    vergenta_apply_field(&s, "new_vision_change", "yes");
    a = vergenta_assess(&s);
    ASSERT_EQ(VERGENTA_CHANNEL_SAFETY_ESCALATION, a.primary);
    ASSERT_EQ(10, a.safety);
    PASS();
}

TEST accommodation_from_small_text_long_blocks(void) {
    VergentaSession s;
    VergentaAssessment a;
    vergenta_session_defaults(&s);
    vergenta_apply_field(&s, "font_size", "small");
    vergenta_apply_field(&s, "uninterrupted_minutes", "75");
    vergenta_apply_field(&s, "blur", "moderate");
    vergenta_apply_field(&s, "refocus_trouble", "mild");
    a = vergenta_assess(&s);
    ASSERT_EQ(VERGENTA_CHANNEL_ACCOMMODATION, a.primary);
    ASSERT(a.accommodation >= 7);
    PASS();
}

TEST report_contains_required_sections(void) {
    VergentaSession s;
    VergentaAssessment a;
    FILE *fp;
    char buf[4096];
    size_t n;
    char err[128] = "";
    vergenta_session_defaults(&s);
    vergenta_apply_field(&s, "neck_strain", "moderate");
    a = vergenta_assess(&s);
    ASSERT(vergenta_write_report("test-report.md", &s, &a, err, sizeof(err)));
    fp = fopen("test-report.md", "r");
    ASSERT(fp != NULL);
    n = fread(buf, 1, sizeof(buf) - 1, fp);
    buf[n] = '\0';
    fclose(fp);
    remove("test-report.md");
    ASSERT(strstr(buf, "Accommodation") != NULL);
    ASSERT(strstr(buf, "Vergence") != NULL);
    ASSERT(strstr(buf, "Blink/dryness") != NULL);
    ASSERT(strstr(buf, "Glare/contrast") != NULL);
    ASSERT(strstr(buf, "Posture/distance") != NULL);
    ASSERT(strstr(buf, "Safety escalation red flags") != NULL);
    ASSERT(strstr(buf, "Low-risk break and adjustment ladder") != NULL);
    PASS();
}

SUITE(vergenta_suite) {
    RUN_TEST(close_phone_scores_vergence);
    RUN_TEST(dry_contacts_scores_blink_dryness);
    RUN_TEST(glare_scores_glare_contrast);
    RUN_TEST(red_flags_override_other_channels);
    RUN_TEST(accommodation_from_small_text_long_blocks);
    RUN_TEST(report_contains_required_sections);
}

GREATEST_MAIN_DEFS();

int main(int argc, char **argv) {
    GREATEST_MAIN_BEGIN();
    RUN_SUITE(vergenta_suite);
    GREATEST_MAIN_END();
}
