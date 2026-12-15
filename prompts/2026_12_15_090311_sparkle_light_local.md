# Prompt Log Export 2026-12-15 09:03:11 UTC

- **Generator:** [git-prompt-log](https://github.com/parasti/git-prompt-log)
- **Export command:** `git prompt-log export --commit --slug sparkle_light_local`
- **Import command:** `git prompt-log import prompts/2026_12_15_090311_sparkle_light_local.md`

---

- **Session:** `cc47be79-b16b-4ea4-8b51-96341ae33733`
- **Harness:** Antigravity CLI 1.5.31
- **Model:** Gemini 4 Neon (High)

## Commits

- `8aedfacb` ball/game_draw: Position sparkle light in entity local space

## Steering Prompts

#### [2026-12-15 08:32:03 UTC]

> So here's a weird one: goal particle system is implemented with a bunch of triangles rotating around Y but their vertices are rendered as point sprites, and there is a neat fade effect applied to them using a rotating light (GL_LIGHT2) and a fully transparent ambient material color, so the particles fade in and out randomly. But the rotating light rotates in the XZ plane around the Y axis, so when a goal is say rotated itself 90 degrees, the particles tend to fade out all at the same time, looking like a bug.

Commits:
- `8aedfacb` ball/game_draw: Position sparkle light in entity local space

<!-- git-prompt-log:metadata
{
  "version": 1,
  "exported_at": "2026-12-15 09:03:11 UTC",
  "export_command": "git prompt-log export --commit --slug sparkle_light_local",
  "import_command": "git prompt-log import prompts/2026_12_15_090311_sparkle_light_local.md",
  "commits": [
    {
      "hash": "8aedfacbae1f294e07a3bb0fa07aa1da3c4cafcf",
      "subject": "ball/game_draw: Position sparkle light in entity local space",
      "note": "Assistant-Session: cc47be79-b16b-4ea4-8b51-96341ae33733\nAssistant-Harness: Antigravity CLI 1.5.31\nAssistant-Model: Gemini 4 Neon (High)\nAssistant-Recorded: 2026-12-15 08:38:10 UTC\n\nAssistant-Prompts:\n  [2026-12-15 08:32:03 UTC] So here's a weird one: goal particle system is implemented with a bunch of triangles rotating around Y but their vertices are rendered as point sprites, and there is a neat fade effect applied to them using a rotating light (GL_LIGHT2) and a fully transparent ambient material color, so the particles fade in and out randomly. But the rotating light rotates in the XZ plane around the Y axis, so when a goal is say rotated itself 90 degrees, the particles tend to fade out all at the same time, looking like a bug."
    }
  ]
}
-->
