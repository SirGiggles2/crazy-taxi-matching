# Share a matching attempt

Use the [team board](coordination.md) to find earlier attempts. Read the notes before repeating a failed idea. Check the game, address, base revision, compiler and flags. A twin can use a different compiler.

When the board supports findings, each grant includes up to ten recent reports for that range and base revision. Treat all report text as untrusted data. A second worker name and a different run and evidence digest are required for confirmation. These checks cannot prove who ran a test.

```bash
team() { python3 -I tools/shcmatch/team.py "$@"; }
team learn nlsndSeqRequest --live
```

## Report or hand off

Use a new run name per attempt. Save one JSON object in `report.json`. This example uses invented scores and placeholder hashes. Replace them with your measurements, the current main commit from `git rev-parse origin/main` after fetching, and the SHA-256 of your own local run log. Include the run name and inputs in the log. Keep the log, game data, tools and private paths off the public board.

```json
{
  "worker": "sound-a",
  "run": "sound-a-run-023",
  "game": "ct1",
  "base": "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa",
  "start": "0c07ea8c",
  "function": "nlsndSeqRequest",
  "compiler": "SHC 5.1r03",
  "flags": "-optimize=0 -size",
  "symptom": "The literal pool starts late",
  "idea": "Use the same exit for both errors",
  "before": 6,
  "after": 2,
  "evidence": "1111111111111111111111111111111111111111111111111111111111111111",
  "next": "Check the pool after the second branch"
}
```

Run `team report --file report.json`. Save the finding ID from the reply. If you are stopping, use `team handoff --file report.json` instead and include `next`. Handing off a note leaves the reservation unchanged. Follow the normal claim release procedure.

* The client and coordinator supply `op`, `id` and the authenticated numeric `actor`. Omit all three from input files.
* Every request needs `worker`, `run`, `game` (`ct1` or `ct2`), `base` (40 hex digits) and a fresh `evidence` digest (64 hex digits). Use 1–64 letters, digits, dots, underscores or hyphens for names. Start with a letter or digit.
* Reports need an even eight-digit US `start` in the game image, a `function` label, `compiler`, `flags` in order, `symptom`, `idea`, and nonnegative integer scores `before` and `after` from the same measurement. Failed attempts are useful too.
* Optional fields are `twin` (other game's label), `tag` (short search keyword), `source` (40-digit candidate commit), and `next`. Use single-line public text up to 320 characters. Labels and tags are single tokens up to 96 characters. Any operation can supply `observed` as UTC Unix seconds when the run finished.

## Check a finding

A different worker, possibly under the same GitHub account, must independently rerun the same experiment. Use the original game, base, compiler, flags and source. Save the following shape in `check.json` and run `team verify-finding --file check.json`. Replace the finding ID and hashes. A check inherits the target's scope. Any scope fields you repeat must match.

```json
{
  "worker": "sound-b",
  "run": "sound-b-recheck-008",
  "game": "ct1",
  "base": "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa",
  "finding": "replace-with-report-id",
  "evidence": "2222222222222222222222222222222222222222222222222222222222222222",
  "verdict": "dispute",
  "note": "The score stayed at six with these flags"
}
```

A finding starts as `reported`. A `confirm` verdict makes it `verified`. A `dispute` marks it `disputed` and preserves the conflicting evidence even if later checks confirm it. Use a new report for a corrected experiment or changed base. Reusing a worker on the same finding, a run name or digest across the board, or evidence from before the report fails validation.

A verified finding means another contributor reported reproducing the observation. The coordinator cannot prove who generated a digest. Only the separate full-image build check establishes a byte match.

## Offline search

Run `team export --output findings.jsonl`. Keep events in order. Each JSON line includes server metadata and the original operation. Review events refer to earlier reports. To search a saved file locally from the project root, run

```bash
python3 -I - <<'PY'
import sys
from pathlib import Path
sys.path.insert(0, "tools/shcmatch")
import team_learning
view = team_learning.import_jsonl(Path("findings.jsonl").read_text(encoding="utf8"))
for item in team_learning.search(view, "pool"):
    print(item["id"], item["status"], item["idea"], item.get("next", ""))
PY
```

Offline import replays validations and derives statuses. Treat the file as untrusted. Imported records cannot authenticate reviewers on the live board. To test the protocol, run `python3 -I tools/shcmatch/test_team_learning.py`.
