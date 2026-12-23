# Matching ledger

Keep the historical `ct1.jsonl` and `ct2.jsonl` files. New workers write separate files
in `notes/<game>-<start>-<issue>-<worker>.jsonl`. See [coordination](../../../docs/coordination.md). One JSON object per line, append only. Every matching try is logged
(dk-match section 5, `skills/decomp-king/dk-match/SKILL.md`). Never edit or delete old lines.
