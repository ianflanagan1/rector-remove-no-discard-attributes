<?php

namespace IanFlanagan\RectorRules\RemoveNoDiscardAttributes\Tests\Fixture\TheLayoutOfAFunctionAndAClosureStays;

#[\NoDiscard]
function parse(
    string $input,
): int {
    $units = (int) $input;

    return $units;
}

$parse = #[\NoDiscard] function (
    string $input,
): int {
    $units = (int) $input;

    return $units;
};

$twice = #[\NoDiscard] fn (int   $n): int => $n * 2;

?>
-----
<?php

namespace IanFlanagan\RectorRules\RemoveNoDiscardAttributes\Tests\Fixture\TheLayoutOfAFunctionAndAClosureStays;

function parse(
    string $input,
): int {
    $units = (int) $input;

    return $units;
}

$parse = function (
    string $input,
): int {
    $units = (int) $input;

    return $units;
};

$twice = fn (int   $n): int => $n * 2;

?>
