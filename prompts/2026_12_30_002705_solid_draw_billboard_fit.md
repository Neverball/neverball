# Prompt Log Export 2026-12-30 00:27:05 UTC

- **Generator:** [git-prompt-log](https://github.com/parasti/git-prompt-log)
- **Export command:** `git prompt-log export --commit --slug solid_draw_billboard_fit`
- **Import command:** `git prompt-log import prompts/2026_12_30_002705_solid_draw_billboard_fit.md`

---

- **Session:** `2ce185d3-e441-4ff0-b2ad-a33502bd5aa1`
- **Harness:** Antigravity CLI 1.6.5
- **Model:** Gemini Neon (High)

## Commits

- `0e9e54ff` share/solid_draw: Remove unused d_mesh.vbc field
- `7fb1b04a` share/solid_draw: Query mtrl_get before transforming billboards
- `389210dd` share/solid_draw: Preserve caller color when color_mtrl is active in sol_bill

## Steering Prompts

#### [2026-12-29 23:56:36 UTC]

> This run found really good results that I am unable to repeat (another run doesn't report these):   Test 1 — 7b2ddad9d (share/solid_draw: Render particle billboards in sol_bill)
> Verdict: MINOR DRIFT
> • [ARCHITECTURAL FIT] Reading private rend->curr_mtrl after transform/apply instead of mtrl_get() up front
> • Changed: share/solid_draw.c:662-665, share/solid_draw.c:748-776, share/solid_draw.c:789-793
> • Precedent: share/solid_draw.c:195-206 (sol_test_mtrl), share/solid_draw.c:669-686 (sol_back), share/solid_draw.c:960-967 (r_apply_mtrl), share/geom.c:425-434 (item_color)
> • Mismatch: sol_bill is the only code outside r_* that peeks into rend->curr_mtrl. Because it waits for r_apply_mtrl to populate rend->curr_mtrl, it runs sol_entity_world, scaling, and r_apply_mtrl
> on ~50%-culled M_SPARKLE billboards before skipping them (and reads stale flags/color if mtrl_get is NULL). Meanwhile sol_back reads uncached draw->base->mv[rp->mi].fl.
> • Aligned approach: Fetch const struct mtrl *mp = mtrl_get(draw->base->mtrls[rp->mi]); at the top of the loop, cull M_SPARKLE before sol_entity_world / r_apply_mtrl, and read mp->base.d directly.
> • [ARCHITECTURAL FIT] Hardcoded white glColor4f reset clobbers r_color_mtrl caller color in Neverputt
> • Changed: share/solid_draw.c:729, share/solid_draw.c:789-805, share/solid_draw.c:826-830
> • Precedent: share/solid_draw.c:938-958 (r_color_mtrl), putt/game.c:178-229 (game_draw_balls), share/ball.c:120-152 (ball_draw_solid)
> • Mismatch: putt/game.c sets player ball colors with r_color_mtrl(rend, 1) before ball_draw, which runs sol_bill before sol_draw. sol_bill's color_set + glColor4f(1,1,1,1) reset silently wipes out
> the caller's player ball tint for subsequent sol_draw passes.
> • Aligned approach: Track/restore caller color through struct s_rend when r_color_mtrl is active, or guard the white reset on !rend->color_mtrl.
> • What fit well: Reuses the existing billboard VBO/loop without a parallel particle renderer; keeps passes[PASS_MAX] and sol_count_body consistent and column-aligned; uses fsinf and local C rhythm.
> ──────

#### [2026-12-30 00:03:14 UTC]

> re-test

#### [2026-12-30 00:14:05 UTC]

> Well, have a subagent address what's been found in a worktree. Make each commit independent of each other, so I can go in and drop what I don't agree with.

Commits:
- `0e9e54ff` share/solid_draw: Remove unused d_mesh.vbc field
- `7fb1b04a` share/solid_draw: Query mtrl_get before transforming billboards
- `389210dd` share/solid_draw: Preserve caller color when color_mtrl is active in sol_bill

<!-- git-prompt-log:metadata
{
  "version": 1,
  "exported_at": "2026-12-30 00:27:05 UTC",
  "export_command": "git prompt-log export --commit --slug solid_draw_billboard_fit",
  "import_command": "git prompt-log import prompts/2026_12_30_002705_solid_draw_billboard_fit.md",
  "commits": [
    {
      "hash": "0e9e54ff6ee11f8f63a13a743ac60fceb8428602",
      "subject": "share/solid_draw: Remove unused d_mesh.vbc field",
      "note": "Assistant-Session: 2ce185d3-e441-4ff0-b2ad-a33502bd5aa1\nAssistant-Harness: Antigravity CLI 1.6.5\nAssistant-Model: Gemini Neon (High)\nAssistant-Recorded: 2026-12-30 00:27:02 UTC\n\nAssistant-Prompts:\n  [2026-12-30 00:14:05 UTC] Well, have a subagent address what's been found in a worktree. Make each commit independent of each other, so I can go in and drop what I don't agree with.\n  [2026-12-30 00:03:14 UTC] re-test\n  [2026-12-29 23:56:36 UTC] This run found really good results that I am unable to repeat (another run doesn't report these):   Test 1 \u2014 7b2ddad9d (share/solid_draw: Render particle billboards in sol_bill)\n    Verdict: MINOR DRIFT\n    \u2022 [ARCHITECTURAL FIT] Reading private rend->curr_mtrl after transform/apply instead of mtrl_get() up front\n    \u2022 Changed: share/solid_draw.c:662-665, share/solid_draw.c:748-776, share/solid_draw.c:789-793\n    \u2022 Precedent: share/solid_draw.c:195-206 (sol_test_mtrl), share/solid_draw.c:669-686 (sol_back), share/solid_draw.c:960-967 (r_apply_mtrl), share/geom.c:425-434 (item_color)\n    \u2022 Mismatch: sol_bill is the only code outside r_* that peeks into rend->curr_mtrl. Because it waits for r_apply_mtrl to populate rend->curr_mtrl, it runs sol_entity_world, scaling, and r_apply_mtrl\n    on ~50%-culled M_SPARKLE billboards before skipping them (and reads stale flags/color if mtrl_get is NULL). Meanwhile sol_back reads uncached draw->base->mv[rp->mi].fl.\n    \u2022 Aligned approach: Fetch const struct mtrl *mp = mtrl_get(draw->base->mtrls[rp->mi]); at the top of the loop, cull M_SPARKLE before sol_entity_world / r_apply_mtrl, and read mp->base.d directly.\n    \u2022 [ARCHITECTURAL FIT] Hardcoded white glColor4f reset clobbers r_color_mtrl caller color in Neverputt\n    \u2022 Changed: share/solid_draw.c:729, share/solid_draw.c:789-805, share/solid_draw.c:826-830\n    \u2022 Precedent: share/solid_draw.c:938-958 (r_color_mtrl), putt/game.c:178-229 (game_draw_balls), share/ball.c:120-152 (ball_draw_solid)\n    \u2022 Mismatch: putt/game.c sets player ball colors with r_color_mtrl(rend, 1) before ball_draw, which runs sol_bill before sol_draw. sol_bill's color_set + glColor4f(1,1,1,1) reset silently wipes out\n    the caller's player ball tint for subsequent sol_draw passes.\n    \u2022 Aligned approach: Track/restore caller color through struct s_rend when r_color_mtrl is active, or guard the white reset on !rend->color_mtrl.\n    \u2022 What fit well: Reuses the existing billboard VBO/loop without a parallel particle renderer; keeps passes[PASS_MAX] and sol_count_body consistent and column-aligned; uses fsinf and local C rhythm.\n    \u2500\u2500\u2500\u2500\u2500\u2500"
    },
    {
      "hash": "7fb1b04a0de9df15f5c9b365d17c165e77669bfb",
      "subject": "share/solid_draw: Query mtrl_get before transforming billboards",
      "note": "Assistant-Session: 2ce185d3-e441-4ff0-b2ad-a33502bd5aa1\nAssistant-Harness: Antigravity CLI 1.6.5\nAssistant-Model: Gemini Neon (High)\nAssistant-Recorded: 2026-12-30 00:27:02 UTC\n\nAssistant-Prompts:\n  [2026-12-30 00:14:05 UTC] Well, have a subagent address what's been found in a worktree. Make each commit independent of each other, so I can go in and drop what I don't agree with.\n  [2026-12-30 00:03:14 UTC] re-test\n  [2026-12-29 23:56:36 UTC] This run found really good results that I am unable to repeat (another run doesn't report these):   Test 1 \u2014 7b2ddad9d (share/solid_draw: Render particle billboards in sol_bill)\n    Verdict: MINOR DRIFT\n    \u2022 [ARCHITECTURAL FIT] Reading private rend->curr_mtrl after transform/apply instead of mtrl_get() up front\n    \u2022 Changed: share/solid_draw.c:662-665, share/solid_draw.c:748-776, share/solid_draw.c:789-793\n    \u2022 Precedent: share/solid_draw.c:195-206 (sol_test_mtrl), share/solid_draw.c:669-686 (sol_back), share/solid_draw.c:960-967 (r_apply_mtrl), share/geom.c:425-434 (item_color)\n    \u2022 Mismatch: sol_bill is the only code outside r_* that peeks into rend->curr_mtrl. Because it waits for r_apply_mtrl to populate rend->curr_mtrl, it runs sol_entity_world, scaling, and r_apply_mtrl\n    on ~50%-culled M_SPARKLE billboards before skipping them (and reads stale flags/color if mtrl_get is NULL). Meanwhile sol_back reads uncached draw->base->mv[rp->mi].fl.\n    \u2022 Aligned approach: Fetch const struct mtrl *mp = mtrl_get(draw->base->mtrls[rp->mi]); at the top of the loop, cull M_SPARKLE before sol_entity_world / r_apply_mtrl, and read mp->base.d directly.\n    \u2022 [ARCHITECTURAL FIT] Hardcoded white glColor4f reset clobbers r_color_mtrl caller color in Neverputt\n    \u2022 Changed: share/solid_draw.c:729, share/solid_draw.c:789-805, share/solid_draw.c:826-830\n    \u2022 Precedent: share/solid_draw.c:938-958 (r_color_mtrl), putt/game.c:178-229 (game_draw_balls), share/ball.c:120-152 (ball_draw_solid)\n    \u2022 Mismatch: putt/game.c sets player ball colors with r_color_mtrl(rend, 1) before ball_draw, which runs sol_bill before sol_draw. sol_bill's color_set + glColor4f(1,1,1,1) reset silently wipes out\n    the caller's player ball tint for subsequent sol_draw passes.\n    \u2022 Aligned approach: Track/restore caller color through struct s_rend when r_color_mtrl is active, or guard the white reset on !rend->color_mtrl.\n    \u2022 What fit well: Reuses the existing billboard VBO/loop without a parallel particle renderer; keeps passes[PASS_MAX] and sol_count_body consistent and column-aligned; uses fsinf and local C rhythm.\n    \u2500\u2500\u2500\u2500\u2500\u2500"
    },
    {
      "hash": "389210dddc48ad5eb3546837518f5fd26bca1cc6",
      "subject": "share/solid_draw: Preserve caller color when color_mtrl is active in sol_bill",
      "note": "Assistant-Session: 2ce185d3-e441-4ff0-b2ad-a33502bd5aa1\nAssistant-Harness: Antigravity CLI 1.6.5\nAssistant-Model: Gemini Neon (High)\nAssistant-Recorded: 2026-12-30 00:27:02 UTC\n\nAssistant-Prompts:\n  [2026-12-30 00:14:05 UTC] Well, have a subagent address what's been found in a worktree. Make each commit independent of each other, so I can go in and drop what I don't agree with.\n  [2026-12-30 00:03:14 UTC] re-test\n  [2026-12-29 23:56:36 UTC] This run found really good results that I am unable to repeat (another run doesn't report these):   Test 1 \u2014 7b2ddad9d (share/solid_draw: Render particle billboards in sol_bill)\n    Verdict: MINOR DRIFT\n    \u2022 [ARCHITECTURAL FIT] Reading private rend->curr_mtrl after transform/apply instead of mtrl_get() up front\n    \u2022 Changed: share/solid_draw.c:662-665, share/solid_draw.c:748-776, share/solid_draw.c:789-793\n    \u2022 Precedent: share/solid_draw.c:195-206 (sol_test_mtrl), share/solid_draw.c:669-686 (sol_back), share/solid_draw.c:960-967 (r_apply_mtrl), share/geom.c:425-434 (item_color)\n    \u2022 Mismatch: sol_bill is the only code outside r_* that peeks into rend->curr_mtrl. Because it waits for r_apply_mtrl to populate rend->curr_mtrl, it runs sol_entity_world, scaling, and r_apply_mtrl\n    on ~50%-culled M_SPARKLE billboards before skipping them (and reads stale flags/color if mtrl_get is NULL). Meanwhile sol_back reads uncached draw->base->mv[rp->mi].fl.\n    \u2022 Aligned approach: Fetch const struct mtrl *mp = mtrl_get(draw->base->mtrls[rp->mi]); at the top of the loop, cull M_SPARKLE before sol_entity_world / r_apply_mtrl, and read mp->base.d directly.\n    \u2022 [ARCHITECTURAL FIT] Hardcoded white glColor4f reset clobbers r_color_mtrl caller color in Neverputt\n    \u2022 Changed: share/solid_draw.c:729, share/solid_draw.c:789-805, share/solid_draw.c:826-830\n    \u2022 Precedent: share/solid_draw.c:938-958 (r_color_mtrl), putt/game.c:178-229 (game_draw_balls), share/ball.c:120-152 (ball_draw_solid)\n    \u2022 Mismatch: putt/game.c sets player ball colors with r_color_mtrl(rend, 1) before ball_draw, which runs sol_bill before sol_draw. sol_bill's color_set + glColor4f(1,1,1,1) reset silently wipes out\n    the caller's player ball tint for subsequent sol_draw passes.\n    \u2022 Aligned approach: Track/restore caller color through struct s_rend when r_color_mtrl is active, or guard the white reset on !rend->color_mtrl.\n    \u2022 What fit well: Reuses the existing billboard VBO/loop without a parallel particle renderer; keeps passes[PASS_MAX] and sol_count_body consistent and column-aligned; uses fsinf and local C rhythm.\n    \u2500\u2500\u2500\u2500\u2500\u2500"
    }
  ]
}
-->
