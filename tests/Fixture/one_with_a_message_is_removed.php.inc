<?php

namespace IanFlanagan\RectorRules\RemoveNoDiscardAttributes\Tests\Fixture\OneWithAMessageIsRemoved;

final class Quantity
{
    #[\NoDiscard('the input may be no quantity')]
    public static function parse(string $input): int
    {
        return (int) $input;
    }
}

?>
-----
<?php

namespace IanFlanagan\RectorRules\RemoveNoDiscardAttributes\Tests\Fixture\OneWithAMessageIsRemoved;

final class Quantity
{
    public static function parse(string $input): int
    {
        return (int) $input;
    }
}

?>
