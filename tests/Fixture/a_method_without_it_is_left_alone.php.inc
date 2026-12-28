<?php

namespace IanFlanagan\RectorRules\RemoveNoDiscardAttributes\Tests\Fixture\AMethodWithoutItIsLeftAlone;

final class Quantity
{
    #[\Deprecated]
    public static function parse(string $input): int
    {
        return (int) $input;
    }
}

?>
