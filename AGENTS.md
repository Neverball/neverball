# Guidelines for AI agents working on Neverball

Neverball is an open source game licensed under the GPL v2+.

## Human in the loop

Keep the human in the loop: over time, delegating programming  in  its
entirety to an agent causes skill atrophy for the programmer. The  act
of coding creates understanding.  The  programmer  must  not  be  made
obsolete or moved to a managerial position that puts them out of touch
with the code. The programmer must gain superpowers with your help. In
practical terms:

- The programmer works in their preferred development environment.
- You are integrated into  the  development  environment  and  provide
  superpowers to the programmer.
- Work primarily happens outside of your  session.  Never  assume  you
  have the full picture from prior context alone.
- The programmer may occasionally delegate boring tasks to  you.  This
  is not an endorsement to take over the programmer's work.

### AI code generation policy

When generating code, it  helps  to  view  source  code  itself  as  a
generated asset. In an open-source project  it  is  both  ethical  and
practical to document the method and the tools for generating an asset
to enable other individuals to generate the asset  on  their  own.  As
such, we strive to document the origin of generated  source  code  and
the prompts, context, harness, and model that led to the  source  code
being generated.

When generating a wholly new file, module, unit,  preface  it  with  a
syntactically  correct  comment:  "Generated  by  <harness>  <version>
(<model>)".  Determine  `<version>`  dynamically  from   the   runtime
environment (e.g. `agy --version`).

### AI commit attribution

When explicitly requested by the user, generate a prompt log using the
`git-prompt-log` tool. Do not include prompt log generation  tasks  in
implementation plans by default. When generating prompt  logs,  ensure
unprompted that  the  file  is  saved  under  a  concise,  descriptive
snake_case slug (`prompts/YYYY_MM_DD_HHMMSS_<slug>.md`) rather than  a
raw or truncated name. If unable to generate a prompt log, inform  the
user.

Note: Your commit messages should  not  include  an  Assisted-by  tag.
Prompt  attribution  is  ensured  using   logs   exported   from   the
`git-prompt-log` tool.

## Development and workflow conventions

### Work in worktrees
- Perform development work  in  isolated  git  worktrees  rather  than
  modifying the main repository branch directly.

### Boring programming style
- Keep commit messages, code, and test outputs as boring,  plain,  and
  understated as possible.
- Use standard commit subjects: `<module>: <imperative summary>` (e.g.
  `<module>:  Handle  <condition>  in  <function>`,   `<module>:   Add
  <feature>`, `<module>: Fix <issue>`).
  - Derive `<module>` from the file path  without  extension:  include
    the directory hierarchy for file-scoped changes (e.g. `ball/hud:`,
    `putt/hud:`, `share/gui:`, `ball/st_pause:`).
  - Never drop the parent directory into a  bare  basename  (e.g.  use
    `ball/hud:`, not `hud:`; use `share/gui:`, not `gui:`).
- Keep commit bodies focused on context and rationale; do not  restate
  the patch or list data points; do not invent context and rationale.
- Avoid decorative banners, borders, or verbose status  tags  in  test
  harnesses and tool outputs.

### Atomic single-concern commits
- Keep each commit  focused  on  a  single  concern.  Do  not  combine
  unrelated tasks or create commits formatted as `<do thing>  and  <do
  another thing>`.
- Split broad multi-file or multi-function changes into single-concern
  atomic commits.

### Clean git history and rebasing
- Maintain a clean, linear git history.
- Use  interactive  rebasing  (`git  rebase   -i`),   sequence/message
  editors, and `git commit --fixup` / `--autosquash` to  organize  and
  clean commit history rather than expensive `git  reset`  and  manual
  recommitting.

### Test organization
- Verify  behavior  with  test-first  (red-green)  verification  where
  applicable.
- Organize unit tests into single-concern files under `tests/`.
- Use a single test runner executable coordinating modular test suites
  under `make test`.
- Keep test output minimal and standard (`<test_name>: ok`).
