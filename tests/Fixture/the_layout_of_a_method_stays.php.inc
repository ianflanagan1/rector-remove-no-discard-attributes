<?php

namespace IanFlanagan\RectorRules\RemoveNoDiscardAttributes\Tests\Fixture\TheLayoutOfAMethodStays;

final class Quantity
{
    #[\NoDiscard]
    public static function parse(
        string $input,
        int $least,
    ): ?int {
        // What the text says
        $units = (int) $input;

        if ($units < $least) {

            return null;
        }


        // Two lines apart above
        $doubled = $units * 2;
        $tripled = $units * 3;

        return $doubled   + $tripled;

        // The end
    }
}

?>
-----
<?php

namespace IanFlanagan\RectorRules\RemoveNoDiscardAttributes\Tests\Fixture\TheLayoutOfAMethodStays;

final class Quantity
{
    public static function parse(
        string $input,
        int $least,
    ): ?int {
        // What the text says
        $units = (int) $input;

        if ($units < $least) {

            return null;
        }


        // Two lines apart above
        $doubled = $units * 2;
        $tripled = $units * 3;

        return $doubled   + $tripled;

        // The end
    }
}

?>
