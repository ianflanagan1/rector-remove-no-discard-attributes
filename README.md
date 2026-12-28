# rector-remove-no-discard-attributes

A Rector rule that removes PHP's NoDiscard attribute, for code whose dropped return values a static check reports.

## Installation

```sh
composer require --dev ianflanagan1/rector-remove-no-discard-attributes
```

Then add the rule to your `rector.php`:

```php
use IanFlanagan\RectorRules\RemoveNoDiscardAttributes\RemoveNoDiscardAttributesRector;

return RectorConfig::configure()
    ->withRules([RemoveNoDiscardAttributesRector::class]);
```

Requires PHP 8.3+ and Rector 2.9+.

## What it changes

It removes `#[\NoDiscard]` from every function, method, closure and arrow function:

```php
-    #[\NoDiscard]
     public static function parse(string $input): Success|Failure
```

`#[\NoDiscard]` makes PHP warn where a call drops what the function returns. The PHPStan rule `ianflanagan1/phpstan-no-dropped-return-values` reports that for every function the project declares, with no attribute, and reports a `(void)` cast and a variable nothing reads as well. The attribute then only makes PHPStan report the same call twice.

**Enable this rule only where that one runs.** Without it, removing the attribute removes the only protection the function has.

- A message goes with its attribute: `#[\NoDiscard('it may have failed')]` is removed whole. Say in the function's comment what a caller needs to know.
- The rest of the function stays as it was written, its blank lines and the layout of its signature included.
- Other attributes stay, those in the same `#[…]` among them.
- An attribute named `NoDiscard` in another namespace isn't PHP's and stays. In a namespaced file that includes `#[NoDiscard]` with no `use NoDiscard;`.
- `use NoDiscard;` stays; a formatter's unused-import fixer, such as Pint's, removes it.
- Rector changes only the files it is given, so an installed package keeps its attributes.

## What it gives up

PHP's warning when the code runs. Code that calls the function without running the PHPStan rule, such as another project that installs the package, is no longer told that it drops the value. A package other people use should keep the attribute.

A `(void)` cast on a call of a function that loses the attribute is reported by PHPStan: use the value, or make the function return `void`.

## Development

The tools come from [devbox](https://www.jetify.com/devbox) and the tasks from [Task](https://taskfile.dev):

```sh
devbox run -- task setup   # once after cloning: install the Composer dependencies and turn on the git pre-commit hook
devbox run -- task check   # PHP-CS-Fixer, PHPStan, PHPUnit and Infection, failing on any problem
```

Before each commit the hook runs `task pre-commit`, which formats with PHP-CS-Fixer, then runs PHPStan and PHPUnit; Infection runs only in `task check`. Stage everything first (`git add -A`): the hook refuses a commit that leaves changes unstaged or files untracked.

To run parallel Claude Code sessions, each in its own worktree, start each with `task agent:start` from the repository root. That needs the agent-worktrees repository checked out at `~/projects/go/agent-worktrees`; the other tasks work without it.

The test in `tests/` is built on Rector's `AbstractRectorTestCase` and runs every fixture in `tests/Fixture/`. Each is a `.php.inc` file holding code before the rule, then a `-----` line and the code the rule should produce; a fixture without a `-----` line holds code the rule must leave unchanged. Infection needs a coverage driver such as pcov, and fails unless the tests kill every mutant.

## License

MIT
