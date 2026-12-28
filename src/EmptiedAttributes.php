<?php

declare(strict_types=1);

namespace IanFlanagan\RectorRules\RemoveNoDiscardAttributes;

use PhpParser\Node\Expr\ArrowFunction;
use PhpParser\Node\Expr\Closure;
use PhpParser\Node\Stmt\ClassMethod;
use PhpParser\Node\Stmt\Function_;
use PhpToken;
use Rector\NodeTypeResolver\Node\AttributeKey;

/**
 * Lets a function lose its last attribute without being printed anew. Rector prints a changed node
 * from the file's original tokens, comparing it with the node it was parsed to, but php-parser's
 * printer can't empty a list ("TODO: Support removing single node" in PrettyPrinterAbstract), so it
 * writes the whole function again, and loses its blank lines and how its signature was broken up.
 */
final readonly class EmptiedAttributes
{
    private function __construct()
    {
    }

    /**
     * Takes the attributes out of the original node and blanks their tokens, so that the printer
     * finds nothing to change in the node and copies the rest of it as it was written
     *
     * @param array<int, PhpToken> $tokens the file's original tokens, which each node gives its place in
     */
    public static function dropFromOriginal(ClassMethod|Function_|Closure|ArrowFunction $function, array $tokens): void
    {
        $original = $function->getAttribute(AttributeKey::ORIGINAL_NODE);

        // A function another rule has made has no original, and is printed anew in any case
        if (! $original instanceof $function) {
            return;
        }

        foreach ($original->attrGroups as $group) {
            $end = $group->getEndTokenPos();

            foreach (range($group->getStartTokenPos(), $end) as $position) {
                $tokens[$position]->text = '';
            }

            // The line break and indent after the attribute, whose equal before it stays
            if ($tokens[$end + 1]->is(T_WHITESPACE)) {
                $tokens[$end + 1]->text = '';
            }
        }

        $original->attrGroups = [];
    }
}
