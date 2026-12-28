<?php

namespace IanFlanagan\RectorRules\RemoveNoDiscardAttributes\Tests\Fixture\TheCommentAboveItStays;

final class Quantity
{
    /**
     * The quantity the text names
     */
    #[\NoDiscard]
    public static function parse(string $input): int
    {
        return (int) $input;
    }
}

?>
-----
<?php

namespace IanFlanagan\RectorRules\RemoveNoDiscardAttributes\Tests\Fixture\TheCommentAboveItStays;

final class Quantity
{
    /**
     * The quantity the text names
     */
    public static function parse(string $input): int
    {
        return (int) $input;
    }
}

?>
