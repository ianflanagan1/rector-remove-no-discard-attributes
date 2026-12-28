<?php

namespace IanFlanagan\RectorRules\RemoveNoDiscardAttributes\Tests\Fixture\AttributesBesideItStay;

final class Quantity
{
    #[\Deprecated]
    #[\NoDiscard]
    #[Pure]
    public static function parse(string $input): int
    {
        return (int) $input;
    }
}

?>
-----
<?php

namespace IanFlanagan\RectorRules\RemoveNoDiscardAttributes\Tests\Fixture\AttributesBesideItStay;

final class Quantity
{
    #[\Deprecated]
    #[Pure]
    public static function parse(string $input): int
    {
        return (int) $input;
    }
}

?>
