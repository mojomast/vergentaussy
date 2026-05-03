#include "vergenta.h"

#include <stdio.h>
#include <string.h>

static void usage(const char *prog) {
    printf("Usage: %s [-i input_dir] [-o VERGENTA-REPORT.md]\n", prog);
    printf("\nReads profile.csv and session.csv from input_dir (default .vergenta) and writes a Markdown visual-load report.\n");
    printf("Options:\n");
    printf("  -i, --input DIR    Directory containing profile.csv/session.csv\n");
    printf("  -o, --output FILE  Markdown report path (default VERGENTA-REPORT.md)\n");
    printf("  -h, --help         Show this help\n");
}

int main(int argc, char **argv) {
    const char *input_dir = ".vergenta";
    const char *output_path = "VERGENTA-REPORT.md";
    char err[256] = "";
    VergentaSession session;
    VergentaAssessment assessment;
    int i;

    for (i = 1; i < argc; ++i) {
        if (strcmp(argv[i], "--help") == 0 || strcmp(argv[i], "-h") == 0) {
            usage(argv[0]);
            return 0;
        } else if ((strcmp(argv[i], "--input") == 0 || strcmp(argv[i], "-i") == 0) && i + 1 < argc) {
            input_dir = argv[++i];
        } else if ((strcmp(argv[i], "--output") == 0 || strcmp(argv[i], "-o") == 0) && i + 1 < argc) {
            output_path = argv[++i];
        } else {
            fprintf(stderr, "Unknown or incomplete option: %s\n", argv[i]);
            usage(argv[0]);
            return 2;
        }
    }

    if (!vergenta_load_directory(input_dir, &session, err, sizeof(err))) {
        fprintf(stderr, "vergenta: %s\n", err);
        return 1;
    }
    assessment = vergenta_assess(&session);
    if (!vergenta_write_report(output_path, &session, &assessment, err, sizeof(err))) {
        fprintf(stderr, "vergenta: %s\n", err);
        return 1;
    }
    printf("Wrote %s (primary channel: %s)\n", output_path, vergenta_channel_name(assessment.primary));
    return 0;
}
