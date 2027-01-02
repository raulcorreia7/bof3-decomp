# CI runners

Disc-free CI checks run on GitHub-hosted `ubuntu-24.04` runners, with optional self-hosted execution
for the `native` job when configured.

## Runner policy

- `changes`, `checks`, and `tests` in `ci.yml`, `pr.yml`, and `release.yml` run on `ubuntu-24.04`.
- `native` in `ci.yml` uses `vars.SELF_HOSTED_LINUX_RUNNER` on trusted owner runs when set and
  `vars.USE_GITHUB_HOSTED_RUNNERS != 'true'`; otherwise it falls back to `ubuntu-24.04`.
- Pull requests from forks and `pull_request_target` runs always use `ubuntu-24.04` and never reach
  a self-hosted runner.
- Third-party actions stay pinned to a full commit SHA.
- Pull request checks in `ci.yml` and `pr.yml` trigger when the PR carries the `ci` or `full-ci`
  label.

## Caching and parallelism

- Self-hosted `native` runs use `/cache/uv` and `/cache/ccache` when `/cache` is present; hosted
  runs use `actions/cache` for `.venv`, `.ccache`, and toolchains.
- Parallel static checks in `ci.yml` run `tools/gate.txt` entries marked `needs=none` and `run=par`
  with `HEAVY_JOBS="$(nproc)"`.

## Workflows

| Workflow      | Runner selection                                                                 | Coverage                                                          |
| ------------- | -------------------------------------------------------------------------------- | ----------------------------------------------------------------- |
| `ci.yml`      | `ubuntu-24.04`; `native` prefers `SELF_HOSTED_LINUX_RUNNER` on trusted owner run | disc-free checks, docs-only classification, `native-smoke`, tests |
| `pr.yml`      | `ubuntu-24.04`                                                                   | PR title/body rules and punctuation hygiene                       |
| `release.yml` | `ubuntu-24.04`                                                                   | manual source verification and packaging (no release publishing)  |

The retail-disc `check` target is local-only; CI runs the disc-free checks.
