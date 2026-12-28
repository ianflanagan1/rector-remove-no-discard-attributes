# rector-remove-no-discard-attributes

A Rector rule, published as a Composer package, that removes PHP's `#[\NoDiscard]` from every function, method, closure and arrow function.

It is safe only beside phpstan-no-dropped-return-values, which reports each dropped value without the attribute, so whatever enables this rule must run that one too.

php-parser's printer can't empty a list, so a function that loses its last attribute would be printed anew, without its blank lines. `EmptiedAttributes` gets round that by blanking the attribute's tokens in the file's original tokens. The fixtures named `the_layout_of_…_stays` hold it to that; drop the class once Rector's `BetterStandardPrinter::resolveEmptiedNodeListEndPos()` handles `attrGroups`.

## Checks

The project uses its own tools, not the PHP preset, because it supports PHP 8.3 to 8.5 (the CI matrix) and its fixtures in `tests/Fixture/` break rules on purpose.

The git pre-commit hook, `.githooks/pre-commit`, which `task setup` turns on, runs `task pre-commit`. That task refuses to run while the working tree has unstaged changes or untracked files, so commit with `git add -A && git commit -m "…"`. No Claude Code hook checks this project.

Run each as `devbox run -- task <name>`:

| Task | Runs |
|---|---|
| `fix` | `vendor/bin/php-cs-fixer fix --show-progress none`, with `.php-cs-fixer.php` |
| `fix:check` | `vendor/bin/php-cs-fixer check --show-progress none --diff` |
| `lint` | Nothing: the project has no rules of its own yet |
| `analyze` | `vendor/bin/phpstan analyse --no-progress`, with `phpstan.neon` |
| `test:unit` | `vendor/bin/phpunit` |
| `test:mutation` | `vendor/bin/infection` with CI's flags, with `infection.json5`: fails unless every mutant is killed. pcov, its coverage driver, comes from `devbox.json` |
| `test:all` (alias `test`) | `test:unit`, then `test:mutation` |
| `pre-commit` | Refuses unless everything is staged, then `fix`, `lint`, `analyze`, `test:unit`, then `git add -A`; the hook and `task agent:land` run it |
| `check` | `fix:check`, `lint`, `analyze`, `test:all`; for CI |

Parallel agent sessions each work in a slot of the agent worktree pool (`task agent:start`; see `~/projects/go/agent-worktrees/README.md`), configured by `.config/agent-worktrees.toml`. A slot is at `~/agent-worktrees/php/rector-rules/remove-no-discard-attributes/slot-NN`, so a path to anything outside the repository must not be relative.

@~/projects/go/agent-worktrees/AGENT.md
