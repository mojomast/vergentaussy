# Vergenta

Vergenta is a C-based, local-first screen visual-load analyzer packaged for GitHub Actions. It reads simple CSV files from a repository directory and writes `VERGENTA-REPORT.md`, a non-diagnostic Markdown worksheet for reasoning about ordinary screen eye strain.

The report separates visual-load channels:

- accommodation / near-focus load
- vergence / eye-teaming load
- blink and dryness load
- glare and contrast load
- posture and viewing-distance load
- safety escalation red flags

Vergenta does **not** diagnose computer vision syndrome, convergence insufficiency, dry eye disease, migraine, refractive error, or any medical condition. It does not prescribe medication, drops, lenses, treatment plans, or eye exercises. Red flags such as new vision changes, persistent pain, double vision, eye injury, severe headache, neurological symptoms, or sudden flashes/floaters should be handled with professional care.

## Build and local use

```sh
make
./vergenta --input fixtures/sample-data --output VERGENTA-REPORT.md
```

Options:

```text
-i, --input DIR    Directory containing profile.csv/session.csv (default .vergenta)
-o, --output FILE  Markdown report path (default VERGENTA-REPORT.md)
-h, --help         Show help
```

## GitHub Action usage

Add screen-session CSV files to a repository directory such as `.vergenta/`, then call the composite action:

```yaml
name: Vergenta report
on: [push, workflow_dispatch]

jobs:
  report:
    runs-on: ubuntu-latest
    steps:
      - uses: actions/checkout@v4
      - uses: ./
        with:
          input-dir: .vergenta
          output: VERGENTA-REPORT.md
      - uses: actions/upload-artifact@v4
        with:
          name: vergenta-report
          path: VERGENTA-REPORT.md
```

When this repository is consumed from another repository, replace `uses: ./` with the owner/repository ref that contains this action.

## Sample data

Vergenta accepts either `key,value` rows or a one-row table with headers. A minimal `.vergenta/profile.csv`:

```csv
key,value
contact_lenses,yes
dry_air,yes
glasses_note,contacts; last eye exam date not provided
```

A minimal `.vergenta/session.csv`:

```csv
key,value
device,laptop
task,spreadsheet review
duration_minutes,150
uninterrupted_minutes,70
distance_cm,38
font_size,small
glare,moderate
room_brightness,bright
contrast,high contrast dark theme
posture,couch slouch
dryness,moderate
burning,mild
blur,mild
refocus_trouble,mild
neck_strain,moderate
new_vision_change,no
double_vision,none
```

The same session can also be represented as a header row plus one data row:

```csv
device,task,duration_minutes,uninterrupted_minutes,distance_cm,font_size,glare,dryness,neck_strain
phone,commute reading,80,50,25,small,mild,mild,none
```

## Testing

```sh
make test
```

The tests are written in C with `greatest.h` and cover channel scoring, safety red-flag override, and Markdown report content.

## Generated output

`VERGENTA-REPORT.md` includes:

- a visual-load card with primary channel, confidence note, and evidence
- channel scores for accommodation, vergence, blink/dryness, glare/contrast, and posture/distance
- safety escalation guidance
- a low-risk break and setup-adjustment ladder
- an eye-care conversation packet summary
