<?php

declare(strict_types=1);

namespace IanFlanagan\RectorRules\RemoveNoDiscardAttributes\Tests;

use IanFlanagan\RectorRules\RemoveNoDiscardAttributes\EmptiedAttributes;
use PhpParser\Node\Attribute;
use PhpParser\Node\AttributeGroup;
use PhpParser\Node\Name\FullyQualified;
use PhpParser\Node\Stmt\Function_;
use PhpToken;
use PHPUnit\Framework\TestCase;

final class EmptiedAttributesTest extends TestCase
{
    public function test_a_function_made_by_another_rule_leaves_the_files_tokens_as_they_are(): void
    {
        $made = new Function_('made', ['attrGroups' => [new AttributeGroup([new Attribute(new FullyQualified('NoDiscard'))])]]);
        $tokens = PhpToken::tokenize('<?php function other() {}');

        EmptiedAttributes::dropFromOriginal($made, $tokens);

        $this->assertSame('<?php function other() {}', implode('', array_column($tokens, 'text')));
    }
}
