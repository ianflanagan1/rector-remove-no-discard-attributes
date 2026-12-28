<?php

declare(strict_types=1);

namespace IanFlanagan\RectorRules\RemoveNoDiscardAttributes;

use Override;
use PhpParser\Node;
use PhpParser\Node\Attribute;
use PhpParser\Node\Expr\ArrowFunction;
use PhpParser\Node\Expr\Closure;
use PhpParser\Node\Stmt\ClassMethod;
use PhpParser\Node\Stmt\Function_;
use Rector\Rector\AbstractRector;
use Rector\RuleDoc\CodeSample\CodeSample;
use Rector\RuleDoc\Contract\DocumentedRuleInterface;
use Rector\RuleDoc\RuleDefinition;

/**
 * Removes PHP's #[\NoDiscard] from every function, method, closure and arrow function. Safe only
 * where phpstan-no-dropped-return-values runs, which reports each dropped value without it.
 */
final class RemoveNoDiscardAttributesRector extends AbstractRector implements DocumentedRuleInterface
{
    #[Override]
    public function getRuleDefinition(): RuleDefinition
    {
        return new RuleDefinition('Remove #[\NoDiscard], where phpstan-no-dropped-return-values reports what it would', [
            new CodeSample(
                <<<'CODE_SAMPLE'
                    #[\NoDiscard]
                    function twice(int $n): int
                    {
                        return $n * 2;
                    }
                    CODE_SAMPLE,
                <<<'CODE_SAMPLE'
                    function twice(int $n): int
                    {
                        return $n * 2;
                    }
                    CODE_SAMPLE,
            ),
        ]);
    }

    /**
     * @return array<class-string<Node>>
     */
    #[Override]
    public function getNodeTypes(): array
    {
        return [ClassMethod::class, Function_::class, Closure::class, ArrowFunction::class];
    }

    /**
     * @param ClassMethod|Function_|Closure|ArrowFunction $node
     */
    #[Override]
    public function refactor(Node $node): ?Node
    {
        $groups = [];
        $isRemoved = false;

        foreach ($node->attrGroups as $group) {
            $kept = [];

            foreach ($group->attrs as $attribute) {
                if (self::isNoDiscard($attribute)) {
                    $isRemoved = true;
                } else {
                    $kept[] = $attribute;
                }
            }

            if ($kept !== []) {
                $group->attrs = $kept;
                $groups[] = $group;
            }
        }

        if (! $isRemoved) {
            return null;
        }

        if ($groups === []) {
            EmptiedAttributes::dropFromOriginal($node, $this->getFile()->getOldTokens());
        }

        $node->attrGroups = $groups;

        return $node;
    }

    /**
     * Whether the attribute is PHP's own, by its name once imports and the namespace are resolved
     */
    private static function isNoDiscard(Attribute $attribute): bool
    {
        return $attribute->name->toLowerString() === 'nodiscard';
    }
}
