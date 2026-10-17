# Verification

17 October 2026. Windows PowerShell, MinGW GCC 6.3.0 (C++11), Python 3.10.9. Pillow 12.0.0 is used only to render the captured text; the C++ app has no third-party dependencies.

```powershell
python -B scripts/verify.py
```

Passed: compile original seven `.cpp` application files using `g++ -std=c++11 -Wall -Wextra`, run the real main entry point with choice 5, and confirm exit 0 and `[SYSTEM OFFLINE]`. Executable/class output is temporary; uploaded binaries are not executed.

The helper then compiles `scripts/demo.cpp` with all existing module/display/utility files except `main.cpp`. It feeds fictional values through the actual public operations using `cin` streams and checks the captured `cout` ordering. All four checks passed: supply LIFO, volunteer FIFO, emergency priority and two circular vehicle rotations. The harness prints genuine selected ID/location/rotation lines, omitting repetitive decorations/prompts. These are real module calls rather than a rewritten algorithm or fake backend.

Capture: `python -B scripts/verify.py | Set-Content -Encoding utf8 docs/assets/demo-transcript.txt`. `docs/assets/demo-run.png` is a Pillow/Consolas rendering of those captured lines, explicitly labeled as a transcript rendering. No native terminal screenshot is claimed.

All data is in memory, all identifiers and inputs are fictional, and temporary executables are removed. No records, credentials or external services are involved. There is no existing standalone automated test suite. The check does not cover every UI pause/input path, full capacity/wraparound boundaries, end-of-file behavior, equal-priority stability or exhaustive memory safety. Those are limits of coverage, not claims of known runtime failure.
