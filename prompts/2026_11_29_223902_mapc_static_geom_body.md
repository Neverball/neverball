# Prompt Log Export 2026-11-29 22:39:02 UTC

- **Generator:** [git-prompt-log](https://github.com/parasti/git-prompt-log)
- **Export command:** `git prompt-log export --commit --slug mapc_static_geom_body`
- **Import command:** `git prompt-log import prompts/2026_11_29_223902_mapc_static_geom_body.md`

---

- **Session:** `83daac48-a00b-4ef1-aa1e-89bd05c9032e`
- **Harness:** Antigravity CLI 1.5.20
- **Model:** Gemini 4 Hydrogen (Medium)

## Commits

- `1d6b2837` mapc: fix static meshes disappearing when no worldspawn exists

## Steering Prompts

#### [2026-11-29 22:24:16 UTC]

> Why is saturn's solid layer invisible in-game? Looks like a regression.

#### [2026-11-29 22:31:05 UTC]

> Hmm, feels like mapc should be adding at least one body if static geometry is encountered. Otherwise, wtf is the point?

#### [2026-11-29 22:38:38 UTC]

> Commit with message "mapc: fix static meshes disappearing when no worldspawn exists", then export and commit the prompt log.

Commits:
- `1d6b2837` mapc: fix static meshes disappearing when no worldspawn exists

<!-- git-prompt-log:metadata
{
  "version": 1,
  "exported_at": "2026-11-29 22:39:02 UTC",
  "export_command": "git prompt-log export --commit --slug mapc_static_geom_body",
  "import_command": "git prompt-log import prompts/2026_11_29_223902_mapc_static_geom_body.md",
  "commits": [
    {
      "hash": "1d6b2837bd02bc94fa527dec4045da6245d61b31",
      "subject": "mapc: fix static meshes disappearing when no worldspawn exists",
      "note": "Assistant-Session: 83daac48-a00b-4ef1-aa1e-89bd05c9032e\nAssistant-Harness: Antigravity CLI 1.5.20\nAssistant-Model: Gemini 4 Hydrogen (Medium)\nAssistant-Recorded: 2026-11-29 22:38:58 UTC\n\nAssistant-Prompts:\n  [2026-11-29 22:38:38 UTC] Commit with message \"mapc: fix static meshes disappearing when no worldspawn exists\", then export and commit the prompt log.\n  [2026-11-29 22:31:05 UTC] Hmm, feels like mapc should be adding at least one body if static geometry is encountered. Otherwise, wtf is the point?\n  [2026-11-29 22:24:16 UTC] Why is saturn's solid layer invisible in-game? Looks like a regression."
    }
  ]
}
-->
