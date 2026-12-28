<?php

namespace IanFlanagan\RectorRules\RemoveNoDiscardAttributes\Tests\Fixture\AMethodThatImportsItUnderAnotherNameLosesIt;

use NoDiscard as MustUse;

final class Quantity
{
    #[MustUse]
    public static function parse(string $input): int
    {
        return (int) $input;
    }
}

?>
-----
<?php

namespace IanFlanagan\RectorRules\RemoveNoDiscardAttributes\Tests\Fixture\AMethodThatImportsItUnderAnotherNameLosesIt;

use NoDiscard as MustUse;

final class Quantity
{
    public static function parse(string $input): int
    {
        return (int) $input;
    }
}

?>
