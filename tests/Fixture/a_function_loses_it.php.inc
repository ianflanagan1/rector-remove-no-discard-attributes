<?php

namespace IanFlanagan\RectorRules\RemoveNoDiscardAttributes\Tests\Fixture\AFunctionLosesIt;

#[\NoDiscard]
function twice(int $n): int
{
    return $n * 2;
}

?>
-----
<?php

namespace IanFlanagan\RectorRules\RemoveNoDiscardAttributes\Tests\Fixture\AFunctionLosesIt;

function twice(int $n): int
{
    return $n * 2;
}

?>
