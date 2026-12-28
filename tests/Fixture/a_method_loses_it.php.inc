<?php

namespace IanFlanagan\RectorRules\RemoveNoDiscardAttributes\Tests\Fixture\AMethodLosesIt;

final class Quantity
{
    #[\NoDiscard]
    public static function parse(string $input): int
    {
        return (int) $input;
    }
}

?>
-----
<?php

namespace IanFlanagan\RectorRules\RemoveNoDiscardAttributes\Tests\Fixture\AMethodLosesIt;

final class Quantity
{
    public static function parse(string $input): int
    {
        return (int) $input;
    }
}

?>
