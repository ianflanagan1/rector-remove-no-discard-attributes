<?php

namespace IanFlanagan\RectorRules\RemoveNoDiscardAttributes\Tests\Fixture\AClosureAndAnArrowFunctionLoseIt;

$twice = #[\NoDiscard] function (int $n): int {
    return $n * 2;
};
$thrice = #[\NoDiscard] static fn (int $n): int => $n * 3;

?>
-----
<?php

namespace IanFlanagan\RectorRules\RemoveNoDiscardAttributes\Tests\Fixture\AClosureAndAnArrowFunctionLoseIt;

$twice = function (int $n): int {
    return $n * 2;
};
$thrice = static fn (int $n): int => $n * 3;

?>
