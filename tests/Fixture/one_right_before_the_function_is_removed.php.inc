<?php

namespace IanFlanagan\RectorRules\RemoveNoDiscardAttributes\Tests\Fixture\OneRightBeforeTheFunctionIsRemoved;

#[\NoDiscard]function twice(int $n): int
{
    $doubled = $n * 2;

    return $doubled;
}

?>
-----
<?php

namespace IanFlanagan\RectorRules\RemoveNoDiscardAttributes\Tests\Fixture\OneRightBeforeTheFunctionIsRemoved;

function twice(int $n): int
{
    $doubled = $n * 2;

    return $doubled;
}

?>
