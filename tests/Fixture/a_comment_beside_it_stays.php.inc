<?php

namespace IanFlanagan\RectorRules\RemoveNoDiscardAttributes\Tests\Fixture\ACommentBesideItStays;

#[\NoDiscard]// It may have failed
function twice(int $n): int
{
    $doubled = $n * 2;

    return $doubled;
}

?>
-----
<?php

namespace IanFlanagan\RectorRules\RemoveNoDiscardAttributes\Tests\Fixture\ACommentBesideItStays;

// It may have failed
function twice(int $n): int
{
    $doubled = $n * 2;

    return $doubled;
}

?>
