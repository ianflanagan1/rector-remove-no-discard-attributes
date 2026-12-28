<?php

namespace IanFlanagan\RectorRules\RemoveNoDiscardAttributes\Tests\Fixture\OneRepeatedOnAFunctionIsRemovedWhole;

#[\NoDiscard]
#[\NoDiscard('twice')]
function twice(int $n): int
{
    $doubled = $n * 2;

    return $doubled;
}

?>
-----
<?php

namespace IanFlanagan\RectorRules\RemoveNoDiscardAttributes\Tests\Fixture\OneRepeatedOnAFunctionIsRemovedWhole;

function twice(int $n): int
{
    $doubled = $n * 2;

    return $doubled;
}

?>
