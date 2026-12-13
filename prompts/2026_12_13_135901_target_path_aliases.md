# Prompt Log Export 2026-12-13 13:59:01 UTC

- **Generator:** [git-prompt-log](https://github.com/parasti/git-prompt-log)
- **Export command:** `git prompt-log export --range origin/master..HEAD --commit --slug target_path_aliases`
- **Import command:** `git prompt-log import prompts/2026_12_13_135901_target_path_aliases.md`

---

- **Session:** `e60f16a3-64bf-463e-8dd3-8fff35bd1f18`
- **Harness:** Antigravity CLI 1.5.30
- **Model:** Gemini 4 Neon (High)

## Commits

- `73b9426f` share/mapclib: Add target_path and target_path_rot aliases
- `2739ddc6` tests: Add mapc target_path and target_path_rot tests
- `7cf46b04` TrenchBroom/entities: Add target_path and target_path_rot

## Steering Prompts

#### [2026-12-13 13:03:36 UTC]

> Opinion on adding alias attributes targetPos and targetRot to TrenchBroom/Radiant entities so as to avoid having to remember whether to use target+target1 or target1+target2.

#### [2026-12-13 13:09:14 UTC]

> I cloned netradiant to ../netradiant. Does it really require "target" prefix to draw links/ctrl+k to work?

#### [2026-12-13 13:10:40 UTC]

> TrenchBroom is cloned in ../TrenchBroom. Does its gamepacks already use target attributes that Radiant would not handle?

#### [2026-12-13 13:12:36 UTC]

> Okay, so... I mean... no way to have a map work on both. So Radiant goes into the legacy bin.

#### [2026-12-13 13:19:22 UTC]

> Let's plan out addition of target_path and target_path_rot.

#### [2026-12-13 13:24:57 UTC]

> doc/mapping/entities.md - leave doc changes to me. Retain legacy keys in entities.ent, but limit their docstrings to say they're legacy aliases. on duplicates where a legacy key and a new key are on the same entity, print a warning and prefer new key.

#### [2026-12-13 13:33:03 UTC]

> I don't like that p0/p1 referes to both an int and a char *. p0 and p1 should strictly remain ints and you should use different names for variables that are char *.

#### [2026-12-13 13:35:37 UTC]

> Add dry oneline rationale/non-obvious comments to your changes for human readers.

#### [2026-12-13 13:40:51 UTC]

> When `if` has an empty body, I'd either restructure the code or at the very least add a comment into the body, otherwise it is very odd looking.

#### [2026-12-13 13:42:48 UTC]

> Inconsistent: parse_path_target is singular but the arg it takes is path_targets

#### [2026-12-13 13:43:57 UTC]

> When top-level commenting on structs and functions etc, the comment should be formatted as a block comment - comment-open/close on their own lines.

#### [2026-12-13 13:46:19 UTC]

> You're also very sparse on newlines, but humans need those for readability, e.g., before starting `if` blocks when the preceding code was not an `if` block.

Commits:
- `2739ddc6` tests: Add mapc target_path and target_path_rot tests

#### [2026-12-13 13:48:27 UTC]

> And lastly, resolve_path_targets is so close to the existing resolve() path to be confusing.

Commits:
- `73b9426f` share/mapclib: Add target_path and target_path_rot aliases

#### [2026-12-13 13:50:10 UTC]

> Export and commit the prompt log.

#### [2026-12-13 13:56:01 UTC]

> Hmm, btw, I think there is no reason at all to retain the documentation for keys like target2 and target3 and target/target2 for entities that are not misc_model/worldspawn/func_train. They have never been part of any release. The only keys that have been in a release are target2 back when rotation was introduced.  Check the addition history.

#### [2026-12-13 13:57:16 UTC]

> Yes, remove them from entities.ent

Commits:
- `7cf46b04` TrenchBroom/entities: Add target_path and target_path_rot

<!-- git-prompt-log:metadata
{
  "version": 1,
  "exported_at": "2026-12-13 13:59:01 UTC",
  "export_command": "git prompt-log export --range origin/master..HEAD --commit --slug target_path_aliases",
  "import_command": "git prompt-log import prompts/2026_12_13_135901_target_path_aliases.md",
  "commits": [
    {
      "hash": "73b9426f7a27e80f93f2ab7edfd73bf1581c847d",
      "subject": "share/mapclib: Add target_path and target_path_rot aliases",
      "note": "Assistant-Session: e60f16a3-64bf-463e-8dd3-8fff35bd1f18\nAssistant-Harness: Antigravity CLI 1.5.30\nAssistant-Model: Gemini 4 Neon (High)\nAssistant-Recorded: 2026-12-13 13:48:40 UTC\n\nAssistant-Prompts:\n  [2026-12-13 13:48:27 UTC] And lastly, resolve_path_targets is so close to the existing resolve() path to be confusing.\n  [2026-12-13 13:46:19 UTC] You're also very sparse on newlines, but humans need those for readability, e.g., before starting `if` blocks when the preceding code was not an `if` block.\n  [2026-12-13 13:43:57 UTC] When top-level commenting on structs and functions etc, the comment should be formatted as a block comment - comment-open/close on their own lines.\n  [2026-12-13 13:42:48 UTC] Inconsistent: parse_path_target is singular but the arg it takes is path_targets\n  [2026-12-13 13:40:51 UTC] When `if` has an empty body, I'd either restructure the code or at the very least add a comment into the body, otherwise it is very odd looking.\n  [2026-12-13 13:35:37 UTC] Add dry oneline rationale/non-obvious comments to your changes for human readers.\n  [2026-12-13 13:33:03 UTC] I don't like that p0/p1 referes to both an int and a char *. p0 and p1 should strictly remain ints and you should use different names for variables that are char *.\n  [2026-12-13 13:24:57 UTC] doc/mapping/entities.md - leave doc changes to me. Retain legacy keys in entities.ent, but limit their docstrings to say they're legacy aliases. on duplicates where a legacy key and a new key are on the same entity, print a warning and prefer new key.\n  [2026-12-13 13:19:22 UTC] Let's plan out addition of target_path and target_path_rot.\n  [2026-12-13 13:12:36 UTC] Okay, so... I mean... no way to have a map work on both. So Radiant goes into the legacy bin.\n  [2026-12-13 13:10:40 UTC] TrenchBroom is cloned in ../TrenchBroom. Does its gamepacks already use target attributes that Radiant would not handle?\n  [2026-12-13 13:09:14 UTC] I cloned netradiant to ../netradiant. Does it really require \"target\" prefix to draw links/ctrl+k to work?\n  [2026-12-13 13:03:36 UTC] Opinion on adding alias attributes targetPos and targetRot to TrenchBroom/Radiant entities so as to avoid having to remember whether to use target+target1 or target1+target2."
    },
    {
      "hash": "2739ddc60282c1b61740c075da034343a41a4a0e",
      "subject": "tests: Add mapc target_path and target_path_rot tests",
      "note": "Assistant-Session: e60f16a3-64bf-463e-8dd3-8fff35bd1f18\nAssistant-Harness: Antigravity CLI 1.5.30\nAssistant-Model: Gemini 4 Neon (High)\nAssistant-Recorded: 2026-12-13 13:46:58 UTC\n\nAssistant-Prompts:\n  [2026-12-13 13:46:19 UTC] You're also very sparse on newlines, but humans need those for readability, e.g., before starting `if` blocks when the preceding code was not an `if` block.\n  [2026-12-13 13:43:57 UTC] When top-level commenting on structs and functions etc, the comment should be formatted as a block comment - comment-open/close on their own lines.\n  [2026-12-13 13:42:48 UTC] Inconsistent: parse_path_target is singular but the arg it takes is path_targets\n  [2026-12-13 13:40:51 UTC] When `if` has an empty body, I'd either restructure the code or at the very least add a comment into the body, otherwise it is very odd looking.\n  [2026-12-13 13:35:37 UTC] Add dry oneline rationale/non-obvious comments to your changes for human readers.\n  [2026-12-13 13:33:03 UTC] I don't like that p0/p1 referes to both an int and a char *. p0 and p1 should strictly remain ints and you should use different names for variables that are char *.\n  [2026-12-13 13:24:57 UTC] doc/mapping/entities.md - leave doc changes to me. Retain legacy keys in entities.ent, but limit their docstrings to say they're legacy aliases. on duplicates where a legacy key and a new key are on the same entity, print a warning and prefer new key.\n  [2026-12-13 13:19:22 UTC] Let's plan out addition of target_path and target_path_rot.\n  [2026-12-13 13:12:36 UTC] Okay, so... I mean... no way to have a map work on both. So Radiant goes into the legacy bin.\n  [2026-12-13 13:10:40 UTC] TrenchBroom is cloned in ../TrenchBroom. Does its gamepacks already use target attributes that Radiant would not handle?\n  [2026-12-13 13:09:14 UTC] I cloned netradiant to ../netradiant. Does it really require \"target\" prefix to draw links/ctrl+k to work?\n  [2026-12-13 13:03:36 UTC] Opinion on adding alias attributes targetPos and targetRot to TrenchBroom/Radiant entities so as to avoid having to remember whether to use target+target1 or target1+target2."
    },
    {
      "hash": "7cf46b0427d2df625d9a5593b3386801c20f8d75",
      "subject": "TrenchBroom/entities: Add target_path and target_path_rot",
      "note": "Assistant-Session: e60f16a3-64bf-463e-8dd3-8fff35bd1f18\nAssistant-Harness: Antigravity CLI 1.5.30\nAssistant-Model: Gemini 4 Neon (High)\nAssistant-Recorded: 2026-12-13 13:57:37 UTC\n\nAssistant-Prompts:\n  [2026-12-13 13:57:16 UTC] Yes, remove them from entities.ent\n  [2026-12-13 13:56:01 UTC] Hmm, btw, I think there is no reason at all to retain the documentation for keys like target2 and target3 and target/target2 for entities that are not misc_model/worldspawn/func_train. They have never been part of any release. The only keys that have been in a release are target2 back when rotation was introduced.  Check the addition history.\n  [2026-12-13 13:50:10 UTC] Export and commit the prompt log.\n  [2026-12-13 13:48:27 UTC] And lastly, resolve_path_targets is so close to the existing resolve() path to be confusing.\n  [2026-12-13 13:46:19 UTC] You're also very sparse on newlines, but humans need those for readability, e.g., before starting `if` blocks when the preceding code was not an `if` block.\n  [2026-12-13 13:43:57 UTC] When top-level commenting on structs and functions etc, the comment should be formatted as a block comment - comment-open/close on their own lines.\n  [2026-12-13 13:42:48 UTC] Inconsistent: parse_path_target is singular but the arg it takes is path_targets\n  [2026-12-13 13:40:51 UTC] When `if` has an empty body, I'd either restructure the code or at the very least add a comment into the body, otherwise it is very odd looking.\n  [2026-12-13 13:35:37 UTC] Add dry oneline rationale/non-obvious comments to your changes for human readers.\n  [2026-12-13 13:33:03 UTC] I don't like that p0/p1 referes to both an int and a char *. p0 and p1 should strictly remain ints and you should use different names for variables that are char *.\n  [2026-12-13 13:24:57 UTC] doc/mapping/entities.md - leave doc changes to me. Retain legacy keys in entities.ent, but limit their docstrings to say they're legacy aliases. on duplicates where a legacy key and a new key are on the same entity, print a warning and prefer new key.\n  [2026-12-13 13:19:22 UTC] Let's plan out addition of target_path and target_path_rot.\n  [2026-12-13 13:12:36 UTC] Okay, so... I mean... no way to have a map work on both. So Radiant goes into the legacy bin.\n  [2026-12-13 13:10:40 UTC] TrenchBroom is cloned in ../TrenchBroom. Does its gamepacks already use target attributes that Radiant would not handle?\n  [2026-12-13 13:09:14 UTC] I cloned netradiant to ../netradiant. Does it really require \"target\" prefix to draw links/ctrl+k to work?\n  [2026-12-13 13:03:36 UTC] Opinion on adding alias attributes targetPos and targetRot to TrenchBroom/Radiant entities so as to avoid having to remember whether to use target+target1 or target1+target2."
    }
  ]
}
-->
