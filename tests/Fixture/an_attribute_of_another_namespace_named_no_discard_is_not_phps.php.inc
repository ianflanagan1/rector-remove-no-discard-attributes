<?php

namespace IanFlanagan\RectorRules\RemoveNoDiscardAttributes\Tests\Fixture\AnAttributeOfAnotherNamespaceNamedNoDiscardIsNotPhps;

final class Quantity
{
    #[\App\NoDiscard]
    public static function parse(string $input): int
    {
        return (int) $input;
    }
}

?>
