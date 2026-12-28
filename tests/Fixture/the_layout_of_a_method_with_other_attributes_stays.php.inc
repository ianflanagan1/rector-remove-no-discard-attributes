<?php

namespace IanFlanagan\RectorRules\RemoveNoDiscardAttributes\Tests\Fixture\TheLayoutOfAMethodWithOtherAttributesStays;

final class Quantity
{
    #[\NoDiscard]
    #[\Deprecated]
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

namespace IanFlanagan\RectorRules\RemoveNoDiscardAttributes\Tests\Fixture\TheLayoutOfAMethodWithOtherAttributesStays;

final class Quantity
{
    #[\Deprecated]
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
