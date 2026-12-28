<?php

namespace IanFlanagan\RectorRules\RemoveNoDiscardAttributes\Tests\Fixture\AnAttributeOfTheNamespaceNamedNoDiscardIsNotPhps;

final class Quantity
{
    #[NoDiscard]
    public static function parse(string $input): int
    {
        return (int) $input;
    }
}

?>
