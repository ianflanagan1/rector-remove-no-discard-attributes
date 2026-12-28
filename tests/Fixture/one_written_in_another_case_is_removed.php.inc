<?php

namespace IanFlanagan\RectorRules\RemoveNoDiscardAttributes\Tests\Fixture\OneWrittenInAnotherCaseIsRemoved;

final class Quantity
{
    #[\nodiscard]
    public static function parse(string $input): int
    {
        return (int) $input;
    }
}

?>
-----
<?php

namespace IanFlanagan\RectorRules\RemoveNoDiscardAttributes\Tests\Fixture\OneWrittenInAnotherCaseIsRemoved;

final class Quantity
{
    public static function parse(string $input): int
    {
        return (int) $input;
    }
}

?>
